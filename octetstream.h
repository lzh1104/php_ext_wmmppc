#ifndef __OCTETSTREAM_H
#define __OCTETSTREAM_H

#include <stdint.h>
#include <cstring>
#include <stdexcept>
#include <string>

#include "octets.h"
#include "byteorder.h"

namespace GNET
{

	// GNET 风格的流式字节缓冲区：
	// 继承 Octets 作为数据载体，额外维护一个读写游标 pos。
	// 多字节整数按网络字节序（大端）写入，与 GNET 的 OctetsStream 一致。
	class OctetStream : public Octets
	{
		size_t pos;

		const unsigned char* rdata() const { return (const unsigned char*)begin(); }

		unsigned char* wdata() { return (unsigned char*)begin(); }

		void check_read(size_t n) const
		{
			if (pos > size() || n > size() - pos)
				throw std::out_of_range("read past end of stream");
		}

		void check_position(size_t p) const
		{
			if (p > size())
				throw std::out_of_range("stream position out of range");
		}

		OctetStream& insert_bytes(size_t p, const void* x, size_t len)
		{
			check_position(p);
			unsigned char* b = wdata();
			Octets::insert(b + p, x, len);
			return *this;
		}

	public:
		OctetStream() : Octets(), pos(0) { }
		explicit OctetStream(size_t size) : Octets(size), pos(0) { }
		OctetStream(const void* x, size_t size) : Octets(x, size), pos(0) { }
		OctetStream(const Octets& x) : Octets(x), pos(0) { }
		OctetStream(const OctetStream& x) : Octets(x), pos(x.pos) { }
		OctetStream& operator = (const OctetStream& x)
		{
			Octets::operator = (x);
			pos = x.pos;
			return *this;
		}

		// ---- 追加（GNET push_* 语义） ----

		OctetStream& push_byte(unsigned char x) { return insert_byte(size(), x); }

		OctetStream& push_int16(unsigned short x) { return insert_int16(size(), x); }

		OctetStream& push_int32(unsigned int x) { return insert_int32(size(), x); }

		OctetStream& push_int64(uint64_t x) { return insert_int64(size(), x); }

		OctetStream& push_float(float x)
		{
			unsigned int bits;
			memcpy(&bits, &x, sizeof(bits));
			return push_int32(bits);
		}

		OctetStream& push_double(double x)
		{
			uint64_t bits;
			memcpy(&bits, &x, sizeof(bits));
			return push_int64(bits);
		}

		// 写入 “长度前缀 + 字节内容”，长度前缀为 int32
		OctetStream& push_string(const std::string& x)
		{
			insert_int32(size(), (unsigned int)x.size());
			return insert_bytes(size(), x.data(), x.size());
		}

		OctetStream& push_octets(const Octets& x)
		{
			// 先复制引用，避免 x 与 *this 是同一对象时重分配导致悬垂指针
			Octets tmp(x);
			insert_int32(size(), (unsigned int)tmp.size());
			return insert_bytes(size(), tmp.begin(), tmp.size());
		}

		// ---- 指定位置插入 ----

		OctetStream& insert_byte(size_t p, unsigned char x) { return insert_bytes(p, &x, sizeof(x)); }

		OctetStream& insert_int16(size_t p, unsigned short x)
		{
			x = byteorder_16(x);
			return insert_bytes(p, &x, sizeof(x));
		}

		OctetStream& insert_int32(size_t p, unsigned int x)
		{
			x = byteorder_32(x);
			return insert_bytes(p, &x, sizeof(x));
		}

		OctetStream& insert_int64(size_t p, uint64_t x)
		{
			x = (uint64_t)byteorder_64(x);
			return insert_bytes(p, &x, sizeof(x));
		}

		OctetStream& insert_float(size_t p, float x)
		{
			unsigned int bits;
			memcpy(&bits, &x, sizeof(bits));
			return insert_int32(p, bits);
		}

		OctetStream& insert_double(size_t p, double x)
		{
			uint64_t bits;
			memcpy(&bits, &x, sizeof(bits));
			return insert_int64(p, bits);
		}

		OctetStream& insert_string(size_t p, const std::string& x)
		{
			insert_int32(p, (unsigned int)x.size());
			return insert_bytes(p + sizeof(unsigned int), x.data(), x.size());
		}

		OctetStream& insert_octets(size_t p, const Octets& x)
		{
			Octets tmp(x);
			insert_int32(p, (unsigned int)tmp.size());
			return insert_bytes(p + sizeof(unsigned int), tmp.begin(), tmp.size());
		}

		// ---- 读取（越界抛出 std::out_of_range） ----

		unsigned char get_byte()
		{
			check_read(1);
			unsigned char x = rdata()[pos];
			pos += 1;
			return x;
		}

		unsigned short get_int16()
		{
			check_read(2);
			unsigned short x;
			memcpy(&x, rdata() + pos, sizeof(x));
			pos += 2;
			return byteorder_16(x);
		}

		unsigned int get_int32()
		{
			check_read(4);
			unsigned int x;
			memcpy(&x, rdata() + pos, sizeof(x));
			pos += 4;
			return byteorder_32(x);
		}

		uint64_t get_int64()
		{
			check_read(8);
			uint64_t x;
			memcpy(&x, rdata() + pos, sizeof(x));
			pos += 8;
			return (uint64_t)byteorder_64(x);
		}

		float get_float()
		{
			unsigned int bits = get_int32();
			float x;
			memcpy(&x, &bits, sizeof(x));
			return x;
		}

		double get_double()
		{
			uint64_t bits = get_int64();
			double x;
			memcpy(&x, &bits, sizeof(x));
			return x;
		}

		std::string get_string()
		{
			unsigned int len = get_int32();
			check_read(len);
			std::string x((const char*)rdata() + pos, len);
			pos += len;
			return x;
		}

		Octets get_octets()
		{
			unsigned int len = get_int32();
			check_read(len);
			Octets x(rdata() + pos, len);
			pos += len;
			return x;
		}

		// ---- 游标 ----

		size_t tell() const { return pos; }

		OctetStream& seek(size_t p)
		{
			check_position(p);
			pos = p;
			return *this;
		}

		OctetStream& rewind()
		{
			pos = 0;
			return *this;
		}

		bool eof() const { return pos >= size(); }

		OctetStream& clear()
		{
			Octets::clear();
			pos = 0;
			return *this;
		}
	};

};

#endif
