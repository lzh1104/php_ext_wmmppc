
#include "security.h"
#include <mutex>

namespace GNET
{

	Security::Map& Security::GetMap()
	{
		// 定义在GetMap里面，确保在调用GetMap时，static 变量肯定被初始化。
		// 把这个函数定义在cpp中，确保share.lib可以被正确连接。
		static Security::Map map;
		return map;
	}

	int Random::fd = Random::Init();
	static Random          __Random(RANDOM);
	static NullSecurity    __NullSecurity_stub(NULLSECURITY);
	static ARCFourSecurity __ARCFourSecurity_stub(ARCFOURSECURITY);
	static MD5Hash         __MD5Hash_stub(MD5HASH);
	static HMAC_MD5Hash    __HMAC_MD5Hash_stub(HMAC_MD5HASH);
	static CompressARCFourSecurity  __CompressARCFourSecurity_stub(COMPRESSARCFOURSECURITY);
	static DecompressARCFourSecurity  __DecompressARCFourSecurity_stub(DECOMPRESSARCFOURSECURITY);
	static SHA1Hash         __SHA1Hash_stub(SHA1HASH);
	int64_t CompressARCFourSecurity::srcsize = 0;
	int64_t CompressARCFourSecurity::dstsize = 0;

};

#define wmrc4 GNET::Security::Create(GNET::ARCFOURSECURITY)
#define compresser GNET::Security::Create(GNET::COMPRESSARCFOURSECURITY)
#define decompresser GNET::Security::Create(GNET::DECOMPRESSARCFOURSECURITY)

// 声明一个全局 mutex（与单例生命周期一致）
static std::mutex g_ARCFourSecurityMutex;

std::string wm_compress(std::string key, std::string data)
{
    // 加锁：保证 SetParameter + Update 原子性
    std::lock_guard<std::mutex> lock(g_ARCFourSecurityMutex);

    GNET::Octets key_o(key.c_str(), key.size());
    GNET::Octets data_o(data.c_str(), data.size());
    
    compresser->SetParameter(key_o);
    GNET::Octets result_o = compresser->Update(data_o);

    return result_o.toHexString();
}

static std::mutex g_DeCompressMutex;

std::string wm_decompress(std::string key, std::string data)
{
    // 加锁：保证 SetParameter + Update 原子性
    std::lock_guard<std::mutex> lock(g_DeCompressMutex);

    GNET::Octets key_o(key.c_str(), key.size());
    GNET::Octets data_o(data.c_str(), data.size());
    
    decompresser->SetParameter(key_o);
    GNET::Octets result_o = decompresser->Update(data_o);

    return result_o.toHexString();
}

static std::mutex g_Rc4Mutex;

std::string wm_rc4(std::string key, std::string data)
{
    // 加锁：保证 SetParameter + Update 原子性
    std::lock_guard<std::mutex> lock(g_Rc4Mutex);

    GNET::Octets key_o(key.c_str(), key.size());
    GNET::Octets data_o(data.c_str(), data.size());
    
    wmrc4->SetParameter(key_o);
    GNET::Octets result_o = wmrc4->Update(data_o);

    return result_o.toHexString();
}