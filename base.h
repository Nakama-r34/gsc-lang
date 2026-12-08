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
#include <stdbool.h>

typedef uint64_t uint64;
typedef uint32_t uint32;
typedef uint16_t uint16;
typedef uint8_t  uint8;

typedef int64_t  int64;
typedef int32_t  int32;
typedef int16_t  int16;
typedef int8_t   int8;

typedef float    float32;
typedef double   float64;

#endif // BASE_H
