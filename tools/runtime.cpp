// Freestanding cross-build support (not needed for MSVC build).
extern "C" void* memset(void* dst,int value,unsigned long long n){volatile unsigned char* p=(volatile unsigned char*)dst;while(n--)*p++=(unsigned char)value;return dst;}
extern "C" void* memcpy(void* dst,const void* src,unsigned long long n){volatile unsigned char* p=(volatile unsigned char*)dst;const volatile unsigned char* s=(const volatile unsigned char*)src;while(n--)*p++=*s++;return dst;}
