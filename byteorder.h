#ifndef __BYTEORDER_H
#define __BYTEORDER_H

#include <algorithm>

namespace GNET
{

#if defined BYTE_ORDER_BIG_ENDIAN
	#define byteorder_16(x)	(x)
	#define byteorder_32(x)	(x)
	#define byteorder_64(x)	(x)
#elif defined __GNUC__
	/*
	#define byteorder_16 htons
	#define byteorder_32 htonl
	*/
	inline unsigned short byteorder_16(unsigned short x)
	{
		// 使用标准位操作替换汇编实现
		// 原来的汇编代码:
		// register unsigned short v;
		// __asm__ ("xchg %b0, %h0" : "=q"(v) : "0"(x));
		// __asm__ __volatile__("xchgb %b0, %h0" : "=a"(v) : "0"(x));
		// return v;
		
		// 交换字节实现
		return (x << 8) | (x >> 8);
	}
	inline unsigned int byteorder_32(unsigned int x)
	{
		// 使用标准位操作替换汇编实现
		// 原来的汇编代码:
		// register unsigned long v;
		// __asm__ ("bswap %0" : "=r"(v) : "0"(x));
		// register unsigned int v;
		// __asm__ ("bswapl %0" : "=r"(v) : "0"(x));
		// return v;
		
		// 交换字节顺序实现
		return ((x & 0x000000FF) << 24) |
		       ((x & 0x0000FF00) << 8)  |
		       ((x & 0x00FF0000) >> 8)  |
		       ((x & 0xFF000000) >> 24);
	}
	inline unsigned long byteorder_64(unsigned long x)
	{
		// 使用标准位操作替换汇编实现
		// 原来的汇编代码:
		// register unsigned long v;
		// __asm__("bswapq %0":"=r"(v):"0"(x));
		// return v;
		
		// 交换字节顺序实现
		return ((x & 0x00000000000000FFUL) << 56) |
		       ((x & 0x000000000000FF00UL) << 40) |
		       ((x & 0x0000000000FF0000UL) << 24) |
		       ((x & 0x00000000FF000000UL) << 8)  |
		       ((x & 0x000000FF00000000UL) >> 8)  |
		       ((x & 0x0000FF0000000000UL) >> 24) |
		       ((x & 0x00FF000000000000UL) >> 40) |
		       ((x & 0xFF00000000000000UL) >> 56);
	}

#elif defined WIN32
	inline unsigned __int16 byteorder_16(unsigned __int16 x)
	{
		// 使用标准位操作替换汇编实现
		// 原来的汇编代码:
		// __asm ror x, 8
		// return x;
		
		// 交换字节实现
		return (x << 8) | (x >> 8);
	}
	inline unsigned __int32 byteorder_32(unsigned __int32 x)
	{
		// 使用标准位操作替换汇编实现
		// 原来的汇编代码:
		// __asm mov eax, x
		// __asm bswap eax
		// __asm mov x, eax
		// return x;
		
		// 交换字节顺序实现
		return ((x & 0x000000FF) << 24) |
		       ((x & 0x0000FF00) << 8)  |
		       ((x & 0x00FF0000) >> 8)  |
		       ((x & 0xFF000000) >> 24);
	}
	inline unsigned __int64 byteorder_64(unsigned __int64 x)
	{
		// 使用标准位操作替换汇编实现
		// 原来的汇编代码:
		// __asm mov rax, x
		// __asm bswap rax
		// __asm mov x,rax
		// return x;
		
		// 交换字节顺序实现
		return ((x & 0x00000000000000FFULL) << 56) |
		       ((x & 0x000000000000FF00ULL) << 40) |
		       ((x & 0x0000000000FF0000ULL) << 24) |
		       ((x & 0x00000000FF000000ULL) << 8)  |
		       ((x & 0x000000FF00000000ULL) >> 8)  |
		       ((x & 0x0000FF0000000000ULL) >> 24) |
		       ((x & 0x00FF000000000000ULL) >> 40) |
		       ((x & 0xFF00000000000000ULL) >> 56);
	}
#endif
};

#endif