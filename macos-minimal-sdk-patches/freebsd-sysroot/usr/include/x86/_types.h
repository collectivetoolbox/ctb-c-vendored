// Provenance source: llvm/clang/lib/Headers/stdint.h sha256=5e0ab094f39830fafd0ecde083d329c423378ff325142a52700b17773977f6c3
// /*===---- stdint.h - Standard header for sized integer types --------------===*\
//  *
//  * Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
//  * See https://llvm.org/LICENSE.txt for license information.
//  * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//  *
// \*===----------------------------------------------------------------------===*/
// 
// #ifndef __CLANG_STDINT_H
// // AIX system headers need stdint.h to be re-enterable while _STD_TYPES_T
// // is defined until an inclusion of it without _STD_TYPES_T occurs, in which
// // case the header guard macro is defined.
// #if !defined(_AIX) || !defined(_STD_TYPES_T) || !defined(__STDC_HOSTED__)
// #define __CLANG_STDINT_H
// #endif
// 
// #if defined(__MVS__) && __has_include_next(<stdint.h>)
// #include_next <stdint.h>
// #else
// 
// /* If we're hosted, fall back to the system's stdint.h, which might have
//  * additional definitions.
//  */
// #if __STDC_HOSTED__ && __has_include_next(<stdint.h>)
// 
// // C99 7.18.3 Limits of other integer types
// //
// //  Footnote 219, 220: C++ implementations should define these macros only when
// //  __STDC_LIMIT_MACROS is defined before <stdint.h> is included.
// //
// //  Footnote 222: C++ implementations should define these macros only when
// //  __STDC_CONSTANT_MACROS is defined before <stdint.h> is included.
// //
// // C++11 [cstdint.syn]p2:
// //
// //  The macros defined by <cstdint> are provided unconditionally. In particular,
// //  the symbols __STDC_LIMIT_MACROS and __STDC_CONSTANT_MACROS (mentioned in
// //  footnotes 219, 220, and 222 in the C standard) play no role in C++.
// //
// // C11 removed the problematic footnotes.
// //
// // Work around this inconsistency by always defining those macros in C++ mode,
// // so that a C library implementation which follows the C99 standard can be
// // used in C++.
// # ifdef __cplusplus
// #  if !defined(__STDC_LIMIT_MACROS)
// #   define __STDC_LIMIT_MACROS
// #   define __STDC_LIMIT_MACROS_DEFINED_BY_CLANG
// #  endif
// #  if !defined(__STDC_CONSTANT_MACROS)
// #   define __STDC_CONSTANT_MACROS
// #   define __STDC_CONSTANT_MACROS_DEFINED_BY_CLANG
// #  endif
// # endif
// 
// # include_next <stdint.h>
// 
// # ifdef __STDC_LIMIT_MACROS_DEFINED_BY_CLANG
// #  undef __STDC_LIMIT_MACROS
// #  undef __STDC_LIMIT_MACROS_DEFINED_BY_CLANG
// # endif
// # ifdef __STDC_CONSTANT_MACROS_DEFINED_BY_CLANG
// #  undef __STDC_CONSTANT_MACROS
// #  undef __STDC_CONSTANT_MACROS_DEFINED_BY_CLANG
// # endif
// 
// #else
// 
// /* C99 7.18.1.1 Exact-width integer types.
//  * C99 7.18.1.2 Minimum-width integer types.
//  * C99 7.18.1.3 Fastest minimum-width integer types.
//  *
//  * The standard requires that exact-width type be defined for 8-, 16-, 32-, and
//  * 64-bit types if they are implemented. Other exact width types are optional.
//  * This implementation defines an exact-width types for every integer width
//  * that is represented in the standard integer types.
//  *
//  * The standard also requires minimum-width types be defined for 8-, 16-, 32-,
//  * and 64-bit widths regardless of whether there are corresponding exact-width
//  * types.
//  *
//  * To accommodate targets that are missing types that are exactly 8, 16, 32, or
//  * 64 bits wide, this implementation takes an approach of cascading
//  * redefinitions, redefining __int_leastN_t to successively smaller exact-width
//  * types. It is therefore important that the types are defined in order of
//  * descending widths.
//  *
//  * We currently assume that the minimum-width types and the fastest
//  * minimum-width types are the same. This is allowed by the standard, but is
//  * suboptimal.
//  *
//  * In violation of the standard, some targets do not implement a type that is
//  * wide enough to represent all of the required widths (8-, 16-, 32-, 64-bit).
//  * To accommodate these targets, a required minimum-width type is only
//  * defined if there exists an exact-width type of equal or greater width.
//  */
// 
// #ifdef __INT64_TYPE__
// # ifndef __int8_t_defined /* glibc sys/types.h also defines int64_t*/
// typedef __INT64_TYPE__ int64_t;
// # endif /* __int8_t_defined */
// typedef __UINT64_TYPE__ uint64_t;
// # undef __int_least64_t
// # define __int_least64_t int64_t
// # undef __uint_least64_t
// # define __uint_least64_t uint64_t
// # undef __int_least32_t
// # define __int_least32_t int64_t
// # undef __uint_least32_t
// # define __uint_least32_t uint64_t
// # undef __int_least16_t
// # define __int_least16_t int64_t
// # undef __uint_least16_t
// # define __uint_least16_t uint64_t
// # undef __int_least8_t
// # define __int_least8_t int64_t
// # undef __uint_least8_t
// # define __uint_least8_t uint64_t
// #endif /* __INT64_TYPE__ */
// 
// #ifdef __int_least64_t
// typedef __int_least64_t int_least64_t;
// typedef __uint_least64_t uint_least64_t;
// typedef __int_least64_t int_fast64_t;
// typedef __uint_least64_t uint_fast64_t;
// #endif /* __int_least64_t */
// 
// #ifdef __INT56_TYPE__
// typedef __INT56_TYPE__ int56_t;
// typedef __UINT56_TYPE__ uint56_t;
// typedef int56_t int_least56_t;
// typedef uint56_t uint_least56_t;
// typedef int56_t int_fast56_t;
// typedef uint56_t uint_fast56_t;
// # undef __int_least32_t
// # define __int_least32_t int56_t
// # undef __uint_least32_t
// # define __uint_least32_t uint56_t
// # undef __int_least16_t
// # define __int_least16_t int56_t
// # undef __uint_least16_t
// # define __uint_least16_t uint56_t
// # undef __int_least8_t
// # define __int_least8_t int56_t
// # undef __uint_least8_t
// # define __uint_least8_t uint56_t
// #endif /* __INT56_TYPE__ */
// 
// 
// #ifdef __INT48_TYPE__
// typedef __INT48_TYPE__ int48_t;
// typedef __UINT48_TYPE__ uint48_t;
// typedef int48_t int_least48_t;
// typedef uint48_t uint_least48_t;
// typedef int48_t int_fast48_t;
// typedef uint48_t uint_fast48_t;
// # undef __int_least32_t
// # define __int_least32_t int48_t
// # undef __uint_least32_t
// # define __uint_least32_t uint48_t
// # undef __int_least16_t
// # define __int_least16_t int48_t
// # undef __uint_least16_t
// # define __uint_least16_t uint48_t
// # undef __int_least8_t
// # define __int_least8_t int48_t
// # undef __uint_least8_t
// # define __uint_least8_t uint48_t
// #endif /* __INT48_TYPE__ */
// 
// 
// #ifdef __INT40_TYPE__
// typedef __INT40_TYPE__ int40_t;
// typedef __UINT40_TYPE__ uint40_t;
// typedef int40_t int_least40_t;
// typedef uint40_t uint_least40_t;
// typedef int40_t int_fast40_t;
// typedef uint40_t uint_fast40_t;
// # undef __int_least32_t
// # define __int_least32_t int40_t
// # undef __uint_least32_t
// # define __uint_least32_t uint40_t
// # undef __int_least16_t
// # define __int_least16_t int40_t
// # undef __uint_least16_t
// # define __uint_least16_t uint40_t
// # undef __int_least8_t
// # define __int_least8_t int40_t
// # undef __uint_least8_t
// # define __uint_least8_t uint40_t
// #endif /* __INT40_TYPE__ */
// 
// 
// #ifdef __INT32_TYPE__
// 
// # ifndef __int8_t_defined /* glibc sys/types.h also defines int32_t*/
// typedef __INT32_TYPE__ int32_t;
// # endif /* __int8_t_defined */
// 
// # ifndef __uint32_t_defined  /* more glibc compatibility */
// # define __uint32_t_defined
// typedef __UINT32_TYPE__ uint32_t;
// # endif /* __uint32_t_defined */
// 
// # undef __int_least32_t
// # define __int_least32_t int32_t
// # undef __uint_least32_t
// # define __uint_least32_t uint32_t
// # undef __int_least16_t
// # define __int_least16_t int32_t
// # undef __uint_least16_t
// # define __uint_least16_t uint32_t
// # undef __int_least8_t
// # define __int_least8_t int32_t
// # undef __uint_least8_t
// # define __uint_least8_t uint32_t
// #endif /* __INT32_TYPE__ */
// 
// #ifdef __int_least32_t
// typedef __int_least32_t int_least32_t;
// typedef __uint_least32_t uint_least32_t;
// typedef __int_least32_t int_fast32_t;
// typedef __uint_least32_t uint_fast32_t;
// #endif /* __int_least32_t */
// 
// #ifdef __INT24_TYPE__
// typedef __INT24_TYPE__ int24_t;
// typedef __UINT24_TYPE__ uint24_t;
// typedef int24_t int_least24_t;
// typedef uint24_t uint_least24_t;
// typedef int24_t int_fast24_t;
// typedef uint24_t uint_fast24_t;
// # undef __int_least16_t
// # define __int_least16_t int24_t
// # undef __uint_least16_t
// # define __uint_least16_t uint24_t
// # undef __int_least8_t
// # define __int_least8_t int24_t
// # undef __uint_least8_t
// # define __uint_least8_t uint24_t
// #endif /* __INT24_TYPE__ */
// 
// #ifdef __INT16_TYPE__
// #ifndef __int8_t_defined /* glibc sys/types.h also defines int16_t*/
// typedef __INT16_TYPE__ int16_t;
// #endif /* __int8_t_defined */
// typedef __UINT16_TYPE__ uint16_t;
// # undef __int_least16_t
// # define __int_least16_t int16_t
// # undef __uint_least16_t
// # define __uint_least16_t uint16_t
// # undef __int_least8_t
// # define __int_least8_t int16_t
// # undef __uint_least8_t
// # define __uint_least8_t uint16_t
// #endif /* __INT16_TYPE__ */
// 
// #ifdef __int_least16_t
// typedef __int_least16_t int_least16_t;
// typedef __uint_least16_t uint_least16_t;
// typedef __int_least16_t int_fast16_t;
// typedef __uint_least16_t uint_fast16_t;
// #endif /* __int_least16_t */
// 
// 
// #ifdef __INT8_TYPE__
// #ifndef __int8_t_defined  /* glibc sys/types.h also defines int8_t*/
// typedef __INT8_TYPE__ int8_t;
// #endif /* __int8_t_defined */
// typedef __UINT8_TYPE__ uint8_t;
// # undef __int_least8_t
// # define __int_least8_t int8_t
// # undef __uint_least8_t
// # define __uint_least8_t uint8_t
// #endif /* __INT8_TYPE__ */
// 
// #ifdef __int_least8_t
// typedef __int_least8_t int_least8_t;
// typedef __uint_least8_t uint_least8_t;
// typedef __int_least8_t int_fast8_t;
// typedef __uint_least8_t uint_fast8_t;
// #endif /* __int_least8_t */
// 
// /* prevent glibc sys/types.h from defining conflicting types */
// #ifndef __int8_t_defined
// # define __int8_t_defined
// #endif /* __int8_t_defined */
// 
// /* C99 7.18.1.4 Integer types capable of holding object pointers.
//  */
// #define __stdint_join3(a,b,c) a ## b ## c
// 
// #ifndef _INTPTR_T
// #ifndef __intptr_t_defined
// typedef __INTPTR_TYPE__ intptr_t;
// #define __intptr_t_defined
// #define _INTPTR_T
// #endif
// #endif
// 
// #ifndef _UINTPTR_T
// typedef __UINTPTR_TYPE__ uintptr_t;
// #define _UINTPTR_T
// #endif
// 
// /* C99 7.18.1.5 Greatest-width integer types.
//  */
// typedef __INTMAX_TYPE__  intmax_t;
// typedef __UINTMAX_TYPE__ uintmax_t;
// 
// /* C99 7.18.4 Macros for minimum-width integer constants.
//  *
//  * The standard requires that integer constant macros be defined for all the
//  * minimum-width types defined above. As 8-, 16-, 32-, and 64-bit minimum-width
//  * types are required, the corresponding integer constant macros are defined
//  * here. This implementation also defines minimum-width types for every other
//  * integer width that the target implements, so corresponding macros are
//  * defined below, too.
//  *
//  * Note that C++ should not check __STDC_CONSTANT_MACROS here, contrary to the
//  * claims of the C standard (see C++ 18.3.1p2, [cstdint.syn]).
//  */
// 
// #ifdef __int_least64_t
// #define INT64_C(v) __INT64_C(v)
// #define UINT64_C(v) __UINT64_C(v)
// #endif /* __int_least64_t */
// 
// 
// #ifdef __INT56_TYPE__
// #define INT56_C(v) __INT56_C(v)
// #define UINT56_C(v) __UINT56_C(v)
// #endif /* __INT56_TYPE__ */
// 
// 
// #ifdef __INT48_TYPE__
// #define INT48_C(v) __INT48_C(v)
// #define UINT48_C(v) __UINT48_C(v)
// #endif /* __INT48_TYPE__ */
// 
// 
// #ifdef __INT40_TYPE__
// #define INT40_C(v) __INT40_C(v)
// #define UINT40_C(v) __UINT40_C(v)
// #endif /* __INT40_TYPE__ */
// 
// 
// #ifdef __int_least32_t
// #define INT32_C(v) __INT32_C(v)
// #define UINT32_C(v) __UINT32_C(v)
// #endif /* __int_least32_t */
// 
// 
// #ifdef __INT24_TYPE__
// #define INT24_C(v) __INT24_C(v)
// #define UINT24_C(v) __UINT24_C(v)
// #endif /* __INT24_TYPE__ */
// 
// 
// #ifdef __int_least16_t
// #define INT16_C(v) __INT16_C(v)
// #define UINT16_C(v) __UINT16_C(v)
// #endif /* __int_least16_t */
// 
// 
// #ifdef __int_least8_t
// #define INT8_C(v) __INT8_C(v)
// #define UINT8_C(v) __UINT8_C(v)
// #endif /* __int_least8_t */
// 
// 
// /* C99 7.18.2.1 Limits of exact-width integer types.
//  * C99 7.18.2.2 Limits of minimum-width integer types.
//  * C99 7.18.2.3 Limits of fastest minimum-width integer types.
//  *
//  * The presence of limit macros are completely optional in C99.  This
//  * implementation defines limits for all of the types (exact- and
//  * minimum-width) that it defines above, using the limits of the minimum-width
//  * type for any types that do not have exact-width representations.
//  *
//  * As in the type definitions, this section takes an approach of
//  * successive-shrinking to determine which limits to use for the standard (8,
//  * 16, 32, 64) bit widths when they don't have exact representations. It is
//  * therefore important that the definitions be kept in order of decending
//  * widths.
//  *
//  * Note that C++ should not check __STDC_LIMIT_MACROS here, contrary to the
//  * claims of the C standard (see C++ 18.3.1p2, [cstdint.syn]).
//  */
// 
// #ifdef __INT64_TYPE__
// # define INT64_MAX           INT64_C( 9223372036854775807)
// # define INT64_MIN         (-INT64_C( 9223372036854775807)-1)
// # define UINT64_MAX         UINT64_C(18446744073709551615)
// 
// #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
// # define UINT64_WIDTH         64
// # define INT64_WIDTH          UINT64_WIDTH
// 
// # define __UINT_LEAST64_WIDTH UINT64_WIDTH
// # undef __UINT_LEAST32_WIDTH
// # define __UINT_LEAST32_WIDTH UINT64_WIDTH
// # undef __UINT_LEAST16_WIDTH
// # define __UINT_LEAST16_WIDTH UINT64_WIDTH
// # undef __UINT_LEAST8_MAX
// # define __UINT_LEAST8_MAX UINT64_MAX
// #endif /* __STDC_VERSION__ */
// 
// # define __INT_LEAST64_MIN   INT64_MIN
// # define __INT_LEAST64_MAX   INT64_MAX
// # define __UINT_LEAST64_MAX UINT64_MAX
// # undef __INT_LEAST32_MIN
// # define __INT_LEAST32_MIN   INT64_MIN
// # undef __INT_LEAST32_MAX
// # define __INT_LEAST32_MAX   INT64_MAX
// # undef __UINT_LEAST32_MAX
// # define __UINT_LEAST32_MAX UINT64_MAX
// # undef __INT_LEAST16_MIN
// # define __INT_LEAST16_MIN   INT64_MIN
// # undef __INT_LEAST16_MAX
// # define __INT_LEAST16_MAX   INT64_MAX
// # undef __UINT_LEAST16_MAX
// # define __UINT_LEAST16_MAX UINT64_MAX
// # undef __INT_LEAST8_MIN
// # define __INT_LEAST8_MIN    INT64_MIN
// # undef __INT_LEAST8_MAX
// # define __INT_LEAST8_MAX    INT64_MAX
// # undef __UINT_LEAST8_MAX
// # define __UINT_LEAST8_MAX  UINT64_MAX
// #endif /* __INT64_TYPE__ */
// 
// #ifdef __INT_LEAST64_MIN
// # define INT_LEAST64_MIN   __INT_LEAST64_MIN
// # define INT_LEAST64_MAX   __INT_LEAST64_MAX
// # define UINT_LEAST64_MAX __UINT_LEAST64_MAX
// # define INT_FAST64_MIN    __INT_LEAST64_MIN
// # define INT_FAST64_MAX    __INT_LEAST64_MAX
// # define UINT_FAST64_MAX  __UINT_LEAST64_MAX
// 
// #if defined(__STDC_VERSION__) &&  __STDC_VERSION__ >= 202311L
// # define UINT_LEAST64_WIDTH __UINT_LEAST64_WIDTH
// # define INT_LEAST64_WIDTH  UINT_LEAST64_WIDTH
// # define UINT_FAST64_WIDTH  __UINT_LEAST64_WIDTH
// # define INT_FAST64_WIDTH   UINT_FAST64_WIDTH
// #endif /* __STDC_VERSION__ */
// #endif /* __INT_LEAST64_MIN */
// 
// 
// #ifdef __INT56_TYPE__
// # define INT56_MAX           INT56_C(36028797018963967)
// # define INT56_MIN         (-INT56_C(36028797018963967)-1)
// # define UINT56_MAX         UINT56_C(72057594037927935)
// # define INT_LEAST56_MIN     INT56_MIN
// # define INT_LEAST56_MAX     INT56_MAX
// # define UINT_LEAST56_MAX   UINT56_MAX
// # define INT_FAST56_MIN      INT56_MIN
// # define INT_FAST56_MAX      INT56_MAX
// # define UINT_FAST56_MAX    UINT56_MAX
// 
// # undef __INT_LEAST32_MIN
// # define __INT_LEAST32_MIN   INT56_MIN
// # undef __INT_LEAST32_MAX
// # define __INT_LEAST32_MAX   INT56_MAX
// # undef __UINT_LEAST32_MAX
// # define __UINT_LEAST32_MAX UINT56_MAX
// # undef __INT_LEAST16_MIN
// # define __INT_LEAST16_MIN   INT56_MIN
// # undef __INT_LEAST16_MAX
// # define __INT_LEAST16_MAX   INT56_MAX
// # undef __UINT_LEAST16_MAX
// # define __UINT_LEAST16_MAX UINT56_MAX
// # undef __INT_LEAST8_MIN
// # define __INT_LEAST8_MIN    INT56_MIN
// # undef __INT_LEAST8_MAX
// # define __INT_LEAST8_MAX    INT56_MAX
// # undef __UINT_LEAST8_MAX
// # define __UINT_LEAST8_MAX  UINT56_MAX
// 
// #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
// # define UINT56_WIDTH         56
// # define INT56_WIDTH          UINT56_WIDTH
// # define UINT_LEAST56_WIDTH   UINT56_WIDTH
// # define INT_LEAST56_WIDTH    UINT_LEAST56_WIDTH
// # define UINT_FAST56_WIDTH    UINT56_WIDTH
// # define INT_FAST56_WIDTH     UINT_FAST56_WIDTH
// # undef __UINT_LEAST32_WIDTH
// # define __UINT_LEAST32_WIDTH UINT56_WIDTH
// # undef __UINT_LEAST16_WIDTH
// # define __UINT_LEAST16_WIDTH UINT56_WIDTH
// # undef __UINT_LEAST8_WIDTH
// # define __UINT_LEAST8_WIDTH  UINT56_WIDTH
// #endif /* __STDC_VERSION__ */
// #endif /* __INT56_TYPE__ */
// 
// 
// #ifdef __INT48_TYPE__
// # define INT48_MAX           INT48_C(140737488355327)
// # define INT48_MIN         (-INT48_C(140737488355327)-1)
// # define UINT48_MAX         UINT48_C(281474976710655)
// # define INT_LEAST48_MIN     INT48_MIN
// # define INT_LEAST48_MAX     INT48_MAX
// # define UINT_LEAST48_MAX   UINT48_MAX
// # define INT_FAST48_MIN      INT48_MIN
// # define INT_FAST48_MAX      INT48_MAX
// # define UINT_FAST48_MAX    UINT48_MAX
// 
// # undef __INT_LEAST32_MIN
// # define __INT_LEAST32_MIN   INT48_MIN
// # undef __INT_LEAST32_MAX
// # define __INT_LEAST32_MAX   INT48_MAX
// # undef __UINT_LEAST32_MAX
// # define __UINT_LEAST32_MAX UINT48_MAX
// # undef __INT_LEAST16_MIN
// # define __INT_LEAST16_MIN   INT48_MIN
// # undef __INT_LEAST16_MAX
// # define __INT_LEAST16_MAX   INT48_MAX
// # undef __UINT_LEAST16_MAX
// # define __UINT_LEAST16_MAX UINT48_MAX
// # undef __INT_LEAST8_MIN
// # define __INT_LEAST8_MIN    INT48_MIN
// # undef __INT_LEAST8_MAX
// # define __INT_LEAST8_MAX    INT48_MAX
// # undef __UINT_LEAST8_MAX
// # define __UINT_LEAST8_MAX  UINT48_MAX
// 
// #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
// #define UINT48_WIDTH         48
// #define INT48_WIDTH          UINT48_WIDTH
// #define UINT_LEAST48_WIDTH   UINT48_WIDTH
// #define INT_LEAST48_WIDTH    UINT_LEAST48_WIDTH
// #define UINT_FAST48_WIDTH    UINT48_WIDTH
// #define INT_FAST48_WIDTH     UINT_FAST48_WIDTH
// #undef __UINT_LEAST32_WIDTH
// #define __UINT_LEAST32_WIDTH UINT48_WIDTH
// # undef __UINT_LEAST16_WIDTH
// #define __UINT_LEAST16_WIDTH UINT48_WIDTH
// # undef __UINT_LEAST8_WIDTH
// #define __UINT_LEAST8_WIDTH  UINT48_WIDTH
// #endif /* __STDC_VERSION__ */
// #endif /* __INT48_TYPE__ */
// 
// 
// #ifdef __INT40_TYPE__
// # define INT40_MAX           INT40_C(549755813887)
// # define INT40_MIN         (-INT40_C(549755813887)-1)
// # define UINT40_MAX         UINT40_C(1099511627775)
// # define INT_LEAST40_MIN     INT40_MIN
// # define INT_LEAST40_MAX     INT40_MAX
// # define UINT_LEAST40_MAX   UINT40_MAX
// # define INT_FAST40_MIN      INT40_MIN
// # define INT_FAST40_MAX      INT40_MAX
// # define UINT_FAST40_MAX    UINT40_MAX
// 
// # undef __INT_LEAST32_MIN
// # define __INT_LEAST32_MIN   INT40_MIN
// # undef __INT_LEAST32_MAX
// # define __INT_LEAST32_MAX   INT40_MAX
// # undef __UINT_LEAST32_MAX
// # define __UINT_LEAST32_MAX UINT40_MAX
// # undef __INT_LEAST16_MIN
// # define __INT_LEAST16_MIN   INT40_MIN
// # undef __INT_LEAST16_MAX
// # define __INT_LEAST16_MAX   INT40_MAX
// # undef __UINT_LEAST16_MAX
// # define __UINT_LEAST16_MAX UINT40_MAX
// # undef __INT_LEAST8_MIN
// # define __INT_LEAST8_MIN    INT40_MIN
// # undef __INT_LEAST8_MAX
// # define __INT_LEAST8_MAX    INT40_MAX
// # undef __UINT_LEAST8_MAX
// # define __UINT_LEAST8_MAX  UINT40_MAX
// 
// #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
// # define UINT40_WIDTH         40
// # define INT40_WIDTH          UINT40_WIDTH
// # define UINT_LEAST40_WIDTH   UINT40_WIDTH
// # define INT_LEAST40_WIDTH    UINT_LEAST40_WIDTH
// # define UINT_FAST40_WIDTH    UINT40_WIDTH
// # define INT_FAST40_WIDTH     UINT_FAST40_WIDTH
// # undef __UINT_LEAST32_WIDTH
// # define __UINT_LEAST32_WIDTH UINT40_WIDTH
// # undef __UINT_LEAST16_WIDTH
// # define __UINT_LEAST16_WIDTH UINT40_WIDTH
// # undef __UINT_LEAST8_WIDTH
// # define __UINT_LEAST8_WIDTH  UINT40_WIDTH
// #endif /* __STDC_VERSION__ */
// #endif /* __INT40_TYPE__ */
// 
// 
// #ifdef __INT32_TYPE__
// # define INT32_MAX           INT32_C(2147483647)
// # define INT32_MIN         (-INT32_C(2147483647)-1)
// # define UINT32_MAX         UINT32_C(4294967295)
// 
// # undef __INT_LEAST32_MIN
// # define __INT_LEAST32_MIN   INT32_MIN
// # undef __INT_LEAST32_MAX
// # define __INT_LEAST32_MAX   INT32_MAX
// # undef __UINT_LEAST32_MAX
// # define __UINT_LEAST32_MAX UINT32_MAX
// # undef __INT_LEAST16_MIN
// # define __INT_LEAST16_MIN   INT32_MIN
// # undef __INT_LEAST16_MAX
// # define __INT_LEAST16_MAX   INT32_MAX
// # undef __UINT_LEAST16_MAX
// # define __UINT_LEAST16_MAX UINT32_MAX
// # undef __INT_LEAST8_MIN
// # define __INT_LEAST8_MIN    INT32_MIN
// # undef __INT_LEAST8_MAX
// # define __INT_LEAST8_MAX    INT32_MAX
// # undef __UINT_LEAST8_MAX
// # define __UINT_LEAST8_MAX  UINT32_MAX
// 
// #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
// # define UINT32_WIDTH         32
// # define INT32_WIDTH          UINT32_WIDTH
// # undef __UINT_LEAST32_WIDTH
// # define __UINT_LEAST32_WIDTH UINT32_WIDTH
// # undef __UINT_LEAST16_WIDTH
// # define __UINT_LEAST16_WIDTH UINT32_WIDTH
// # undef __UINT_LEAST8_WIDTH
// # define __UINT_LEAST8_WIDTH  UINT32_WIDTH
// #endif /* __STDC_VERSION__ */
// #endif /* __INT32_TYPE__ */
// 
// #ifdef __INT_LEAST32_MIN
// # define INT_LEAST32_MIN   __INT_LEAST32_MIN
// # define INT_LEAST32_MAX   __INT_LEAST32_MAX
// # define UINT_LEAST32_MAX __UINT_LEAST32_MAX
// # define INT_FAST32_MIN    __INT_LEAST32_MIN
// # define INT_FAST32_MAX    __INT_LEAST32_MAX
// # define UINT_FAST32_MAX  __UINT_LEAST32_MAX
// 
// #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
// # define UINT_LEAST32_WIDTH __UINT_LEAST32_WIDTH
// # define INT_LEAST32_WIDTH  UINT_LEAST32_WIDTH
// # define UINT_FAST32_WIDTH  __UINT_LEAST32_WIDTH
// # define INT_FAST32_WIDTH   UINT_FAST32_WIDTH
// #endif /* __STDC_VERSION__ */
// #endif /* __INT_LEAST32_MIN */
// 
// 
// #ifdef __INT24_TYPE__
// # define INT24_MAX           INT24_C(8388607)
// # define INT24_MIN         (-INT24_C(8388607)-1)
// # define UINT24_MAX         UINT24_C(16777215)
// # define INT_LEAST24_MIN     INT24_MIN
// # define INT_LEAST24_MAX     INT24_MAX
// # define UINT_LEAST24_MAX   UINT24_MAX
// # define INT_FAST24_MIN      INT24_MIN
// # define INT_FAST24_MAX      INT24_MAX
// # define UINT_FAST24_MAX    UINT24_MAX
// 
// # undef __INT_LEAST16_MIN
// # define __INT_LEAST16_MIN   INT24_MIN
// # undef __INT_LEAST16_MAX
// # define __INT_LEAST16_MAX   INT24_MAX
// # undef __UINT_LEAST16_MAX
// # define __UINT_LEAST16_MAX UINT24_MAX
// # undef __INT_LEAST8_MIN
// # define __INT_LEAST8_MIN    INT24_MIN
// # undef __INT_LEAST8_MAX
// # define __INT_LEAST8_MAX    INT24_MAX
// # undef __UINT_LEAST8_MAX
// # define __UINT_LEAST8_MAX  UINT24_MAX
// 
// #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
// # define UINT24_WIDTH         24
// # define INT24_WIDTH          UINT24_WIDTH
// # define UINT_LEAST24_WIDTH   UINT24_WIDTH
// # define INT_LEAST24_WIDTH    UINT_LEAST24_WIDTH
// # define UINT_FAST24_WIDTH    UINT24_WIDTH
// # define INT_FAST24_WIDTH     UINT_FAST24_WIDTH
// # undef __UINT_LEAST16_WIDTH
// # define __UINT_LEAST16_WIDTH UINT24_WIDTH
// # undef __UINT_LEAST8_WIDTH
// # define __UINT_LEAST8_WIDTH  UINT24_WIDTH
// #endif /* __STDC_VERSION__ */
// #endif /* __INT24_TYPE__ */
// 
// 
// #ifdef __INT16_TYPE__
// #define INT16_MAX            INT16_C(32767)
// #define INT16_MIN          (-INT16_C(32767)-1)
// #define UINT16_MAX          UINT16_C(65535)
// 
// # undef __INT_LEAST16_MIN
// # define __INT_LEAST16_MIN   INT16_MIN
// # undef __INT_LEAST16_MAX
// # define __INT_LEAST16_MAX   INT16_MAX
// # undef __UINT_LEAST16_MAX
// # define __UINT_LEAST16_MAX UINT16_MAX
// # undef __INT_LEAST8_MIN
// # define __INT_LEAST8_MIN    INT16_MIN
// # undef __INT_LEAST8_MAX
// # define __INT_LEAST8_MAX    INT16_MAX
// # undef __UINT_LEAST8_MAX
// # define __UINT_LEAST8_MAX  UINT16_MAX
// 
// #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
// # define UINT16_WIDTH         16
// # define INT16_WIDTH          UINT16_WIDTH
// # undef __UINT_LEAST16_WIDTH
// # define __UINT_LEAST16_WIDTH UINT16_WIDTH
// # undef __UINT_LEAST8_WIDTH
// # define __UINT_LEAST8_WIDTH  UINT16_WIDTH
// #endif /* __STDC_VERSION__ */
// #endif /* __INT16_TYPE__ */
// 
// #ifdef __INT_LEAST16_MIN
// # define INT_LEAST16_MIN   __INT_LEAST16_MIN
// # define INT_LEAST16_MAX   __INT_LEAST16_MAX
// # define UINT_LEAST16_MAX __UINT_LEAST16_MAX
// # define INT_FAST16_MIN    __INT_LEAST16_MIN
// # define INT_FAST16_MAX    __INT_LEAST16_MAX
// # define UINT_FAST16_MAX  __UINT_LEAST16_MAX
// 
// #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
// # define UINT_LEAST16_WIDTH __UINT_LEAST16_WIDTH
// # define INT_LEAST16_WIDTH  UINT_LEAST16_WIDTH
// # define UINT_FAST16_WIDTH  __UINT_LEAST16_WIDTH
// # define INT_FAST16_WIDTH   UINT_FAST16_WIDTH
// #endif /* __STDC_VERSION__ */
// #endif /* __INT_LEAST16_MIN */
// 
// 
// #ifdef __INT8_TYPE__
// # define INT8_MAX            INT8_C(127)
// # define INT8_MIN          (-INT8_C(127)-1)
// # define UINT8_MAX          UINT8_C(255)
// 
// # undef __INT_LEAST8_MIN
// # define __INT_LEAST8_MIN    INT8_MIN
// # undef __INT_LEAST8_MAX
// # define __INT_LEAST8_MAX    INT8_MAX
// # undef __UINT_LEAST8_MAX
// # define __UINT_LEAST8_MAX  UINT8_MAX
// 
// #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
// # define UINT8_WIDTH         8
// # define INT8_WIDTH          UINT8_WIDTH
// # undef __UINT_LEAST8_WIDTH
// # define __UINT_LEAST8_WIDTH UINT8_WIDTH
// #endif /* __STDC_VERSION__ */
// #endif /* __INT8_TYPE__ */
// 
// #ifdef __INT_LEAST8_MIN
// # define INT_LEAST8_MIN   __INT_LEAST8_MIN
// # define INT_LEAST8_MAX   __INT_LEAST8_MAX
// # define UINT_LEAST8_MAX __UINT_LEAST8_MAX
// # define INT_FAST8_MIN    __INT_LEAST8_MIN
// # define INT_FAST8_MAX    __INT_LEAST8_MAX
// # define UINT_FAST8_MAX  __UINT_LEAST8_MAX
// 
// #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
// # define UINT_LEAST8_WIDTH __UINT_LEAST8_WIDTH
// # define INT_LEAST8_WIDTH  UINT_LEAST8_WIDTH
// # define UINT_FAST8_WIDTH  __UINT_LEAST8_WIDTH
// # define INT_FAST8_WIDTH   UINT_FAST8_WIDTH
// #endif /* __STDC_VERSION__ */
// #endif /* __INT_LEAST8_MIN */
// 
// /* Some utility macros */
// #define  __INTN_MIN(n)  __stdint_join3( INT, n, _MIN)
// #define  __INTN_MAX(n)  __stdint_join3( INT, n, _MAX)
// #define __UINTN_MAX(n)  __stdint_join3(UINT, n, _MAX)
// #define  __INTN_C(n, v) __stdint_join3( INT, n, _C(v))
// #define __UINTN_C(n, v) __stdint_join3(UINT, n, _C(v))
// 
// /* C99 7.18.2.4 Limits of integer types capable of holding object pointers. */
// /* C99 7.18.3 Limits of other integer types. */
// 
// #define  INTPTR_MIN  (-__INTPTR_MAX__-1)
// #define  INTPTR_MAX    __INTPTR_MAX__
// #define UINTPTR_MAX   __UINTPTR_MAX__
// #define PTRDIFF_MIN (-__PTRDIFF_MAX__-1)
// #define PTRDIFF_MAX   __PTRDIFF_MAX__
// #define    SIZE_MAX      __SIZE_MAX__
// 
// /* C23 7.22.2.4 Width of integer types capable of holding object pointers. */
// #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
// /* NB: The C standard requires that these be the same value, but the compiler
//    exposes separate internal width macros. */
// #define INTPTR_WIDTH  __INTPTR_WIDTH__
// #define UINTPTR_WIDTH __UINTPTR_WIDTH__
// #endif
// 
// /* ISO9899:2011 7.20 (C11 Annex K): Define RSIZE_MAX if __STDC_WANT_LIB_EXT1__
//  * is enabled. */
// #if defined(__STDC_WANT_LIB_EXT1__) && __STDC_WANT_LIB_EXT1__ >= 1
// #define   RSIZE_MAX            (SIZE_MAX >> 1)
// #endif
// 
// /* C99 7.18.2.5 Limits of greatest-width integer types. */
// #define  INTMAX_MIN (-__INTMAX_MAX__-1)
// #define  INTMAX_MAX   __INTMAX_MAX__
// #define UINTMAX_MAX  __UINTMAX_MAX__
// 
// /* C23 7.22.2.5 Width of greatest-width integer types. */
// #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
// /* NB: The C standard requires that these be the same value, but the compiler
//    exposes separate internal width macros. */
// #define INTMAX_WIDTH __INTMAX_WIDTH__
// #define UINTMAX_WIDTH __UINTMAX_WIDTH__
// #endif
// 
// /* C99 7.18.3 Limits of other integer types. */
// #define SIG_ATOMIC_MIN __SIG_ATOMIC_MIN__
// #define SIG_ATOMIC_MAX __SIG_ATOMIC_MAX__
// #define WINT_MIN __WINT_MIN__
// #define WINT_MAX __WINT_MAX__
// 
// #ifndef WCHAR_MAX
// # define WCHAR_MAX __WCHAR_MAX__
// #endif
// #ifndef WCHAR_MIN
// #define WCHAR_MIN __WCHAR_MIN__
// #endif
// 
// /* 7.18.4.2 Macros for greatest-width integer constants. */
// #define  INTMAX_C(v) __INTMAX_C(v)
// #define UINTMAX_C(v) __UINTMAX_C(v)
// 
// /* C23 7.22.3.x Width of other integer types. */
// #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
// #define PTRDIFF_WIDTH    __PTRDIFF_WIDTH__
// #define SIG_ATOMIC_WIDTH __SIG_ATOMIC_WIDTH__
// #define SIZE_WIDTH       __SIZE_WIDTH__
// #define WCHAR_WIDTH      __WCHAR_WIDTH__
// #define WINT_WIDTH       __WINT_WIDTH__
// #endif
// 
// #endif /* __STDC_HOSTED__ */
// #endif /* __MVS__ */
// #endif /* __CLANG_STDINT_H */
// End provenance source

// Provenance source: freebsd/sys/sys/types.h sha256=e1dfee28c1a7ec6d7428e775e83ae3b44f0f9260b76812fb1372cdc63a834b01
// /*-
//  * SPDX-License-Identifier: BSD-3-Clause
//  *
//  * Copyright (c) 1982, 1986, 1991, 1993, 1994
//  *	The Regents of the University of California.  All rights reserved.
//  * (c) UNIX System Laboratories, Inc.
//  * All or some portions of this file are derived from material licensed
//  * to the University of California by American Telephone and Telegraph
//  * Co. or Unix System Laboratories, Inc. and are reproduced herein with
//  * the permission of UNIX System Laboratories, Inc.
//  *
//  * Redistribution and use in source and binary forms, with or without
//  * modification, are permitted provided that the following conditions
//  * are met:
//  * 1. Redistributions of source code must retain the above copyright
//  *    notice, this list of conditions and the following disclaimer.
//  * 2. Redistributions in binary form must reproduce the above copyright
//  *    notice, this list of conditions and the following disclaimer in the
//  *    documentation and/or other materials provided with the distribution.
//  * 3. Neither the name of the University nor the names of its contributors
//  *    may be used to endorse or promote products derived from this software
//  *    without specific prior written permission.
//  *
//  * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
//  * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
//  * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
//  * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
//  * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
//  * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
//  * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
//  * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
//  * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
//  * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
//  * SUCH DAMAGE.
//  *
//  *	@(#)types.h	8.6 (Berkeley) 2/19/95
//  */
// 
// #ifndef _SYS_TYPES_H_
// #define	_SYS_TYPES_H_
// 
// #include <sys/cdefs.h>
// 
// /* Machine type dependent parameters. */
// #include <machine/endian.h>
// #include <sys/_types.h>
// 
// #include <sys/_pthreadtypes.h>
// 
// #if __BSD_VISIBLE
// typedef	unsigned char	u_char;
// typedef	unsigned short	u_short;
// typedef	unsigned int	u_int;
// typedef	unsigned long	u_long;
// #ifndef _KERNEL
// typedef	unsigned short	ushort;		/* Sys V compatibility */
// typedef	unsigned int	uint;		/* Sys V compatibility */
// #endif
// #endif
// 
// /*
//  * XXX POSIX sized integrals that should appear only in <sys/stdint.h>.
//  */
// #include <sys/_stdint.h>
// 
// typedef __uint8_t	u_int8_t;	/* unsigned integrals (deprecated) */
// typedef __uint16_t	u_int16_t;
// typedef __uint32_t	u_int32_t;
// typedef __uint64_t	u_int64_t;
// 
// typedef	__uint64_t	u_quad_t;	/* quads (deprecated) */
// typedef	__int64_t	quad_t;
// typedef	quad_t *	qaddr_t;
// 
// typedef	char *		caddr_t;	/* core address */
// typedef	const char *	c_caddr_t;	/* core address, pointer to const */
// 
// #ifndef _BLKSIZE_T_DECLARED
// typedef	__blksize_t	blksize_t;
// #define	_BLKSIZE_T_DECLARED
// #endif
// 
// typedef	__cpuwhich_t	cpuwhich_t;
// typedef	__cpulevel_t	cpulevel_t;
// typedef	__cpusetid_t	cpusetid_t;
// 
// #ifndef _BLKCNT_T_DECLARED
// typedef	__blkcnt_t	blkcnt_t;
// #define	_BLKCNT_T_DECLARED
// #endif
// 
// #ifndef _CLOCK_T_DECLARED
// typedef	__clock_t	clock_t;
// #define	_CLOCK_T_DECLARED
// #endif
// 
// #ifndef _CLOCKID_T_DECLARED
// typedef	__clockid_t	clockid_t;
// #define	_CLOCKID_T_DECLARED
// #endif
// 
// typedef	__critical_t	critical_t;	/* Critical section value */
// typedef	__daddr_t	daddr_t;	/* disk address */
// 
// #ifndef _DEV_T_DECLARED
// typedef	__dev_t		dev_t;		/* device number or struct cdev */
// #define	_DEV_T_DECLARED
// #endif
// 
// #ifndef _FFLAGS_T_DECLARED
// typedef	__fflags_t	fflags_t;	/* file flags */
// #define	_FFLAGS_T_DECLARED
// #endif
// 
// typedef	__fixpt_t	fixpt_t;	/* fixed point number */
// 
// #ifndef _FSBLKCNT_T_DECLARED		/* for statvfs() */
// typedef	__fsblkcnt_t	fsblkcnt_t;
// typedef	__fsfilcnt_t	fsfilcnt_t;
// #define	_FSBLKCNT_T_DECLARED
// #endif
// 
// #ifndef _GID_T_DECLARED
// typedef	__gid_t		gid_t;		/* group id */
// #define	_GID_T_DECLARED
// #endif
// 
// #ifndef _IN_ADDR_T_DECLARED
// typedef	__uint32_t	in_addr_t;	/* base type for internet address */
// #define	_IN_ADDR_T_DECLARED
// #endif
// 
// #ifndef _IN_PORT_T_DECLARED
// typedef	__uint16_t	in_port_t;
// #define	_IN_PORT_T_DECLARED
// #endif
// 
// #ifndef _ID_T_DECLARED
// typedef	__id_t		id_t;		/* can hold a uid_t or pid_t */
// #define	_ID_T_DECLARED
// #endif
// 
// #ifndef _INO_T_DECLARED
// typedef	__ino_t		ino_t;		/* inode number */
// #define	_INO_T_DECLARED
// #endif
// 
// #ifndef _KEY_T_DECLARED
// typedef	__key_t		key_t;		/* IPC key (for Sys V IPC) */
// #define	_KEY_T_DECLARED
// #endif
// 
// #ifndef _LWPID_T_DECLARED
// typedef	__lwpid_t	lwpid_t;	/* Thread ID (a.k.a. LWP) */
// #define	_LWPID_T_DECLARED
// #endif
// 
// #ifndef _MODE_T_DECLARED
// typedef	__mode_t	mode_t;		/* permissions */
// #define	_MODE_T_DECLARED
// #endif
// 
// #ifndef _ACCMODE_T_DECLARED
// typedef	__accmode_t	accmode_t;	/* access permissions */
// #define	_ACCMODE_T_DECLARED
// #endif
// 
// #ifndef _NLINK_T_DECLARED
// typedef	__nlink_t	nlink_t;	/* link count */
// #define	_NLINK_T_DECLARED
// #endif
// 
// #ifndef _OFF_T_DECLARED
// typedef	__off_t		off_t;		/* file offset */
// #define	_OFF_T_DECLARED
// #endif
// 
// #ifndef _OFF64_T_DECLARED
// typedef	__off64_t	off64_t;	/* file offset (alias) */
// #define	_OFF64_T_DECLARED
// #endif
// 
// #ifndef _PID_T_DECLARED
// typedef	__pid_t		pid_t;		/* process id */
// #define	_PID_T_DECLARED
// #endif
// 
// typedef	__register_t	register_t;
// 
// #ifndef _RLIM_T_DECLARED
// typedef	__rlim_t	rlim_t;		/* resource limit */
// #define	_RLIM_T_DECLARED
// #endif
// 
// typedef	__int64_t	sbintime_t;
// 
// typedef	__segsz_t	segsz_t;	/* segment size (in pages) */
// 
// #ifndef _SIZE_T_DECLARED
// typedef	__size_t	size_t;
// #define	_SIZE_T_DECLARED
// #endif
// 
// #ifndef _SSIZE_T_DECLARED
// typedef	__ssize_t	ssize_t;
// #define	_SSIZE_T_DECLARED
// #endif
// 
// #ifndef _SUSECONDS_T_DECLARED
// typedef	__suseconds_t	suseconds_t;	/* microseconds (signed) */
// #define	_SUSECONDS_T_DECLARED
// #endif
// 
// #ifndef _TIME_T_DECLARED
// typedef	__time_t	time_t;
// #define	_TIME_T_DECLARED
// #endif
// 
// #ifndef _TIMER_T_DECLARED
// typedef	__timer_t	timer_t;
// #define	_TIMER_T_DECLARED
// #endif
// 
// #ifndef _MQD_T_DECLARED
// typedef	__mqd_t	mqd_t;
// #define	_MQD_T_DECLARED
// #endif
// 
// typedef	__u_register_t	u_register_t;
// 
// #ifndef _UID_T_DECLARED
// typedef	__uid_t		uid_t;		/* user id */
// #define	_UID_T_DECLARED
// #endif
// 
// #ifndef _USECONDS_T_DECLARED
// typedef	__useconds_t	useconds_t;	/* microseconds (unsigned) */
// #define	_USECONDS_T_DECLARED
// #endif
// 
// #ifndef _CAP_IOCTL_T_DECLARED
// #define	_CAP_IOCTL_T_DECLARED
// typedef	unsigned long	cap_ioctl_t;
// #endif
// 
// #ifndef _CAP_RIGHTS_T_DECLARED
// #define	_CAP_RIGHTS_T_DECLARED
// struct cap_rights;
// 
// typedef	struct cap_rights	cap_rights_t;
// #endif
// 
// /*
//  * Types suitable for exporting physical addresses, virtual addresses
//  * (pointers), and memory object sizes from the kernel independent of native
//  * word size.  These should be used in place of vm_paddr_t, (u)intptr_t, and
//  * size_t in structs which contain such types that are shared with userspace.
//  */
// typedef	__uint64_t	kpaddr_t;
// typedef	__uint64_t	kvaddr_t;
// typedef	__uint64_t	ksize_t;
// typedef	__int64_t	kssize_t;
// 
// typedef	__vm_offset_t	vm_offset_t;
// typedef	__uint64_t	vm_ooffset_t;
// typedef	__vm_paddr_t	vm_paddr_t;
// typedef	__uint64_t	vm_pindex_t;
// typedef	__vm_size_t	vm_size_t;
// 
// typedef __rman_res_t    rman_res_t;
// 
// #ifdef _KERNEL
// typedef	unsigned int	boolean_t;
// typedef	struct _device	*device_t;
// typedef	__intfptr_t	intfptr_t;
// 
// /*
//  * XXX this is fixed width for historical reasons.  It should have had type
//  * __int_fast32_t.  Fixed-width types should not be used unless binary
//  * compatibility is essential.  Least-width types should be used even less
//  * since they provide smaller benefits.
//  *
//  * XXX should be MD.
//  *
//  * XXX this is bogus in -current, but still used for spl*().
//  */
// typedef	__uint32_t	intrmask_t;	/* Interrupt mask (spl, xxx_imask...) */
// 
// typedef	__uintfptr_t	uintfptr_t;
// typedef	__uint64_t	uoff_t;
// typedef	char		vm_memattr_t;	/* memory attribute codes */
// typedef	struct vm_page	*vm_page_t;
// 
// #define offsetof(type, field) __offsetof(type, field)
// #endif /* _KERNEL */
// 
// #if	defined(_KERNEL) || defined(_STANDALONE)
// #if !defined(__bool_true_false_are_defined) && !defined(__cplusplus)
// #define	__bool_true_false_are_defined	1
// #define	false	0
// #define	true	1
// typedef	_Bool	bool;
// #endif /* !__bool_true_false_are_defined && !__cplusplus */
// #endif /* KERNEL || _STANDALONE */
// 
// /*
//  * The following are all things that really shouldn't exist in this header,
//  * since its purpose is to provide typedefs, not miscellaneous doodads.
//  */
// 
// #ifdef __POPCNT__
// #define	__bitcount64(x)	__builtin_popcountll((__uint64_t)(x))
// #define	__bitcount32(x)	__builtin_popcount((__uint32_t)(x))
// #define	__bitcount16(x)	__builtin_popcount((__uint16_t)(x))
// #define	__bitcountl(x)	__builtin_popcountl((unsigned long)(x))
// #define	__bitcount(x)	__builtin_popcount((unsigned int)(x))
// #else
// /*
//  * Population count algorithm using SWAR approach
//  * - "SIMD Within A Register".
//  */
// static __inline __uint16_t
// __bitcount16(__uint16_t _x)
// {
// 
// 	_x = (_x & 0x5555) + ((_x & 0xaaaa) >> 1);
// 	_x = (_x & 0x3333) + ((_x & 0xcccc) >> 2);
// 	_x = (_x + (_x >> 4)) & 0x0f0f;
// 	_x = (_x + (_x >> 8)) & 0x00ff;
// 	return (_x);
// }
// 
// static __inline __uint32_t
// __bitcount32(__uint32_t _x)
// {
// 
// 	_x = (_x & 0x55555555) + ((_x & 0xaaaaaaaa) >> 1);
// 	_x = (_x & 0x33333333) + ((_x & 0xcccccccc) >> 2);
// 	_x = (_x + (_x >> 4)) & 0x0f0f0f0f;
// 	_x = (_x + (_x >> 8));
// 	_x = (_x + (_x >> 16)) & 0x000000ff;
// 	return (_x);
// }
// 
// #ifdef __LP64__
// static __inline __uint64_t
// __bitcount64(__uint64_t _x)
// {
// 
// 	_x = (_x & 0x5555555555555555) + ((_x & 0xaaaaaaaaaaaaaaaa) >> 1);
// 	_x = (_x & 0x3333333333333333) + ((_x & 0xcccccccccccccccc) >> 2);
// 	_x = (_x + (_x >> 4)) & 0x0f0f0f0f0f0f0f0f;
// 	_x = (_x + (_x >> 8));
// 	_x = (_x + (_x >> 16));
// 	_x = (_x + (_x >> 32)) & 0x000000ff;
// 	return (_x);
// }
// 
// #define	__bitcountl(x)	__bitcount64((unsigned long)(x))
// #else
// static __inline __uint64_t
// __bitcount64(__uint64_t _x)
// {
// 
// 	return (__bitcount32(_x >> 32) + __bitcount32(_x));
// }
// 
// #define	__bitcountl(x)	__bitcount32((unsigned long)(x))
// #endif
// #define	__bitcount(x)	__bitcount32((unsigned int)(x))
// #endif
// 
// #if __BSD_VISIBLE
// 
// #include <sys/select.h>
// 
// /*
//  * The major and minor numbers are encoded in dev_t as MMMmmmMm (where
//  * letters correspond to bytes).  The encoding of the lower 4 bytes is
//  * constrained by compatibility with 16-bit and 32-bit dev_t's.  The
//  * encoding of the upper 4 bytes is the least unnatural one consistent
//  * with this and other constraints.  Also, the decoding of the m bytes by
//  * minor() is unnatural to maximize compatibility subject to not discarding
//  * bits.  The upper m byte is shifted into the position of the lower M byte
//  * instead of shifting 3 upper m bytes to close the gap.  Compatibility for
//  * minor() is achieved iff the upper m byte is 0.
//  */
// #define	major(d)	__major(d)
// static __inline int
// __major(dev_t _d)
// {
// 	return (((_d >> 32) & 0xffffff00) | ((_d >> 8) & 0xff));
// }
// #define	minor(d)	__minor(d)
// static __inline int
// __minor(dev_t _d)
// {
// 	return (((_d >> 24) & 0xff00) | (_d & 0xffff00ff));
// }
// #define	makedev(M, m)	__makedev((M), (m))
// static __inline dev_t
// __makedev(int _Major, int _Minor)
// {
// 	return (((dev_t)(_Major & 0xffffff00) << 32) | ((_Major & 0xff) << 8) |
// 	    ((dev_t)(_Minor & 0xff00) << 24) | (_Minor & 0xffff00ff));
// }
// 
// /*
//  * These declarations belong elsewhere, but are repeated here and in
//  * <stdio.h> to give broken programs a better chance of working with
//  * 64-bit off_t's.
//  */
// #ifndef _KERNEL
// __BEGIN_DECLS
// #ifndef _FTRUNCATE_DECLARED
// #define	_FTRUNCATE_DECLARED
// int	 ftruncate(int, off_t);
// #endif
// #ifndef _LSEEK_DECLARED
// #define	_LSEEK_DECLARED
// off_t	 lseek(int, off_t, int);
// #endif
// #ifndef _MMAP_DECLARED
// #define	_MMAP_DECLARED
// void *	 mmap(void *, size_t, int, int, int, off_t);
// #endif
// #ifndef _TRUNCATE_DECLARED
// #define	_TRUNCATE_DECLARED
// int	 truncate(const char *, off_t);
// #endif
// __END_DECLS
// #endif /* !_KERNEL */
// 
// #endif /* __BSD_VISIBLE */
// 
// #endif /* !_SYS_TYPES_H_ */
// End provenance source
/* Patched for Collective Toolbox (under this file's existing license). */

#pragma once
#include <machine/_limits.h>

typedef __INT64_TYPE__	__int64_t;
typedef __UINT64_TYPE__	__uint64_t;
typedef __INT64_TYPE__	__int_least64_t;
typedef __UINT64_TYPE__	__uint_least64_t;
typedef __INT64_TYPE__	__int_fast64_t;
typedef __UINT64_TYPE__	__uint_fast64_t;
typedef __INT32_TYPE__	__int32_t;
typedef __UINT32_TYPE__	__uint32_t;
typedef __INT32_TYPE__	__int_least32_t;
typedef __UINT32_TYPE__	__uint_least32_t;
typedef __INT32_TYPE__	__int_fast32_t;
typedef __UINT32_TYPE__	__uint_fast32_t;
typedef __INT16_TYPE__	__int16_t;
typedef __UINT16_TYPE__	__uint16_t;
typedef __INT16_TYPE__	__int_least16_t;
typedef __UINT16_TYPE__	__uint_least16_t;
typedef __INT16_TYPE__	__int_fast16_t;
typedef __UINT16_TYPE__	__uint_fast16_t;
typedef __INT8_TYPE__	__int8_t;
typedef __UINT8_TYPE__	__uint8_t;
typedef __INT8_TYPE__	__int_least8_t;
typedef __UINT8_TYPE__	__uint_least8_t;
typedef __INT8_TYPE__	__int_fast8_t;
typedef __UINT8_TYPE__	__uint_fast8_t;
typedef __INTPTR_TYPE__	__intptr_t;
typedef __UINTPTR_TYPE__	__uintptr_t;
typedef __INTMAX_TYPE__	__intmax_t;
typedef __UINTMAX_TYPE__	__uintmax_t;
typedef unsigned long	__clock_t;
typedef __INT64_TYPE__	__critical_t;
typedef double	__double_t;
typedef float	__float_t;
typedef __INTPTR_TYPE__	__intfptr_t;
typedef __UINTPTR_TYPE__	__uintfptr_t;
typedef __PTRDIFF_TYPE__	__ptrdiff_t;
typedef __INTPTR_TYPE__	__register_t;
typedef __INTPTR_TYPE__	__segsz_t;
typedef __SIZE_TYPE__	__size_t;
typedef long	__ssize_t;
typedef long	__time_t;
typedef __UINTPTR_TYPE__	__u_register_t;
typedef __UINTPTR_TYPE__	__vm_offset_t;
typedef __UINT64_TYPE__	__vm_paddr_t;
typedef __UINTPTR_TYPE__	__vm_size_t;
typedef int	___wchar_t;
#define __WCHAR_MIN (-__INT_MAX - 1)
#define __WCHAR_MAX __INT_MAX
typedef __WINT_TYPE__	__wint_t;
typedef __builtin_va_list	__va_list;
typedef __builtin_va_list	__gnuc_va_list;

#ifndef _U_INT_N_T_DEFINED
#define _U_INT_N_T_DEFINED
typedef __UINT8_TYPE__	u_int8_t;
typedef __UINT16_TYPE__	u_int16_t;
typedef __UINT32_TYPE__	u_int32_t;
typedef __UINT64_TYPE__	u_int64_t;
#endif

typedef union {
	char		__mbstate8[128];
	long long	_mbstateL;
} __darwin_mbstate_t;

typedef __INTPTR_TYPE__	__darwin_intptr_t;
typedef __PTRDIFF_TYPE__	__darwin_ptrdiff_t;
typedef __SIZE_TYPE__	__darwin_size_t;
typedef __builtin_va_list	__darwin_va_list;
typedef int	__darwin_wchar_t;
typedef int	__darwin_wint_t;
typedef unsigned long	__darwin_clock_t;
typedef int	__darwin_ct_rune_t;
typedef unsigned int	__darwin_natural_t;
typedef __darwin_wchar_t	__darwin_rune_t;
typedef __uint32_t	__darwin_socklen_t;
typedef long	__darwin_ssize_t;
typedef long	__darwin_time_t;
typedef __int64_t	__darwin_off_t;
typedef __int32_t	__darwin_pid_t;
typedef __uint32_t	__darwin_uid_t;
typedef __uint32_t	__darwin_gid_t;
typedef __uint64_t	__darwin_ino64_t;
typedef __darwin_ino64_t	__darwin_ino_t;
typedef __uint16_t	__darwin_mode_t;
typedef __int32_t	__darwin_dev_t;
typedef __int64_t	__darwin_blkcnt_t;
typedef __int32_t	__darwin_blksize_t;
typedef __int32_t	__darwin_suseconds_t;
typedef __uint32_t	__darwin_useconds_t;
typedef unsigned char	__darwin_uuid_t[16];
typedef char	__darwin_uuid_string_t[37];

/*

From llvm/LICENSE.TXT:

```
==============================================================================
The LLVM Project is under the Apache License v2.0 with LLVM Exceptions:
==============================================================================

                                 Apache License
                           Version 2.0, January 2004
                        http://www.apache.org/licenses/

    TERMS AND CONDITIONS FOR USE, REPRODUCTION, AND DISTRIBUTION

    1. Definitions.

      "License" shall mean the terms and conditions for use, reproduction,
      and distribution as defined by Sections 1 through 9 of this document.

      "Licensor" shall mean the copyright owner or entity authorized by
      the copyright owner that is granting the License.

      "Legal Entity" shall mean the union of the acting entity and all
      other entities that control, are controlled by, or are under common
      control with that entity. For the purposes of this definition,
      "control" means (i) the power, direct or indirect, to cause the
      direction or management of such entity, whether by contract or
      otherwise, or (ii) ownership of fifty percent (50%) or more of the
      outstanding shares, or (iii) beneficial ownership of such entity.

      "You" (or "Your") shall mean an individual or Legal Entity
      exercising permissions granted by this License.

      "Source" form shall mean the preferred form for making modifications,
      including but not limited to software source code, documentation
      source, and configuration files.

      "Object" form shall mean any form resulting from mechanical
      transformation or translation of a Source form, including but
      not limited to compiled object code, generated documentation,
      and conversions to other media types.

      "Work" shall mean the work of authorship, whether in Source or
      Object form, made available under the License, as indicated by a
      copyright notice that is included in or attached to the work
      (an example is provided in the Appendix below).

      "Derivative Works" shall mean any work, whether in Source or Object
      form, that is based on (or derived from) the Work and for which the
      editorial revisions, annotations, elaborations, or other modifications
      represent, as a whole, an original work of authorship. For the purposes
      of this License, Derivative Works shall not include works that remain
      separable from, or merely link (or bind by name) to the interfaces of,
      the Work and Derivative Works thereof.

      "Contribution" shall mean any work of authorship, including
      the original version of the Work and any modifications or additions
      to that Work or Derivative Works thereof, that is intentionally
      submitted to Licensor for inclusion in the Work by the copyright owner
      or by an individual or Legal Entity authorized to submit on behalf of
      the copyright owner. For the purposes of this definition, "submitted"
      means any form of electronic, verbal, or written communication sent
      to the Licensor or its representatives, including but not limited to
      communication on electronic mailing lists, source code control systems,
      and issue tracking systems that are managed by, or on behalf of, the
      Licensor for the purpose of discussing and improving the Work, but
      excluding communication that is conspicuously marked or otherwise
      designated in writing by the copyright owner as "Not a Contribution."

      "Contributor" shall mean Licensor and any individual or Legal Entity
      on behalf of whom a Contribution has been received by Licensor and
      subsequently incorporated within the Work.

    2. Grant of Copyright License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      copyright license to reproduce, prepare Derivative Works of,
      publicly display, publicly perform, sublicense, and distribute the
      Work and such Derivative Works in Source or Object form.

    3. Grant of Patent License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      (except as stated in this section) patent license to make, have made,
      use, offer to sell, sell, import, and otherwise transfer the Work,
      where such license applies only to those patent claims licensable
      by such Contributor that are necessarily infringed by their
      Contribution(s) alone or by combination of their Contribution(s)
      with the Work to which such Contribution(s) was submitted. If You
      institute patent litigation against any entity (including a
      cross-claim or counterclaim in a lawsuit) alleging that the Work
      or a Contribution incorporated within the Work constitutes direct
      or contributory patent infringement, then any patent licenses
      granted to You under this License for that Work shall terminate
      as of the date such litigation is filed.

    4. Redistribution. You may reproduce and distribute copies of the
      Work or Derivative Works thereof in any medium, with or without
      modifications, and in Source or Object form, provided that You
      meet the following conditions:

      (a) You must give any other recipients of the Work or
          Derivative Works a copy of this License; and

      (b) You must cause any modified files to carry prominent notices
          stating that You changed the files; and

      (c) You must retain, in the Source form of any Derivative Works
          that You distribute, all copyright, patent, trademark, and
          attribution notices from the Source form of the Work,
          excluding those notices that do not pertain to any part of
          the Derivative Works; and

      (d) If the Work includes a "NOTICE" text file as part of its
          distribution, then any Derivative Works that You distribute must
          include a readable copy of the attribution notices contained
          within such NOTICE file, excluding those notices that do not
          pertain to any part of the Derivative Works, in at least one
          of the following places: within a NOTICE text file distributed
          as part of the Derivative Works; within the Source form or
          documentation, if provided along with the Derivative Works; or,
          within a display generated by the Derivative Works, if and
          wherever such third-party notices normally appear. The contents
          of the NOTICE file are for informational purposes only and
          do not modify the License. You may add Your own attribution
          notices within Derivative Works that You distribute, alongside
          or as an addendum to the NOTICE text from the Work, provided
          that such additional attribution notices cannot be construed
          as modifying the License.

      You may add Your own copyright statement to Your modifications and
      may provide additional or different license terms and conditions
      for use, reproduction, or distribution of Your modifications, or
      for any such Derivative Works as a whole, provided Your use,
      reproduction, and distribution of the Work otherwise complies with
      the conditions stated in this License.

    5. Submission of Contributions. Unless You explicitly state otherwise,
      any Contribution intentionally submitted for inclusion in the Work
      by You to the Licensor shall be under the terms and conditions of
      this License, without any additional terms or conditions.
      Notwithstanding the above, nothing herein shall supersede or modify
      the terms of any separate license agreement you may have executed
      with Licensor regarding such Contributions.

    6. Trademarks. This License does not grant permission to use the trade
      names, trademarks, service marks, or product names of the Licensor,
      except as required for reasonable and customary use in describing the
      origin of the Work and reproducing the content of the NOTICE file.

    7. Disclaimer of Warranty. Unless required by applicable law or
      agreed to in writing, Licensor provides the Work (and each
      Contributor provides its Contributions) on an "AS IS" BASIS,
      WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or
      implied, including, without limitation, any warranties or conditions
      of TITLE, NON-INFRINGEMENT, MERCHANTABILITY, or FITNESS FOR A
      PARTICULAR PURPOSE. You are solely responsible for determining the
      appropriateness of using or redistributing the Work and assume any
      risks associated with Your exercise of permissions under this License.

    8. Limitation of Liability. In no event and under no legal theory,
      whether in tort (including negligence), contract, or otherwise,
      unless required by applicable law (such as deliberate and grossly
      negligent acts) or agreed to in writing, shall any Contributor be
      liable to You for damages, including any direct, indirect, special,
      incidental, or consequential damages of any character arising as a
      result of this License or out of the use or inability to use the
      Work (including but not limited to damages for loss of goodwill,
      work stoppage, computer failure or malfunction, or any and all
      other commercial damages or losses), even if such Contributor
      has been advised of the possibility of such damages.

    9. Accepting Warranty or Additional Liability. While redistributing
      the Work or Derivative Works thereof, You may choose to offer,
      and charge a fee for, acceptance of support, warranty, indemnity,
      or other liability obligations and/or rights consistent with this
      License. However, in accepting such obligations, You may act only
      on Your own behalf and on Your sole responsibility, not on behalf
      of any other Contributor, and only if You agree to indemnify,
      defend, and hold each Contributor harmless for any liability
      incurred by, or claims asserted against, such Contributor by reason
      of your accepting any such warranty or additional liability.

    END OF TERMS AND CONDITIONS

    APPENDIX: How to apply the Apache License to your work.

      To apply the Apache License to your work, attach the following
      boilerplate notice, with the fields enclosed by brackets "[]"
      replaced with your own identifying information. (Don't include
      the brackets!)  The text should be enclosed in the appropriate
      comment syntax for the file format. We also recommend that a
      file or class name and description of purpose be included on the
      same "printed page" as the copyright notice for easier
      identification within third-party archives.

    Copyright [yyyy] [name of copyright owner]

    Licensed under the Apache License, Version 2.0 (the "License");
    you may not use this file except in compliance with the License.
    You may obtain a copy of the License at

       http://www.apache.org/licenses/LICENSE-2.0

    Unless required by applicable law or agreed to in writing, software
    distributed under the License is distributed on an "AS IS" BASIS,
    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
    See the License for the specific language governing permissions and
    limitations under the License.


---- LLVM Exceptions to the Apache 2.0 License ----

As an exception, if, as a result of your compiling your source code, portions
of this Software are embedded into an Object form of such source code, you
may redistribute such embedded portions in such Object form without complying
with the conditions of Sections 4(a), 4(b) and 4(d) of the License.

In addition, if you combine or link compiled forms of this Software with
software that is licensed under the GPLv2 ("Combined Software") and if a
court of competent jurisdiction determines that the patent provision (Section
3), the indemnity provision (Section 9) or other Section of the License
conflicts with the conditions of the GPLv2, you may retroactively and
prospectively choose to deem waived or otherwise exclude such Section(s) of
the License, but only in their entirety and only with respect to the Combined
Software.

==============================================================================
Software from third parties included in the LLVM Project:
==============================================================================
The LLVM Project contains third party software which is under different license
terms. All such code will be identified clearly using at least one of two
mechanisms:
1) It will be in a separate directory tree with its own `LICENSE.txt` or
   `LICENSE` file at the top containing the specific license and restrictions
   which apply to that software, or
2) It will contain specific license and restriction terms at the top of every
   file.

==============================================================================
Legacy LLVM License (https://llvm.org/docs/DeveloperPolicy.html#legacy):
==============================================================================
University of Illinois/NCSA
Open Source License

Copyright (c) 2003-2019 University of Illinois at Urbana-Champaign.
All rights reserved.

Developed by:

    LLVM Team

    University of Illinois at Urbana-Champaign

    http://llvm.org

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal with
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
of the Software, and to permit persons to whom the Software is furnished to do
so, subject to the following conditions:

    * Redistributions of source code must retain the above copyright notice,
      this list of conditions and the following disclaimers.

    * Redistributions in binary form must reproduce the above copyright notice,
      this list of conditions and the following disclaimers in the
      documentation and/or other materials provided with the distribution.

    * Neither the names of the LLVM Team, University of Illinois at
      Urbana-Champaign, nor the names of its contributors may be used to
      endorse or promote products derived from this Software without specific
      prior written permission.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL THE
CONTRIBUTORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS WITH THE
SOFTWARE.

```

From llvm/libc/LICENSE.TXT:

```
==============================================================================
The LLVM Project is under the Apache License v2.0 with LLVM Exceptions:
==============================================================================

                                 Apache License
                           Version 2.0, January 2004
                        http://www.apache.org/licenses/

    TERMS AND CONDITIONS FOR USE, REPRODUCTION, AND DISTRIBUTION

    1. Definitions.

      "License" shall mean the terms and conditions for use, reproduction,
      and distribution as defined by Sections 1 through 9 of this document.

      "Licensor" shall mean the copyright owner or entity authorized by
      the copyright owner that is granting the License.

      "Legal Entity" shall mean the union of the acting entity and all
      other entities that control, are controlled by, or are under common
      control with that entity. For the purposes of this definition,
      "control" means (i) the power, direct or indirect, to cause the
      direction or management of such entity, whether by contract or
      otherwise, or (ii) ownership of fifty percent (50%) or more of the
      outstanding shares, or (iii) beneficial ownership of such entity.

      "You" (or "Your") shall mean an individual or Legal Entity
      exercising permissions granted by this License.

      "Source" form shall mean the preferred form for making modifications,
      including but not limited to software source code, documentation
      source, and configuration files.

      "Object" form shall mean any form resulting from mechanical
      transformation or translation of a Source form, including but
      not limited to compiled object code, generated documentation,
      and conversions to other media types.

      "Work" shall mean the work of authorship, whether in Source or
      Object form, made available under the License, as indicated by a
      copyright notice that is included in or attached to the work
      (an example is provided in the Appendix below).

      "Derivative Works" shall mean any work, whether in Source or Object
      form, that is based on (or derived from) the Work and for which the
      editorial revisions, annotations, elaborations, or other modifications
      represent, as a whole, an original work of authorship. For the purposes
      of this License, Derivative Works shall not include works that remain
      separable from, or merely link (or bind by name) to the interfaces of,
      the Work and Derivative Works thereof.

      "Contribution" shall mean any work of authorship, including
      the original version of the Work and any modifications or additions
      to that Work or Derivative Works thereof, that is intentionally
      submitted to Licensor for inclusion in the Work by the copyright owner
      or by an individual or Legal Entity authorized to submit on behalf of
      the copyright owner. For the purposes of this definition, "submitted"
      means any form of electronic, verbal, or written communication sent
      to the Licensor or its representatives, including but not limited to
      communication on electronic mailing lists, source code control systems,
      and issue tracking systems that are managed by, or on behalf of, the
      Licensor for the purpose of discussing and improving the Work, but
      excluding communication that is conspicuously marked or otherwise
      designated in writing by the copyright owner as "Not a Contribution."

      "Contributor" shall mean Licensor and any individual or Legal Entity
      on behalf of whom a Contribution has been received by Licensor and
      subsequently incorporated within the Work.

    2. Grant of Copyright License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      copyright license to reproduce, prepare Derivative Works of,
      publicly display, publicly perform, sublicense, and distribute the
      Work and such Derivative Works in Source or Object form.

    3. Grant of Patent License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      (except as stated in this section) patent license to make, have made,
      use, offer to sell, sell, import, and otherwise transfer the Work,
      where such license applies only to those patent claims licensable
      by such Contributor that are necessarily infringed by their
      Contribution(s) alone or by combination of their Contribution(s)
      with the Work to which such Contribution(s) was submitted. If You
      institute patent litigation against any entity (including a
      cross-claim or counterclaim in a lawsuit) alleging that the Work
      or a Contribution incorporated within the Work constitutes direct
      or contributory patent infringement, then any patent licenses
      granted to You under this License for that Work shall terminate
      as of the date such litigation is filed.

    4. Redistribution. You may reproduce and distribute copies of the
      Work or Derivative Works thereof in any medium, with or without
      modifications, and in Source or Object form, provided that You
      meet the following conditions:

      (a) You must give any other recipients of the Work or
          Derivative Works a copy of this License; and

      (b) You must cause any modified files to carry prominent notices
          stating that You changed the files; and

      (c) You must retain, in the Source form of any Derivative Works
          that You distribute, all copyright, patent, trademark, and
          attribution notices from the Source form of the Work,
          excluding those notices that do not pertain to any part of
          the Derivative Works; and

      (d) If the Work includes a "NOTICE" text file as part of its
          distribution, then any Derivative Works that You distribute must
          include a readable copy of the attribution notices contained
          within such NOTICE file, excluding those notices that do not
          pertain to any part of the Derivative Works, in at least one
          of the following places: within a NOTICE text file distributed
          as part of the Derivative Works; within the Source form or
          documentation, if provided along with the Derivative Works; or,
          within a display generated by the Derivative Works, if and
          wherever such third-party notices normally appear. The contents
          of the NOTICE file are for informational purposes only and
          do not modify the License. You may add Your own attribution
          notices within Derivative Works that You distribute, alongside
          or as an addendum to the NOTICE text from the Work, provided
          that such additional attribution notices cannot be construed
          as modifying the License.

      You may add Your own copyright statement to Your modifications and
      may provide additional or different license terms and conditions
      for use, reproduction, or distribution of Your modifications, or
      for any such Derivative Works as a whole, provided Your use,
      reproduction, and distribution of the Work otherwise complies with
      the conditions stated in this License.

    5. Submission of Contributions. Unless You explicitly state otherwise,
      any Contribution intentionally submitted for inclusion in the Work
      by You to the Licensor shall be under the terms and conditions of
      this License, without any additional terms or conditions.
      Notwithstanding the above, nothing herein shall supersede or modify
      the terms of any separate license agreement you may have executed
      with Licensor regarding such Contributions.

    6. Trademarks. This License does not grant permission to use the trade
      names, trademarks, service marks, or product names of the Licensor,
      except as required for reasonable and customary use in describing the
      origin of the Work and reproducing the content of the NOTICE file.

    7. Disclaimer of Warranty. Unless required by applicable law or
      agreed to in writing, Licensor provides the Work (and each
      Contributor provides its Contributions) on an "AS IS" BASIS,
      WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or
      implied, including, without limitation, any warranties or conditions
      of TITLE, NON-INFRINGEMENT, MERCHANTABILITY, or FITNESS FOR A
      PARTICULAR PURPOSE. You are solely responsible for determining the
      appropriateness of using or redistributing the Work and assume any
      risks associated with Your exercise of permissions under this License.

    8. Limitation of Liability. In no event and under no legal theory,
      whether in tort (including negligence), contract, or otherwise,
      unless required by applicable law (such as deliberate and grossly
      negligent acts) or agreed to in writing, shall any Contributor be
      liable to You for damages, including any direct, indirect, special,
      incidental, or consequential damages of any character arising as a
      result of this License or out of the use or inability to use the
      Work (including but not limited to damages for loss of goodwill,
      work stoppage, computer failure or malfunction, or any and all
      other commercial damages or losses), even if such Contributor
      has been advised of the possibility of such damages.

    9. Accepting Warranty or Additional Liability. While redistributing
      the Work or Derivative Works thereof, You may choose to offer,
      and charge a fee for, acceptance of support, warranty, indemnity,
      or other liability obligations and/or rights consistent with this
      License. However, in accepting such obligations, You may act only
      on Your own behalf and on Your sole responsibility, not on behalf
      of any other Contributor, and only if You agree to indemnify,
      defend, and hold each Contributor harmless for any liability
      incurred by, or claims asserted against, such Contributor by reason
      of your accepting any such warranty or additional liability.

    END OF TERMS AND CONDITIONS

    APPENDIX: How to apply the Apache License to your work.

      To apply the Apache License to your work, attach the following
      boilerplate notice, with the fields enclosed by brackets "[]"
      replaced with your own identifying information. (Don't include
      the brackets!)  The text should be enclosed in the appropriate
      comment syntax for the file format. We also recommend that a
      file or class name and description of purpose be included on the
      same "printed page" as the copyright notice for easier
      identification within third-party archives.

    Copyright [yyyy] [name of copyright owner]

    Licensed under the Apache License, Version 2.0 (the "License");
    you may not use this file except in compliance with the License.
    You may obtain a copy of the License at

       http://www.apache.org/licenses/LICENSE-2.0

    Unless required by applicable law or agreed to in writing, software
    distributed under the License is distributed on an "AS IS" BASIS,
    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
    See the License for the specific language governing permissions and
    limitations under the License.


---- LLVM Exceptions to the Apache 2.0 License ----

As an exception, if, as a result of your compiling your source code, portions
of this Software are embedded into an Object form of such source code, you
may redistribute such embedded portions in such Object form without complying
with the conditions of Sections 4(a), 4(b) and 4(d) of the License.

In addition, if you combine or link compiled forms of this Software with
software that is licensed under the GPLv2 ("Combined Software") and if a
court of competent jurisdiction determines that the patent provision (Section
3), the indemnity provision (Section 9) or other Section of the License
conflicts with the conditions of the GPLv2, you may retroactively and
prospectively choose to deem waived or otherwise exclude such Section(s) of
the License, but only in their entirety and only with respect to the Combined
Software.

==============================================================================
Software from third parties included in the LLVM Project:
==============================================================================
The LLVM Project contains third party software which is under different license
terms. All such code will be identified clearly using at least one of two
mechanisms:
1) It will be in a separate directory tree with its own `LICENSE.txt` or
   `LICENSE` file at the top containing the specific license and restrictions
   which apply to that software, or
2) It will contain specific license and restriction terms at the top of every
   file.

==============================================================================
Legacy LLVM License (https://llvm.org/docs/DeveloperPolicy.html#legacy):
==============================================================================
University of Illinois/NCSA
Open Source License

Copyright (c) 2007-2019 University of Illinois at Urbana-Champaign.
All rights reserved.

Developed by:

    LLVM Team

    University of Illinois at Urbana-Champaign

    http://llvm.org

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal with
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
of the Software, and to permit persons to whom the Software is furnished to do
so, subject to the following conditions:

    * Redistributions of source code must retain the above copyright notice,
      this list of conditions and the following disclaimers.

    * Redistributions in binary form must reproduce the above copyright notice,
      this list of conditions and the following disclaimers in the
      documentation and/or other materials provided with the distribution.

    * Neither the names of the LLVM Team, University of Illinois at
      Urbana-Champaign, nor the names of its contributors may be used to
      endorse or promote products derived from this Software without specific
      prior written permission.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL THE
CONTRIBUTORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS WITH THE
SOFTWARE.
```

From llvm/clang/LICENSE.TXT:

```
==============================================================================
The LLVM Project is under the Apache License v2.0 with LLVM Exceptions:
==============================================================================

                                 Apache License
                           Version 2.0, January 2004
                        http://www.apache.org/licenses/

    TERMS AND CONDITIONS FOR USE, REPRODUCTION, AND DISTRIBUTION

    1. Definitions.

      "License" shall mean the terms and conditions for use, reproduction,
      and distribution as defined by Sections 1 through 9 of this document.

      "Licensor" shall mean the copyright owner or entity authorized by
      the copyright owner that is granting the License.

      "Legal Entity" shall mean the union of the acting entity and all
      other entities that control, are controlled by, or are under common
      control with that entity. For the purposes of this definition,
      "control" means (i) the power, direct or indirect, to cause the
      direction or management of such entity, whether by contract or
      otherwise, or (ii) ownership of fifty percent (50%) or more of the
      outstanding shares, or (iii) beneficial ownership of such entity.

      "You" (or "Your") shall mean an individual or Legal Entity
      exercising permissions granted by this License.

      "Source" form shall mean the preferred form for making modifications,
      including but not limited to software source code, documentation
      source, and configuration files.

      "Object" form shall mean any form resulting from mechanical
      transformation or translation of a Source form, including but
      not limited to compiled object code, generated documentation,
      and conversions to other media types.

      "Work" shall mean the work of authorship, whether in Source or
      Object form, made available under the License, as indicated by a
      copyright notice that is included in or attached to the work
      (an example is provided in the Appendix below).

      "Derivative Works" shall mean any work, whether in Source or Object
      form, that is based on (or derived from) the Work and for which the
      editorial revisions, annotations, elaborations, or other modifications
      represent, as a whole, an original work of authorship. For the purposes
      of this License, Derivative Works shall not include works that remain
      separable from, or merely link (or bind by name) to the interfaces of,
      the Work and Derivative Works thereof.

      "Contribution" shall mean any work of authorship, including
      the original version of the Work and any modifications or additions
      to that Work or Derivative Works thereof, that is intentionally
      submitted to Licensor for inclusion in the Work by the copyright owner
      or by an individual or Legal Entity authorized to submit on behalf of
      the copyright owner. For the purposes of this definition, "submitted"
      means any form of electronic, verbal, or written communication sent
      to the Licensor or its representatives, including but not limited to
      communication on electronic mailing lists, source code control systems,
      and issue tracking systems that are managed by, or on behalf of, the
      Licensor for the purpose of discussing and improving the Work, but
      excluding communication that is conspicuously marked or otherwise
      designated in writing by the copyright owner as "Not a Contribution."

      "Contributor" shall mean Licensor and any individual or Legal Entity
      on behalf of whom a Contribution has been received by Licensor and
      subsequently incorporated within the Work.

    2. Grant of Copyright License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      copyright license to reproduce, prepare Derivative Works of,
      publicly display, publicly perform, sublicense, and distribute the
      Work and such Derivative Works in Source or Object form.

    3. Grant of Patent License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      (except as stated in this section) patent license to make, have made,
      use, offer to sell, sell, import, and otherwise transfer the Work,
      where such license applies only to those patent claims licensable
      by such Contributor that are necessarily infringed by their
      Contribution(s) alone or by combination of their Contribution(s)
      with the Work to which such Contribution(s) was submitted. If You
      institute patent litigation against any entity (including a
      cross-claim or counterclaim in a lawsuit) alleging that the Work
      or a Contribution incorporated within the Work constitutes direct
      or contributory patent infringement, then any patent licenses
      granted to You under this License for that Work shall terminate
      as of the date such litigation is filed.

    4. Redistribution. You may reproduce and distribute copies of the
      Work or Derivative Works thereof in any medium, with or without
      modifications, and in Source or Object form, provided that You
      meet the following conditions:

      (a) You must give any other recipients of the Work or
          Derivative Works a copy of this License; and

      (b) You must cause any modified files to carry prominent notices
          stating that You changed the files; and

      (c) You must retain, in the Source form of any Derivative Works
          that You distribute, all copyright, patent, trademark, and
          attribution notices from the Source form of the Work,
          excluding those notices that do not pertain to any part of
          the Derivative Works; and

      (d) If the Work includes a "NOTICE" text file as part of its
          distribution, then any Derivative Works that You distribute must
          include a readable copy of the attribution notices contained
          within such NOTICE file, excluding those notices that do not
          pertain to any part of the Derivative Works, in at least one
          of the following places: within a NOTICE text file distributed
          as part of the Derivative Works; within the Source form or
          documentation, if provided along with the Derivative Works; or,
          within a display generated by the Derivative Works, if and
          wherever such third-party notices normally appear. The contents
          of the NOTICE file are for informational purposes only and
          do not modify the License. You may add Your own attribution
          notices within Derivative Works that You distribute, alongside
          or as an addendum to the NOTICE text from the Work, provided
          that such additional attribution notices cannot be construed
          as modifying the License.

      You may add Your own copyright statement to Your modifications and
      may provide additional or different license terms and conditions
      for use, reproduction, or distribution of Your modifications, or
      for any such Derivative Works as a whole, provided Your use,
      reproduction, and distribution of the Work otherwise complies with
      the conditions stated in this License.

    5. Submission of Contributions. Unless You explicitly state otherwise,
      any Contribution intentionally submitted for inclusion in the Work
      by You to the Licensor shall be under the terms and conditions of
      this License, without any additional terms or conditions.
      Notwithstanding the above, nothing herein shall supersede or modify
      the terms of any separate license agreement you may have executed
      with Licensor regarding such Contributions.

    6. Trademarks. This License does not grant permission to use the trade
      names, trademarks, service marks, or product names of the Licensor,
      except as required for reasonable and customary use in describing the
      origin of the Work and reproducing the content of the NOTICE file.

    7. Disclaimer of Warranty. Unless required by applicable law or
      agreed to in writing, Licensor provides the Work (and each
      Contributor provides its Contributions) on an "AS IS" BASIS,
      WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or
      implied, including, without limitation, any warranties or conditions
      of TITLE, NON-INFRINGEMENT, MERCHANTABILITY, or FITNESS FOR A
      PARTICULAR PURPOSE. You are solely responsible for determining the
      appropriateness of using or redistributing the Work and assume any
      risks associated with Your exercise of permissions under this License.

    8. Limitation of Liability. In no event and under no legal theory,
      whether in tort (including negligence), contract, or otherwise,
      unless required by applicable law (such as deliberate and grossly
      negligent acts) or agreed to in writing, shall any Contributor be
      liable to You for damages, including any direct, indirect, special,
      incidental, or consequential damages of any character arising as a
      result of this License or out of the use or inability to use the
      Work (including but not limited to damages for loss of goodwill,
      work stoppage, computer failure or malfunction, or any and all
      other commercial damages or losses), even if such Contributor
      has been advised of the possibility of such damages.

    9. Accepting Warranty or Additional Liability. While redistributing
      the Work or Derivative Works thereof, You may choose to offer,
      and charge a fee for, acceptance of support, warranty, indemnity,
      or other liability obligations and/or rights consistent with this
      License. However, in accepting such obligations, You may act only
      on Your own behalf and on Your sole responsibility, not on behalf
      of any other Contributor, and only if You agree to indemnify,
      defend, and hold each Contributor harmless for any liability
      incurred by, or claims asserted against, such Contributor by reason
      of your accepting any such warranty or additional liability.

    END OF TERMS AND CONDITIONS

    APPENDIX: How to apply the Apache License to your work.

      To apply the Apache License to your work, attach the following
      boilerplate notice, with the fields enclosed by brackets "[]"
      replaced with your own identifying information. (Don't include
      the brackets!)  The text should be enclosed in the appropriate
      comment syntax for the file format. We also recommend that a
      file or class name and description of purpose be included on the
      same "printed page" as the copyright notice for easier
      identification within third-party archives.

    Copyright [yyyy] [name of copyright owner]

    Licensed under the Apache License, Version 2.0 (the "License");
    you may not use this file except in compliance with the License.
    You may obtain a copy of the License at

       http://www.apache.org/licenses/LICENSE-2.0

    Unless required by applicable law or agreed to in writing, software
    distributed under the License is distributed on an "AS IS" BASIS,
    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
    See the License for the specific language governing permissions and
    limitations under the License.


---- LLVM Exceptions to the Apache 2.0 License ----

As an exception, if, as a result of your compiling your source code, portions
of this Software are embedded into an Object form of such source code, you
may redistribute such embedded portions in such Object form without complying
with the conditions of Sections 4(a), 4(b) and 4(d) of the License.

In addition, if you combine or link compiled forms of this Software with
software that is licensed under the GPLv2 ("Combined Software") and if a
court of competent jurisdiction determines that the patent provision (Section
3), the indemnity provision (Section 9) or other Section of the License
conflicts with the conditions of the GPLv2, you may retroactively and
prospectively choose to deem waived or otherwise exclude such Section(s) of
the License, but only in their entirety and only with respect to the Combined
Software.

==============================================================================
Software from third parties included in the LLVM Project:
==============================================================================
The LLVM Project contains third party software which is under different license
terms. All such code will be identified clearly using at least one of two
mechanisms:
1) It will be in a separate directory tree with its own `LICENSE.txt` or
   `LICENSE` file at the top containing the specific license and restrictions
   which apply to that software, or
2) It will contain specific license and restriction terms at the top of every
   file.

==============================================================================
Legacy LLVM License (https://llvm.org/docs/DeveloperPolicy.html#legacy):
==============================================================================
University of Illinois/NCSA
Open Source License

Copyright (c) 2007-2019 University of Illinois at Urbana-Champaign.
All rights reserved.

Developed by:

    LLVM Team

    University of Illinois at Urbana-Champaign

    http://llvm.org

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal with
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
of the Software, and to permit persons to whom the Software is furnished to do
so, subject to the following conditions:

    * Redistributions of source code must retain the above copyright notice,
      this list of conditions and the following disclaimers.

    * Redistributions in binary form must reproduce the above copyright notice,
      this list of conditions and the following disclaimers in the
      documentation and/or other materials provided with the distribution.

    * Neither the names of the LLVM Team, University of Illinois at
      Urbana-Champaign, nor the names of its contributors may be used to
      endorse or promote products derived from this Software without specific
      prior written permission.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL THE
CONTRIBUTORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS WITH THE
SOFTWARE.
```

From freebsd/COPYRIGHT:

```
#	@(#)COPYRIGHT	8.2 (Berkeley) 3/21/94

The compilation of software known as FreeBSD is distributed under the
following terms:

Copyright (c) 1992-2021 The FreeBSD Project.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions
are met:
1. Redistributions of source code must retain the above copyright
   notice, this list of conditions and the following disclaimer.
2. Redistributions in binary form must reproduce the above copyright
   notice, this list of conditions and the following disclaimer in the
   documentation and/or other materials provided with the distribution.

THIS SOFTWARE IS PROVIDED BY THE AUTHOR AND CONTRIBUTORS ``AS IS'' AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
SUCH DAMAGE.

The 4.4BSD and 4.4BSD-Lite software is distributed under the following
terms:

All of the documentation and software included in the 4.4BSD and 4.4BSD-Lite
Releases is copyrighted by The Regents of the University of California.

Copyright 1979, 1980, 1983, 1986, 1988, 1989, 1991, 1992, 1993, 1994
	The Regents of the University of California.  All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions
are met:
1. Redistributions of source code must retain the above copyright
   notice, this list of conditions and the following disclaimer.
2. Redistributions in binary form must reproduce the above copyright
   notice, this list of conditions and the following disclaimer in the
   documentation and/or other materials provided with the distribution.
3. All advertising materials mentioning features or use of this software
   must display the following acknowledgement:
This product includes software developed by the University of
California, Berkeley and its contributors.
4. Neither the name of the University nor the names of its contributors
   may be used to endorse or promote products derived from this software
   without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
SUCH DAMAGE.

The Institute of Electrical and Electronics Engineers and the American
National Standards Committee X3, on Information Processing Systems have
given us permission to reprint portions of their documentation.

In the following statement, the phrase ``this text'' refers to portions
of the system documentation.

Portions of this text are reprinted and reproduced in electronic form in
the second BSD Networking Software Release, from IEEE Std 1003.1-1988, IEEE
Standard Portable Operating System Interface for Computer Environments
(POSIX), copyright C 1988 by the Institute of Electrical and Electronics
Engineers, Inc.  In the event of any discrepancy between these versions
and the original IEEE Standard, the original IEEE Standard is the referee
document.

In the following statement, the phrase ``This material'' refers to portions
of the system documentation.

This material is reproduced with permission from American National
Standards Committee X3, on Information Processing Systems.  Computer and
Business Equipment Manufacturers Association (CBEMA), 311 First St., NW,
Suite 500, Washington, DC 20001-2178.  The developmental work of
Programming Language C was completed by the X3J11 Technical Committee.

The views and conclusions contained in the software and documentation are
those of the authors and should not be interpreted as representing official
policies, either expressed or implied, of the Regents of the University
of California.


NOTE: The copyright of UC Berkeley's Berkeley Software Distribution ("BSD")
source has been updated.  The copyright addendum may be found at
ftp://ftp.cs.berkeley.edu/pub/4bsd/README.Impt.License.Change and is
included below.

July 22, 1999

To All Licensees, Distributors of Any Version of BSD:

As you know, certain of the Berkeley Software Distribution ("BSD") source
code files require that further distributions of products containing all or
portions of the software, acknowledge within their advertising materials
that such products contain software developed by UC Berkeley and its
contributors.

Specifically, the provision reads:

"     * 3. All advertising materials mentioning features or use of this software
      *    must display the following acknowledgement:
      *    This product includes software developed by the University of
      *    California, Berkeley and its contributors."

Effective immediately, licensees and distributors are no longer required to
include the acknowledgement within advertising materials.  Accordingly, the
foregoing paragraph of those BSD Unix files containing it is hereby deleted
in its entirety.

William Hoskins
Director, Office of Technology Licensing
University of California, Berkeley
```

From libc 0.2.186 libc/LICENSE-MIT:

```
Copyright (c) The Rust Project Developers

Permission is hereby granted, free of charge, to any
person obtaining a copy of this software and associated
documentation files (the "Software"), to deal in the
Software without restriction, including without
limitation the rights to use, copy, modify, merge,
publish, distribute, sublicense, and/or sell copies of
the Software, and to permit persons to whom the Software
is furnished to do so, subject to the following
conditions:

The above copyright notice and this permission notice
shall be included in all copies or substantial portions
of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF
ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A
PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT
SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION
OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR
IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
DEALINGS IN THE SOFTWARE.
```


From libc 0.2.186 libc/LICENSE-APACHE:

```
                              Apache License
                        Version 2.0, January 2004
                     http://www.apache.org/licenses/

TERMS AND CONDITIONS FOR USE, REPRODUCTION, AND DISTRIBUTION

1. Definitions.

   "License" shall mean the terms and conditions for use, reproduction,
   and distribution as defined by Sections 1 through 9 of this document.

   "Licensor" shall mean the copyright owner or entity authorized by
   the copyright owner that is granting the License.

   "Legal Entity" shall mean the union of the acting entity and all
   other entities that control, are controlled by, or are under common
   control with that entity. For the purposes of this definition,
   "control" means (i) the power, direct or indirect, to cause the
   direction or management of such entity, whether by contract or
   otherwise, or (ii) ownership of fifty percent (50%) or more of the
   outstanding shares, or (iii) beneficial ownership of such entity.

   "You" (or "Your") shall mean an individual or Legal Entity
   exercising permissions granted by this License.

   "Source" form shall mean the preferred form for making modifications,
   including but not limited to software source code, documentation
   source, and configuration files.

   "Object" form shall mean any form resulting from mechanical
   transformation or translation of a Source form, including but
   not limited to compiled object code, generated documentation,
   and conversions to other media types.

   "Work" shall mean the work of authorship, whether in Source or
   Object form, made available under the License, as indicated by a
   copyright notice that is included in or attached to the work
   (an example is provided in the Appendix below).

   "Derivative Works" shall mean any work, whether in Source or Object
   form, that is based on (or derived from) the Work and for which the
   editorial revisions, annotations, elaborations, or other modifications
   represent, as a whole, an original work of authorship. For the purposes
   of this License, Derivative Works shall not include works that remain
   separable from, or merely link (or bind by name) to the interfaces of,
   the Work and Derivative Works thereof.

   "Contribution" shall mean any work of authorship, including
   the original version of the Work and any modifications or additions
   to that Work or Derivative Works thereof, that is intentionally
   submitted to Licensor for inclusion in the Work by the copyright owner
   or by an individual or Legal Entity authorized to submit on behalf of
   the copyright owner. For the purposes of this definition, "submitted"
   means any form of electronic, verbal, or written communication sent
   to the Licensor or its representatives, including but not limited to
   communication on electronic mailing lists, source code control systems,
   and issue tracking systems that are managed by, or on behalf of, the
   Licensor for the purpose of discussing and improving the Work, but
   excluding communication that is conspicuously marked or otherwise
   designated in writing by the copyright owner as "Not a Contribution."

   "Contributor" shall mean Licensor and any individual or Legal Entity
   on behalf of whom a Contribution has been received by Licensor and
   subsequently incorporated within the Work.

2. Grant of Copyright License. Subject to the terms and conditions of
   this License, each Contributor hereby grants to You a perpetual,
   worldwide, non-exclusive, no-charge, royalty-free, irrevocable
   copyright license to reproduce, prepare Derivative Works of,
   publicly display, publicly perform, sublicense, and distribute the
   Work and such Derivative Works in Source or Object form.

3. Grant of Patent License. Subject to the terms and conditions of
   this License, each Contributor hereby grants to You a perpetual,
   worldwide, non-exclusive, no-charge, royalty-free, irrevocable
   (except as stated in this section) patent license to make, have made,
   use, offer to sell, sell, import, and otherwise transfer the Work,
   where such license applies only to those patent claims licensable
   by such Contributor that are necessarily infringed by their
   Contribution(s) alone or by combination of their Contribution(s)
   with the Work to which such Contribution(s) was submitted. If You
   institute patent litigation against any entity (including a
   cross-claim or counterclaim in a lawsuit) alleging that the Work
   or a Contribution incorporated within the Work constitutes direct
   or contributory patent infringement, then any patent licenses
   granted to You under this License for that Work shall terminate
   as of the date such litigation is filed.

4. Redistribution. You may reproduce and distribute copies of the
   Work or Derivative Works thereof in any medium, with or without
   modifications, and in Source or Object form, provided that You
   meet the following conditions:

   (a) You must give any other recipients of the Work or
       Derivative Works a copy of this License; and

   (b) You must cause any modified files to carry prominent notices
       stating that You changed the files; and

   (c) You must retain, in the Source form of any Derivative Works
       that You distribute, all copyright, patent, trademark, and
       attribution notices from the Source form of the Work,
       excluding those notices that do not pertain to any part of
       the Derivative Works; and

   (d) If the Work includes a "NOTICE" text file as part of its
       distribution, then any Derivative Works that You distribute must
       include a readable copy of the attribution notices contained
       within such NOTICE file, excluding those notices that do not
       pertain to any part of the Derivative Works, in at least one
       of the following places: within a NOTICE text file distributed
       as part of the Derivative Works; within the Source form or
       documentation, if provided along with the Derivative Works; or,
       within a display generated by the Derivative Works, if and
       wherever such third-party notices normally appear. The contents
       of the NOTICE file are for informational purposes only and
       do not modify the License. You may add Your own attribution
       notices within Derivative Works that You distribute, alongside
       or as an addendum to the NOTICE text from the Work, provided
       that such additional attribution notices cannot be construed
       as modifying the License.

   You may add Your own copyright statement to Your modifications and
   may provide additional or different license terms and conditions
   for use, reproduction, or distribution of Your modifications, or
   for any such Derivative Works as a whole, provided Your use,
   reproduction, and distribution of the Work otherwise complies with
   the conditions stated in this License.

5. Submission of Contributions. Unless You explicitly state otherwise,
   any Contribution intentionally submitted for inclusion in the Work
   by You to the Licensor shall be under the terms and conditions of
   this License, without any additional terms or conditions.
   Notwithstanding the above, nothing herein shall supersede or modify
   the terms of any separate license agreement you may have executed
   with Licensor regarding such Contributions.

6. Trademarks. This License does not grant permission to use the trade
   names, trademarks, service marks, or product names of the Licensor,
   except as required for reasonable and customary use in describing the
   origin of the Work and reproducing the content of the NOTICE file.

7. Disclaimer of Warranty. Unless required by applicable law or
   agreed to in writing, Licensor provides the Work (and each
   Contributor provides its Contributions) on an "AS IS" BASIS,
   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or
   implied, including, without limitation, any warranties or conditions
   of TITLE, NON-INFRINGEMENT, MERCHANTABILITY, or FITNESS FOR A
   PARTICULAR PURPOSE. You are solely responsible for determining the
   appropriateness of using or redistributing the Work and assume any
   risks associated with Your exercise of permissions under this License.

8. Limitation of Liability. In no event and under no legal theory,
   whether in tort (including negligence), contract, or otherwise,
   unless required by applicable law (such as deliberate and grossly
   negligent acts) or agreed to in writing, shall any Contributor be
   liable to You for damages, including any direct, indirect, special,
   incidental, or consequential damages of any character arising as a
   result of this License or out of the use or inability to use the
   Work (including but not limited to damages for loss of goodwill,
   work stoppage, computer failure or malfunction, or any and all
   other commercial damages or losses), even if such Contributor
   has been advised of the possibility of such damages.

9. Accepting Warranty or Additional Liability. While redistributing
   the Work or Derivative Works thereof, You may choose to offer,
   and charge a fee for, acceptance of support, warranty, indemnity,
   or other liability obligations and/or rights consistent with this
   License. However, in accepting such obligations, You may act only
   on Your own behalf and on Your sole responsibility, not on behalf
   of any other Contributor, and only if You agree to indemnify,
   defend, and hold each Contributor harmless for any liability
   incurred by, or claims asserted against, such Contributor by reason
   of your accepting any such warranty or additional liability.

END OF TERMS AND CONDITIONS
```

*/
