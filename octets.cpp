#include "octets.h"
#include <sstream>
#include <iomanip>

namespace GNET
{

Octets::Rep Octets::Rep::null = { 0, 0, 1 };

void* Octets::Rep::operator new (size_t size, size_t extra) { return malloc(size + extra); }
void  Octets::Rep::operator delete (void *p) { free(p);  }

std::string Octets::toHexString()
{
    std::ostringstream oss;
    const unsigned char *p = (const unsigned char *)begin();
    for (size_t i = 0; i < size(); ++i) {
        oss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(*p++);
        // 如果需要空格分隔，可加：
        // if (i != size() - 1) oss << ' ';
    }
    return oss.str();
}



};
