#pragma once

#define static_assert _Static_assert
#define NULL ((void*)0)
#define len(arr) (sizeof(arr) / sizeof(arr[0]))

typedef unsigned char      u8;
typedef unsigned short     u16;
typedef unsigned int       u32;
typedef unsigned long long u64;

static_assert(sizeof(u8)  == 1, "u8 must be one byte");
static_assert(sizeof(u16) == 2, "u16 must be 2 bytes");
static_assert(sizeof(u32) == 4, "u32 must be 4 bytes");
static_assert(sizeof(u64) == 8, "u64 must be 8 bytes");

typedef u64 uptr;
static_assert(sizeof(uptr) == sizeof(void*), "uptr must be the same size as void*");

typedef u8 byte;
static_assert(sizeof(u8) == sizeof(char), "byte must be the same size as char");

typedef unsigned char uchar;
static_assert(sizeof(uchar) == sizeof(char), "uchar should be the same size as char");

typedef _Bool bool;
static_assert(sizeof(bool) == sizeof(char), "bool should be the same size as char");

#define true  ((bool)1)
#define false ((bool)0)
