#include "octets.h"
#include <sstream>
#include <iomanip>
#include <string>

namespace GNET
{

Octets::Rep Octets::Rep::null = { 0, 0, 1 };

void* Octets::Rep::operator new (size_t size, size_t extra) { return std::malloc(size + extra); }
void  Octets::Rep::operator delete (void *p) { std::free(p);  }

std::string Octets::toHexString() const
{
    std::ostringstream oss;
	// 本函数为 const 成员函数，begin() 解析到 const 重载，不会触发 unique()
    const unsigned char *p = static_cast<const unsigned char*>(begin()); 
    for (size_t i = 0; i < size(); ++i) {
        oss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(*p++);
        // 如果需要空格分隔，可加：
        // if (i != size() - 1) oss << ' ';
    }
    return oss.str();
}



};
