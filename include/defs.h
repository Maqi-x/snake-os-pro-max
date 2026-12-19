#pragma once

#define static_assert _Static_assert

typedef unsigned char      u8;
typedef unsigned short     u16;
typedef unsigned int       u32;
typedef unsigned long long u64;

typedef u32 uptr;
static_assert(sizeof(uptr) == sizeof(void*), "uptr must be the same size as void*");

typedef u8 byte;
static_assert(sizeof(u8) == sizeof(char), "byte must be the same size as char");

static_assert(sizeof(u8)  == 1, "u8 must be one byte");
static_assert(sizeof(u16) == 2, "u16 must be 2 bytes");
static_assert(sizeof(u32) == 4, "u32 must be 4 bytes");
static_assert(sizeof(u64) == 8, "u64 must be 8 bytes");
