#ifndef BASE_H
#define BASE_H

////////////////////////////////////////////////////
// Base

#define private static
#define global  static
#define local   static

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
typedef uint64_t u64;
typedef uint32_t u32;
typedef uint16_t u16;
typedef uint8_t  u8;

typedef int64_t  s64;
typedef int32_t  s32;
typedef int16_t  s16;
typedef int8_t   s8;

typedef float    f32;
typedef double   f64;

typedef u8 b8;
typedef u32 b32;

#define true  1
#define false 0

#endif // BASE_H
