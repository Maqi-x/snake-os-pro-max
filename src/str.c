#include <str.h>

// gcc generates implicit calls to these functions
// so they need to be defined with external linkage

void* memset(void* ptr, int value, u64 num) {
    uchar* p = ptr;
    while (num--) *p++ = value;
    return ptr;
}

void* memcpy(void* dst, const void* src, u64 n) {
    char* d = dst;
    const char* s = src;
    while (n--) *d++ = *s++;
    return d;
}
