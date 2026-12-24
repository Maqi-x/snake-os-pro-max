#include <str.h>

// gcc generates implicit calls to this function
// so it needs to be defined with external linkage
void* memset(void* ptr, int value, u64 num) {
    uchar* p = ptr;
    while (num--) *p++ = value;
    return ptr;
}
