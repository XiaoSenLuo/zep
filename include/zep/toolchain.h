/*
 * Copyright (c) 2010-2014, Wind River Systems, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/**
 * @file
 * @brief Macros to abstract toolchain specific capabilities
 *
 * Minimal compiler abstraction for the zep tool library. Only GCC-compatible
 * toolchains are supported (gcc / clang, e.g. arm-none-eabi-gcc for Cortex-M).
 */

#ifndef ZEP_INCLUDE_TOOLCHAIN_H_
#define ZEP_INCLUDE_TOOLCHAIN_H_

#if !defined(__GNUC__) && !defined(__clang__)
#error "zep requires a GCC-compatible toolchain (gcc or clang)"
#endif

/* Static configuration defaults for the ported subsystems. */
#include <zep/zep_config.h>

/* Zephyr syscall/export machinery is not available without the OS. */
#define __syscall
#define EXPORT_SYMBOL(x)
#define ALIAS_OF(x)

/**
 * @def HAS_BUILTIN(x)
 * @brief Check if the compiler supports the built-in function \a x.
 */
#ifdef __has_builtin
#define HAS_BUILTIN(x) __has_builtin(x)
#else
#define HAS_BUILTIN(x) 0
#endif

#define Z_STRINGIFY(x) #x
#define STRINGIFY(s) Z_STRINGIFY(s)

#define _DO_CONCAT(x, y) x ## y
#define _CONCAT(x, y) _DO_CONCAT(x, y)

/* Iterable-section placement (upstream gcc.h / common.h: section names
 * start with a leading dot, matching the SORT_BY_NAME(._<sec>.static.*)
 * patterns in the generated linker fragments). */
#define ___in_section(a, b, c) \
	__attribute__((section("." STRINGIFY(a) "." STRINGIFY(b) "." STRINGIFY(c))))
#define __in_section(a, b, c) ___in_section(a, b, c)
#define ___in_section_unique(a, b) \
	__attribute__((section("." STRINGIFY(a) "." STRINGIFY(b))))
#define __in_section_unique(seg) ___in_section_unique(seg, __COUNTER__)
#define __in_section_unique_named(seg, name) ___in_section_unique(seg, name)
#define Z_DECL_ALIGN(type) __aligned(__alignof(type)) type

#define Z_IS_POW2(n) (((n) & ((n) - 1)) == 0)

/* Power of two ceiling for some nonzero value (upstream gcc.h). */
#define Z_POW2_CEIL(x) \
	((x) <= 2UL ? (x) : (1UL << (8 * sizeof(long) - __builtin_clzl((x) - 1))))

#define compiler_barrier() do { \
	__asm__ __volatile__ ("" ::: "memory"); \
} while (false)

#ifndef __noasan
#define __noasan
#endif

/* Warning control macros (no-ops on GCC). */
#define TOOLCHAIN_WARNING_USED_BUT_MARKED_UNUSED
#define TOOLCHAIN_DISABLE_CLANG_WARNING(warning)
#define TOOLCHAIN_ENABLE_CLANG_WARNING(warning)

#ifndef CONFIG_CBPRINTF_PACKAGE_LOG_LEVEL
#define CONFIG_CBPRINTF_PACKAGE_LOG_LEVEL 3
#endif

/**
 * @def BUILD_ASSERT(EXPR, ...)
 * @brief Compile-time assertion.
 */
#if defined(__cplusplus)
#define BUILD_ASSERT(EXPR, MSG...) static_assert(EXPR, "" MSG)
#elif (__STDC_VERSION__ >= 201112L) || defined(__clang__)
#define BUILD_ASSERT(EXPR, MSG...) _Static_assert((EXPR), "" MSG)
#else
#define BUILD_ASSERT(EXPR, MSG...)                                              \
	typedef char __build_assert_fail[(EXPR) ? 1 : -1] __unused
#endif

/**
 * @def ALWAYS_INLINE
 * @brief Force inline of a function.
 */
#if defined(__clang__)
#define ALWAYS_INLINE inline __attribute__((always_inline))
#else
#define ALWAYS_INLINE inline __attribute__((always_inline))
#endif

#define __used __attribute__((__used__))
#define __unused __attribute__((__unused__))
#define __maybe_unused __attribute__((__unused__))
#define ARG_UNUSED(x) (void)(x)

#define likely(x) __builtin_expect(!!(x), 1)
#define unlikely(x) __builtin_expect(!!(x), 0)
#define __packed __attribute__((__packed__))
#define __aligned(x) __attribute__((__aligned__(x)))
#ifdef _WIN32
/* PE/COFF does not support weak definitions across objects; compile the
 * default hook implementations as normal symbols on Windows. Overriding
 * them there requires excluding the corresponding source from the build. */
#define __weak
#else
#define __weak __attribute__((__weak__))
#endif
/* Guarded: newlib's <sys/cdefs.h> defines some of these as well. */
#ifndef __noinline
#define __noinline __attribute__((noinline))
#endif
#ifndef __may_alias
#define __may_alias __attribute__((__may_alias__))
#endif
#define __deprecated __attribute__((deprecated))
#define __attribute_const__ __attribute__((__const__))
#define __must_check __attribute__((warn_unused_result))
#define __attribute_nonnull(...) __attribute__((nonnull(__VA_ARGS__)))
#define __printf_like(f, a) __attribute__((format(printf, f, a)))
#define __cleanup(x) __attribute__((cleanup(x)))

#if __STDC_VERSION__ >= 202311L
#define __fallthrough [[fallthrough]]
#elif __GNUC__ >= 7
#define __fallthrough __attribute__((fallthrough))
#else
#define __fallthrough
#endif

#ifndef CODE_UNREACHABLE
#define CODE_UNREACHABLE __builtin_unreachable()
#endif

/** Toolchain GCC version in xxyyzz for xx.yy.zz. Zero if not GCC compatible. */
#ifdef __GNUC__
#define TOOLCHAIN_GCC_VERSION __GNUC__
#else
#define TOOLCHAIN_GCC_VERSION 0
#endif

/** Toolchain clang version in xxyyzz for xx.yy.zz. Zero if not clang compatible. */
#ifdef __clang__
#define TOOLCHAIN_CLANG_VERSION __clang_major__
#else
#define TOOLCHAIN_CLANG_VERSION 0
#endif

/** @brief Count number of bits set in a 32-bit word. */
#define POPCOUNT(x) __builtin_popcount(x)

/** @brief Count leading zeros in a 32-bit word. */
#define CLZ(x) __builtin_clz(x)

/** @brief Count trailing zeros in a 32-bit word. */
#define CTZ(x) __builtin_ctz(x)

/**
 * @def __noinit
 * @brief Place a variable in a non-initialized memory section.
 *
 * Without a Zephyr linker script this maps to regular static storage.
 */
#define __noinit

#ifndef __ASMLANGUAGE

/*
 * Endianness detection based on compiler predefined macros. Cortex-M is
 * little endian, but keep the detection generic.
 */
#ifndef __ORDER_BIG_ENDIAN__
#define __ORDER_BIG_ENDIAN__ 4321
#endif
#ifndef __ORDER_LITTLE_ENDIAN__
#define __ORDER_LITTLE_ENDIAN__ 1234
#endif
#ifndef __BYTE_ORDER__
#if defined(__ARMEL__) || defined(__i386__) || defined(__x86_64__)
#define __BYTE_ORDER__ __ORDER_LITTLE_ENDIAN__
#elif defined(__ARMEB__)
#define __BYTE_ORDER__ __ORDER_BIG_ENDIAN__
#else
#error "Unable to determine byte order"
#endif
#endif

/** @brief 1 if target is little endian, 0 otherwise. */
#define ZEP_LITTLE_ENDIAN (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)

/** @brief 1 if target is big endian, 0 otherwise. */
#define ZEP_BIG_ENDIAN (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)

#endif /* !__ASMLANGUAGE */

#endif /* ZEP_INCLUDE_TOOLCHAIN_H_ */
