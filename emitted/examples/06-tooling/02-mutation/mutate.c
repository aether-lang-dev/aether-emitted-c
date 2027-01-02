// aether-include: std/string
// aether-include: std/fs
// aether-include: std/os
// aether-entry: main
#if defined(__MINGW32__) && !defined(__USE_MINGW_ANSI_STDIO)
#define __USE_MINGW_ANSI_STDIO 1
#endif
#if defined(__clang__)
#pragma STDC FP_CONTRACT OFF
#elif defined(_MSC_VER)
#pragma fp_contract(off)
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdatomic.h>
#include <stdint.h>
#include <time.h>
#include <setjmp.h>
#if defined(_MSC_VER)
#  ifndef _SSIZE_T_DEFINED
#    define _SSIZE_T_DEFINED
typedef intptr_t ssize_t;
#  endif
#  ifndef _AE_PID_T_DEFINED
#    define _AE_PID_T_DEFINED
typedef int pid_t;
typedef unsigned short mode_t;
#  endif
#endif
#include "aether_panic.h"
extern int  aether_exec_interrupting(void);
extern void aether_exec_reraise(void);
#ifndef AETHER_MAYBE_UNUSED
#  if defined(__GNUC__) || defined(__clang__)
#    define AETHER_MAYBE_UNUSED __attribute__((unused))
#  else
#    define AETHER_MAYBE_UNUSED
#  endif
#endif
#ifdef __OPTIMIZE__
#    define AETHER_OWN_BODIES 1
#    define AETHER_OWN_BODY static
#else
#    define AETHER_OWN_BODY
#endif
#ifndef AETHER_ALWAYS_INLINE
#  if defined(__GNUC__) || defined(__clang__)
#    define AETHER_ALWAYS_INLINE inline __attribute__((always_inline))
#  elif defined(_MSC_VER)
#    define AETHER_ALWAYS_INLINE __forceinline
#  else
#    define AETHER_ALWAYS_INLINE inline
#  endif
#endif
#ifndef AETHER_RT_DATA
#define AETHER_RT_DATA
#define AETHER_RT_DATA_PRESENT(s) 1
#endif
extern _Atomic int aether_alloc_test_armed AETHER_RT_DATA;
extern int  aether_alloc_test_refuses(void);
extern void aether_alloc_failed(int why);
static inline AETHER_MAYBE_UNUSED void* (_aether_alloc)(size_t size, int zeroed, const char* what) {
    void* p = (AETHER_RT_DATA_PRESENT(aether_alloc_test_armed) &&
               atomic_load_explicit(&aether_alloc_test_armed, memory_order_relaxed) &&
               aether_alloc_test_refuses()) ? (void*)0 : zeroed ? calloc(1, size) : malloc(size);
    if (!p) aether_out_of_memory(what);
    return p;
}
static inline AETHER_MAYBE_UNUSED void* (_aether_alloc_or_null)(size_t size) {
    void* p = (AETHER_RT_DATA_PRESENT(aether_alloc_test_armed) &&
               atomic_load_explicit(&aether_alloc_test_armed, memory_order_relaxed) &&
               aether_alloc_test_refuses()) ? (void*)0 : calloc(1, size);
    if (!p) aether_alloc_failed(5);  /* AETHER_STOP_OUT_OF_MEMORY */
    return p;
}
#include "aether_slice.h"
#include "aether_stringseq.h"
#include "aether_string_inline.h"
#include "aether_string_inline.h"
#include "aether_string_inline.h"
#ifdef _WIN32
#define AETHER_THREAD_TYPES_ONLY 1
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#define NOUSER
#define NOGDI
#define NOMINMAX
#elif defined(__EMSCRIPTEN__)
#include <emscripten.h>
#else
#include <unistd.h>
#include <sched.h>
#endif
#ifndef likely
#  if defined(__GNUC__) || defined(__clang__)
#    define likely(x)   __builtin_expect(!!(x), 1)
#    define unlikely(x) __builtin_expect(!!(x), 0)
#  else
#    define likely(x)   (x)
#    define unlikely(x) (x)
#  endif
#endif
static inline AETHER_MAYBE_UNUSED void* aether_owned_take(void** p) { void* v = *p; *p = NULL; return v; }
#ifndef AETHER_WEAK_DEF
#  if defined(__GNUC__) || defined(__clang__)
#    define AETHER_WEAK_DEF __attribute__((weak))
#  else
#    define AETHER_WEAK_DEF
#  endif
#endif
#ifndef AETHER_LIB_LOCAL
#  if (defined(__GNUC__) || defined(__clang__)) && !defined(_WIN32)
#    define AETHER_LIB_LOCAL __attribute__((visibility("hidden")))
#  else
#    define AETHER_LIB_LOCAL
#  endif
#endif
#if defined(_WIN32) && defined(__GNUC__) && !defined(__clang__) && !defined(__OPTIMIZE__)
#  define AETHER_AVX_STACK_UNSAFE 1
#else
#  define AETHER_AVX_STACK_UNSAFE 0
#endif
#ifndef AETHER_GCC_COMPAT
#  if (defined(__GNUC__) || defined(__clang__)) && !defined(__EMSCRIPTEN__)
#    define AETHER_GCC_COMPAT 1
#  else
#    define AETHER_GCC_COMPAT 0
#  endif
#endif
#if AETHER_GCC_COMPAT
#  define _AE_ZERO_INIT
#else
#  define _AE_ZERO_INIT 0
#endif
#if AETHER_GCC_COMPAT
#  define _AE_FDIV0(a, s) ((a) / ((s) * 0.0))
#else
#  include <math.h>
#  define _AE_FDIV0(a, s) ((a) * (s) > 0 ? (double)INFINITY : (a) * (s) < 0 ? -(double)INFINITY : (double)NAN)
#endif
#if AETHER_GCC_COMPAT
#  define _AE_FMOD(a, b) __builtin_fmod((a), (b))
#  define _AE_FMODF(a, b) __builtin_fmodf((a), (b))
#  define _AE_FMODL(a, b) __builtin_fmodl((a), (b))
#else
#  define _AE_FMOD(a, b) fmod((a), (b))
#  define _AE_FMODF(a, b) fmodf((a), (b))
#  define _AE_FMODL(a, b) fmodl((a), (b))
#endif
#if AETHER_GCC_COMPAT
#  define _AE_MEMCPY(d, s, n) __builtin_memcpy((d), (s), (n))
#  define _AE_CLZ32(x) __builtin_clz(x)
#  define _AE_CLZ64(x) __builtin_clzll(x)
#  define _AE_POPCOUNT64(x) __builtin_popcountll(x)
#else
#  define _AE_MEMCPY(d, s, n) memcpy((d), (s), (n))
static inline AETHER_MAYBE_UNUSED int _ae_clz64(unsigned long long x) {
    int n = 0;
    if (!x) return 64;
    if (!(x >> 32)) { n += 32; x <<= 32; }
    if (!(x >> 48)) { n += 16; x <<= 16; }
    if (!(x >> 56)) { n += 8; x <<= 8; }
    if (!(x >> 60)) { n += 4; x <<= 4; }
    if (!(x >> 62)) { n += 2; x <<= 2; }
    if (!(x >> 63)) { n += 1; }
    return n;
}
static inline AETHER_MAYBE_UNUSED int _ae_popcount64(unsigned long long x) {
    x = x - ((x >> 1) & 0x5555555555555555ULL);
    x = (x & 0x3333333333333333ULL) + ((x >> 2) & 0x3333333333333333ULL);
    x = (x + (x >> 4)) & 0x0F0F0F0F0F0F0F0FULL;
    return (int)((x * 0x0101010101010101ULL) >> 56);
}
#  define _AE_CLZ32(x) (_ae_clz64((unsigned long long)(unsigned int)(x)) - 32)
#  define _AE_CLZ64(x) _ae_clz64((unsigned long long)(x))
#  define _AE_POPCOUNT64(x) _ae_popcount64((unsigned long long)(x))
#endif
static inline AETHER_MAYBE_UNUSED int _ae_cmp_su(int64_t s, uint64_t u) {
    if (s < 0) return -1;
    return (uint64_t)s < u ? -1 : (uint64_t)s > u ? 1 : 0;
}
#if defined(__x86_64__) && defined(__GNUC__) && !defined(__clang__)
static inline AETHER_MAYBE_UNUSED int _ae_shift_add_i32(int x, int y, unsigned k) {
    return (int32_t)((uint32_t)((int64_t)y - x) + ((uint32_t)x << k));
}
#else
#define _ae_shift_add_i32(x,y,k) (((x) * (int)((1u << (k)) - 1u)) + (y))
#endif
static inline AETHER_MAYBE_UNUSED int _ae_serial_mod_i32(int x, int d, int64_t m, unsigned k) {
#if defined(__x86_64__) && defined(__GNUC__) && !defined(__clang__)
    int64_t q = ((int64_t)x * m) >> k;
    int64_t y = (int64_t)x - ((x >> 31) & d);
    return (int)(y - q * d);
#else
    (void)m; (void)k; return x % d;
#endif
}
static inline AETHER_MAYBE_UNUSED int _ae_div_i32(int a, int b, const char* where) {
    if (b == 0) aether_panic(where);
    return b == -1 ? (int)((unsigned int)0 - (unsigned int)a) : a / b;
}
static inline AETHER_MAYBE_UNUSED int _ae_mod_i32(int a, int b, const char* where) {
    if (b == 0) aether_panic(where);
    return b == -1 ? 0 : a % b;
}
static inline AETHER_MAYBE_UNUSED uint32_t _ae_div_u32(uint32_t a, uint32_t b, const char* where) {
    if (b == 0) aether_panic(where);
    return a / b;
}
static inline AETHER_MAYBE_UNUSED uint32_t _ae_mod_u32(uint32_t a, uint32_t b, const char* where) {
    if (b == 0) aether_panic(where);
    return a % b;
}
static inline AETHER_MAYBE_UNUSED int64_t _ae_div_i64(int64_t a, int64_t b, const char* where) {
    if (b == 0) aether_panic(where);
    return b == -1 ? (int64_t)((uint64_t)0 - (uint64_t)a) : a / b;
}
static inline AETHER_MAYBE_UNUSED int64_t _ae_mod_i64(int64_t a, int64_t b, const char* where) {
    if (b == 0) aether_panic(where);
    return b == -1 ? 0 : a % b;
}
static inline AETHER_MAYBE_UNUSED uint64_t _ae_div_u64(uint64_t a, uint64_t b, const char* where) {
    if (b == 0) aether_panic(where);
    return a / b;
}
static inline AETHER_MAYBE_UNUSED uint64_t _ae_mod_u64(uint64_t a, uint64_t b, const char* where) {
    if (b == 0) aether_panic(where);
    return a % b;
}
#define _AE_F2I(name, src, dst, lo, lo_v, hi, hi_v) \
    static inline AETHER_MAYBE_UNUSED dst name(src v) { \
        return v != v ? (dst)0 : v <= (lo) ? (dst)(lo_v) : v >= (hi) ? (dst)(hi_v) : (dst)v; }
_AE_F2I(_ae_f2i8, double, int8_t, -128.0, -128, 127.0, 127)
_AE_F2I(_ae_ld2i8, long double, int8_t, -128.0, -128, 127.0, 127)
_AE_F2I(_ae_f2i16, double, int16_t, -32768.0, -32768, 32767.0, 32767)
_AE_F2I(_ae_ld2i16, long double, int16_t, -32768.0, -32768, 32767.0, 32767)
_AE_F2I(_ae_f2i32, double, int, -2147483648.0, (-2147483647 - 1), 2147483647.0, 2147483647)
_AE_F2I(_ae_ld2i32, long double, int, -2147483648.0, (-2147483647 - 1), 2147483647.0, 2147483647)
_AE_F2I(_ae_f2i64, double, int64_t, -9223372036854775808.0, INT64_MIN, 9223372036854775808.0, INT64_MAX)
_AE_F2I(_ae_ld2i64, long double, int64_t, -9223372036854775808.0, INT64_MIN, 9223372036854775808.0, INT64_MAX)
_AE_F2I(_ae_f2u8, double, uint8_t, 0.0, 0, 255.0, 255)
_AE_F2I(_ae_ld2u8, long double, uint8_t, 0.0, 0, 255.0, 255)
_AE_F2I(_ae_f2u16, double, uint16_t, 0.0, 0, 65535.0, 65535)
_AE_F2I(_ae_ld2u16, long double, uint16_t, 0.0, 0, 65535.0, 65535)
_AE_F2I(_ae_f2u32, double, uint32_t, 0.0, 0, 4294967295.0, 4294967295u)
_AE_F2I(_ae_ld2u32, long double, uint32_t, 0.0, 0, 4294967295.0, 4294967295u)
_AE_F2I(_ae_f2u64, double, uint64_t, 0.0, 0, 18446744073709551616.0, UINT64_MAX)
_AE_F2I(_ae_ld2u64, long double, uint64_t, 0.0, 0, 18446744073709551616.0, UINT64_MAX)
#if AETHER_GCC_COMPAT && (defined(__x86_64__) || defined(__i386__)) && !AETHER_AVX_STACK_UNSAFE
#  define AETHER_LANE_TARGET_AVX2 1
#else
#  define AETHER_LANE_TARGET_AVX2 0
#endif
#ifndef _AE_ON_WINDOWS
#  ifdef _WIN32
#    define _AE_ON_WINDOWS 1
#    define _AE_ON_APPLE 0
#    define _AE_ON_OTHER 0
#  elif defined(__APPLE__)
#    define _AE_ON_WINDOWS 0
#    define _AE_ON_APPLE 1
#    define _AE_ON_OTHER 0
#  else
#    define _AE_ON_WINDOWS 0
#    define _AE_ON_APPLE 0
#    define _AE_ON_OTHER 1
#  endif
#endif
#ifndef _AE_SEQ_OPEN
#  if AETHER_GCC_COMPAT
#    define _AE_SEQ_OPEN ({
#    define _AE_SEQ_LET(n) __auto_type n =
#    define _AE_SEQ_NEXT ;
#    define _AE_SEQ_CLOSE ; })
#    define _AE_C11_ONLY(d)
#    define _AE_AUTO(t) __auto_type
#  else
#    define _AE_SEQ_OPEN (
#    define _AE_SEQ_LET(n) n =
#    define _AE_SEQ_NEXT ,
#    define _AE_SEQ_CLOSE )
#    define _AE_C11_ONLY(d) d
#    define _AE_AUTO(t) t
#  endif
#endif
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
#ifdef _WIN32
int64_t aether_clock_ns(void);
static inline int64_t _aether_clock_ns(void) { return aether_clock_ns(); }
#elif defined(__EMSCRIPTEN__)
static inline int64_t _aether_clock_ns(void) {
    return (int64_t)(emscripten_get_now() * 1000000.0);
}
#elif defined(__STDC_HOSTED__) && (__STDC_HOSTED__ == 0)
static inline int64_t _aether_clock_ns(void) { return 0; }
#else
static inline int64_t _aether_clock_ns(void) {
    struct timespec _ts;
    clock_gettime(CLOCK_MONOTONIC, &_ts);
    return (int64_t)_ts.tv_sec * 1000000000LL + _ts.tv_nsec;
}
#endif
#include <string.h>
#include <stdlib.h>
#include <stddef.h>
extern void* aether_caps_malloc(size_t bytes);
extern const char* string_new_with_length(void* data, size_t length);
extern void string_retain(const char*);
extern void aether_string_publish(const void*);
extern const char* aether_string_var_take(const char* const* place, atomic_flag* lock);
extern void aether_string_var_store(const char** place, atomic_flag* lock, const char* v);
extern const char* aether_string_give_c(const void* s);
extern const char* aether_string_from_c(const char* s);
extern void* aether_string_keep_owned(const void* s);
struct _AeStrHdr { unsigned int magic; int ref_count; size_t length; size_t capacity; char* data; };
static inline AETHER_MAYBE_UNUSED int aether_str_count_now(const int* p) {
#if defined(_MSC_VER) && !defined(__clang__)
    return *(const volatile int*)p;
#else
    return __atomic_load_n(p, __ATOMIC_ACQUIRE);
#endif
}
static inline const char* aether_uniform_heap_str(const char* s, int is_heap) {
    if (!s) return (const char*)0;
    if (is_heap) return s;
    const unsigned char* _p = (const unsigned char*)s;
    if (_p[0] == 0xDE && _p[1] == 0xC0 && _p[2] == 0x57 && _p[3] == 0xAE) {
        struct _AeStrHdr* _h = (struct _AeStrHdr*)(void*)s;
        int _rc = aether_str_count_now(&_h->ref_count);
        if (_rc == 0x7FFFFFFF) return s;
        if (_rc & 0x40000000) string_retain(s); else _h->ref_count = _rc + 1;
        return s;
    }
    return aether_string_from_c(s);
}
static inline void* aether_str_as_ptr_result(const char* s) {
    if (!s) return (void*)0;
    const unsigned char* _p = (const unsigned char*)s;
    if (_p[0] == 0xDE && _p[1] == 0xC0 && _p[2] == 0x57 && _p[3] == 0xAE &&
        aether_str_count_now(&((const struct _AeStrHdr*)(const void*)s)->ref_count) == 0x7FFFFFFF)
        return (void*)((const struct _AeStrHdr*)(const void*)s)->data;
    return (void*)s;
}
static inline const char* aether_fnptr_give(const char* s) {
    aether_fnptr_mark((const void*)s);
    return s;
}
static inline void aether_fnptr_reset(void) { aether_fnptr_mark((const void*)0); }
static inline const char* aether_fnptr_take(const char* r) {
    return aether_uniform_heap_str(r, aether_fnptr_claim((const void*)r));
}
extern void string_release(const char*);
typedef void (*AetherUnwindFree)(const void*);
extern int aether_unwind_track(const void*, AetherUnwindFree);
extern int aether_unwind_track_place(const void*, const void*, AetherUnwindFree);
extern int aether_unwind_track_owned_place(const void*, void (*)(void*));
extern void aether_unwind_forget(const void*);
static inline AETHER_MAYBE_UNUSED void aether_unwind_forget_tok(int tok, const void* p) {
    if (tok > 0) aether_unwind_forget(p);
}
static inline AETHER_MAYBE_UNUSED int aether_slice_journal(const void* entry, AetherSlice v, AetherUnwindFree fn) {
    if (!(v.flags & (AETHER_SLICE_MADE | AETHER_SLICE_STRING))) return 0;
    return aether_unwind_track(entry, fn) ? 1 : -1;
}
static inline AETHER_MAYBE_UNUSED AetherSlice aether_slice_set_journal(AetherSlice* p, AetherSlice v, int* tok, const void* entry, AetherUnwindFree fn) {
    aether_slice_release(p);
    if (!*tok) *tok = aether_slice_journal(entry, v, fn);
    return v;
}
extern void aether_teardown(void*);
static inline AETHER_MAYBE_UNUSED int aether_str_is_counted(const char* s) {
    const unsigned char* _hp = (const unsigned char*)s;
    return s && _hp[0] == 0xDE && _hp[1] == 0xC0 && _hp[2] == 0x57 && _hp[3] == 0xAE;
}
extern const char* aether_string_adopt(const char*);
static inline void aether_heap_str_free(const char* s) {
    if (!s) return;
    const unsigned char* _hp = (const unsigned char*)s;
    if (_hp[0] == 0xDE && _hp[1] == 0xC0 && _hp[2] == 0x57 && _hp[3] == 0xAE) {
        struct _AeStrHdr* _h = (struct _AeStrHdr*)(void*)s;
        int _rc = aether_str_count_now(&_h->ref_count);
        if (_rc == 0x7FFFFFFF) return;
        if (!(_rc & 0x40000000) && _rc > 1) { _h->ref_count = _rc - 1; return; }
        string_release(s);
    }
}
static void aether_unwind_free_str(const void* p) {
    aether_heap_str_free((const char*)p);
}
static inline AETHER_MAYBE_UNUSED int aether_unwind_track_str_place(const void* place, const void* owned) {
    return aether_unwind_track_place(place, owned, aether_unwind_free_str);
}
extern void string_retain(const char*);
extern const char* aether_string_capture_owned(const char*);
extern void aether_string_release_captured(const char*);
static inline const char* aether_str_capture(const char* s) {
    return aether_string_capture_owned(s);
}
typedef union { atomic_long _ae_refs; long double _ld; void* _p; long long _ll; } _AeCellHeader;
static inline void* _aether_cell_new(size_t size) {
    _AeCellHeader* h = (_AeCellHeader*)_aether_alloc(sizeof(_AeCellHeader) + size, 1, "out of memory allocating a captured variable");
    atomic_init(&h->_ae_refs, 1);
    return (void*)(h + 1);
}
static inline void* _aether_cell_retain(void* cell) {
    if (cell) atomic_fetch_add_explicit(&((_AeCellHeader*)cell - 1)->_ae_refs, 1, memory_order_relaxed);
    return cell;
}
static inline int _aether_cell_last(_AeCellHeader* h) {
    return atomic_fetch_sub_explicit(&h->_ae_refs, 1, memory_order_acq_rel) == 1;
}
static inline void _aether_cell_release(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) free(h);
}
static inline AETHER_MAYBE_UNUSED void _aether_cell_release_slice(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (!_aether_cell_last(h)) return;
    aether_slice_release((AetherSlice*)(void*)cell);
    free(h);
}
static inline void _aether_str_cell_free_val(const char* s) {
    if (!s) return;
    const unsigned char* _hp = (const unsigned char*)s;
    if (_hp[0]==0xDE && _hp[1]==0xC0 && _hp[2]==0x57 && _hp[3]==0xAE) {
        string_release(s);
    }
}
static inline void _aether_cell_release_str(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _aether_str_cell_free_val(*(const char**)cell); free(h); }
}
static inline AETHER_MAYBE_UNUSED void _aether_cell_release_optstr(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (!_aether_cell_last(h)) return;
    const struct { int has; const char* val; }* o = cell;
    if (o->has) _aether_str_cell_free_val(o->val);
    free(h);
}
extern const char* aether_string_data(const void* s);
static inline AETHER_MAYBE_UNUSED void _aether_ptr_cell_set_str(void** cell, const char* owned) {
    aether_string_publish(owned);
    const char* _old = ((const char**)cell)[1];
    ((const char**)cell)[1] = owned;
    cell[0] = owned ? (void*)aether_string_data(owned) : NULL;
    _aether_str_cell_free_val(_old);
}
static inline AETHER_MAYBE_UNUSED void _aether_cell_release_ptr(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (!_aether_cell_last(h)) return;
    _aether_str_cell_free_val(((const char**)cell)[1]);
    free(h);
}
static inline void _aether_str_cell_set(const char* volatile* cell, const char* v) {
    const char* _old = *cell;
    *cell = v;
    _aether_str_cell_free_val(_old);
}
static inline AETHER_MAYBE_UNUSED void _aether_str_cell_set_shared(const char* volatile* cell, const char* v) {
    aether_string_publish(v);
    _aether_str_cell_set(cell, v);
}
static inline AETHER_MAYBE_UNUSED const char* _aether_str_elem_dup(const char* s) {
    if (!s) return s;
    if (aether_str_is_counted(s)) { string_retain(s); return s; }
    return aether_uniform_heap_str(s, 0);
}
static inline AETHER_MAYBE_UNUSED void _aether_str_elems_take(const char** into, const char* const volatile* src, int n) {
    for (int _k = 0; _k < n; _k++) into[_k] = _aether_str_elem_dup(src[_k]);
}
static inline AETHER_MAYBE_UNUSED void* _aether_array_arg_copy(void* dst, const volatile void* src, size_t n) {
    unsigned char* _d = (unsigned char*)dst;
    const volatile unsigned char* _s = (const volatile unsigned char*)src;
    for (size_t _i = 0; _i < n; _i++) _d[_i] = _s[_i];
    return dst;
}
static inline const char* _aether_str_cell_own(const char* s, int own) {
    if (!s || !own) return aether_uniform_heap_str(s, own);
    const unsigned char* _hp = (const unsigned char*)s;
    if (_hp[0]==0xDE && _hp[1]==0xC0 && _hp[2]==0x57 && _hp[3]==0xAE) return s;
    const char* _c = aether_uniform_heap_str(s, 0);
    aether_heap_str_free(s);
    return _c;
}
int string_char_at(const char*, int);
int string_equals(const char*, const char*);
int string_compare(const char*, const char*);
int list_add_closure_owned(void*, void*);
int list_set_closure_owned(void*, int, void*);
int map_put_closure_owned(void*, const char*, void*);
#include <stdarg.h>
extern void* aether_interp_string(const char* fmt, va_list ap);
extern size_t aether_interp_format(char* out, size_t cap, FILE* f, const char* fmt, va_list ap);
extern size_t aether_write_bytes(FILE* f, const char* p, size_t n, int newline);
static void* _aether_interp(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    void* owned = aether_interp_string(fmt, args);
    va_end(args);
    return owned;
}
static int _aether_interp_print(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    size_t n = aether_interp_format((char*)0, 0, stdout, fmt, args);
    va_end(args);
    return (int)n;
}
extern const char* aether_string_data(const void* s);
extern size_t aether_string_length(const void* s);
extern const char* string_new_with_length(void* data, size_t length);
static inline AETHER_MAYBE_UNUSED const char* _aether_msg_str(const char* s, int owned) {
    if (!s) return s;
    if (owned && aether_str_is_counted(s)) {
        int _rc = aether_str_count_now(&((const struct _AeStrHdr*)(const void*)s)->ref_count);
        if (_rc != 0x7FFFFFFF && (_rc & 0x3FFFFFFF) == 1) return s;
    }
    const char* c = string_new_with_length((void*)aether_string_data(s), aether_string_length(s));
    if (owned) aether_heap_str_free(s);
    return c;
}
extern int list_add_string_adopted(void* list, void* item);
extern int list_set_string_adopted(void* list, int index, void* item);
extern int list_set_string_owned(void* list, int index, void* item);
extern int map_put_string_adopted(void* map, const char* key, void* value);
static inline int _aether_list_add_take(void* list, void* item) {
    int ok = list_add_string_adopted(list, item);
    if (!ok) aether_heap_str_free((const char*)item);
    return ok;
}
static inline int _aether_map_put_take(void* map, const char* key, void* value) {
    int ok = map_put_string_adopted(map, key, value);
    if (!ok) aether_heap_str_free((const char*)value);
    return ok;
}
static inline const char* _aether_list_add_adopted(void* list, void* item) {
    return _aether_list_add_take(list, item) ? "" : "list.add failed";
}
static inline const char* _aether_map_put_adopted(void* map, const char* key, void* value) {
    return _aether_map_put_take(map, key, value) ? "" : "map.put failed";
}
extern int list_add_string_owned(void* list, void* item);
extern int map_put_string_owned(void* map, const char* key, void* value);
static inline const char* _aether_list_add_owned(void* list, void* item) {
    return list_add_string_owned(list, item) ? "" : "list.add failed";
}
static inline const char* _aether_map_put_owned(void* map, const char* key, void* value) {
    return map_put_string_owned(map, key, value) ? "" : "map.put failed";
}
static inline const char* _aether_list_add_closure(void* list, void* box) {
    return list_add_closure_owned(list, box) ? "" : "list.add failed";
}
static inline const char* _aether_map_put_closure(void* map, const char* key, void* box) {
    return map_put_closure_owned(map, key, box) ? "" : "map.put failed";
}
static inline const char* _aether_safe_str(const void* s) {
    if (!s) return "";
    return aether_string_data(s);
}
static inline int _aether_str_at(const void* s, int64_t i, const char* file, int line) {
    uint64_t n = s ? (uint64_t)aether_string_length(s) : 0;
    if ((uint64_t)i > n) aether_string_fail_index(i, n, file, line);
    if ((uint64_t)i == n) return 0;
    return (int)(unsigned char)_aether_safe_str(s)[i];
}
extern size_t aether_print_string(FILE* f, const void* s, int newline);
static inline int _aether_print_str(const void* s) {
    return (int)aether_print_string(stdout, s, 0);
}
static inline int _aether_println_str(const void* s) {
    return (int)aether_print_string(stdout, s, 1);
}
extern void aether_sleep_ms(int ms);
#if !AETHER_GCC_COMPAT
static void* _aether_ref_new(intptr_t val) { intptr_t* r = (intptr_t*)_aether_alloc(sizeof(intptr_t), 0, "out of memory allocating a ref"); *r = val; return (void*)r; }
#endif
#include "aether_closure_abi.h"
typedef void (*_AeFnPtr)(void);
static inline _AeFnPtr _aether_callee_fn(_AeFnPtr fn, const char* where) {
    if (!fn) aether_panic(where);
    return fn;
}
static inline void _aether_closure_env_retain(void* e) { if (e) atomic_fetch_add_explicit(&((_AeEnvHead*)e)->_ae_refs, 1, memory_order_relaxed); }
static inline AETHER_MAYBE_UNUSED void _aether_closure_elems_take(_AeClosure* into, const volatile _AeClosure* src, int n) {
    for (int _k = 0; _k < n; _k++) { into[_k] = src[_k]; _aether_closure_env_retain(into[_k].env); }
}
static inline void _aether_closure_env_release(void* e) { if (e) ((_AeEnvHead*)e)->_ae_dtor(e); }
static inline _AeClosure _aether_closure_retain(_AeClosure c) { _aether_closure_env_retain(c.env); return c; }
static inline AETHER_MAYBE_UNUSED int _aether_closure_holds_take(_AeClosure c) { int h = c.fn != 0; _aether_closure_env_release(c.env); return h; }
static AETHER_MAYBE_UNUSED void _aether_closure_drop_unwind(const void* p) { _AeClosure* c = (_AeClosure*)p; _aether_closure_env_release(c->env); c->env = (void*)0; }
static AETHER_MAYBE_UNUSED void _aether_seq_drop_unwind(const void* p) { StringSeq** s = (StringSeq**)p; string_seq_free(*s); *s = (StringSeq*)0; }
static AETHER_MAYBE_UNUSED void _aether_string_drop_unwind(const void* p) { const char** s = (const char**)p; aether_heap_str_free(*s); *s = (const char*)0; }
static inline AETHER_MAYBE_UNUSED void* _aether_send_target(void* t, const char* why) { if (!t) aether_panic(why); return t; }
static inline AETHER_MAYBE_UNUSED void _aether_seq_free_place(StringSeq** p) { string_seq_free(*p); *p = (StringSeq*)0; }
static inline void _aether_cell_release_closure(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _aether_closure_env_release(((_AeClosure*)cell)->env); free(h); }
}
static inline AETHER_MAYBE_UNUSED void _aether_cell_release_seq(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { string_seq_free(*(StringSeq**)cell); free(h); }
}
extern void aether_observe_notify(void* obj);
extern void aether_observe_notify_field(void* obj, int field);
extern int aether_unobserve_all(void* obj);
static inline void* _aether_box_closure(_AeClosure c) {
    _AeClosureBox* p = (_AeClosureBox*)_aether_alloc(sizeof(_AeClosureBox), 0, "out of memory boxing a closure");
    p->fn = c.fn; p->env = c.env; p->tag = _AE_CLOSURE_TAG;
    return (void*)p;
}
static inline void* _aether_box_closure_in(_AeClosureBox* p, _AeClosure c) {
    p->fn = c.fn; p->env = c.env; p->tag = _AE_CLOSURE_TAG;
    return (void*)p;
}
static inline _AeClosure _aether_unbox_closure(void* p) {
    if (!p || ((const _AeClosureBox*)p)->tag != _AE_CLOSURE_TAG) {
        aether_panic("unbox_closure() on a value that was never boxed. "
                     "A bare function stored into a `ptr` slot stays a raw code "
                     "pointer; only a value that crossed an `fn`-typed boundary or "
                     "went through box_closure() carries an environment. Declare the "
                     "slot `fn`, or box explicitly before storing it.");
    }
    _AeClosure c;
    c.fn = ((const _AeClosureBox*)p)->fn;
    c.env = ((const _AeClosureBox*)p)->env;
    return c;
}
static inline _AeClosure _aether_unbox_closure_owned(void* p) {
    return _aether_closure_retain(_aether_unbox_closure(p));
}
static inline void _aether_release_closure(void* p) {
    if (!p) return;
    _aether_closure_env_release(_aether_unbox_closure(p).env);
    free(p);
}
typedef struct { _AeClosure compute; intptr_t value; int evaluated; } _AeThunk;
static inline void* _aether_thunk_new(_AeClosure c) { _AeThunk* t = (_AeThunk*)_aether_alloc(sizeof(_AeThunk), 0, "out of memory allocating a lazy value"); t->compute = c; t->value = 0; t->evaluated = 0; return (void*)t; }
static inline intptr_t _aether_thunk_force(void* p) { _AeThunk* t = (_AeThunk*)p; if (!t->evaluated) { t->value = (intptr_t)((intptr_t(*)(void*))t->compute.fn)(t->compute.env); t->evaluated = 1; } return t->value; }
static inline void _aether_thunk_free(void* p) { if (p) free(p); }
#if !defined(_WIN32) && !defined(__EMSCRIPTEN__) && defined(__STDC_HOSTED__) && (__STDC_HOSTED__ == 1) && !defined(__arm__) && !defined(__thumb__) && !defined(ESP_PLATFORM)
#include <termios.h>
static struct termios _aether_orig_termios;
static void _aether_raw_mode(void) {
    tcgetattr(0, &_aether_orig_termios);
    struct termios raw = _aether_orig_termios;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &raw);
}
static void _aether_cooked_mode(void) {
    tcsetattr(0, TCSANOW, &_aether_orig_termios);
}
#else
static void _aether_raw_mode(void) {}
static void _aether_cooked_mode(void) {}
#endif
#define _AE_CTX_INLINE 64
typedef void (*_aether_ctx_release_fn)(void*);
#if defined(AETHER_NO_THREADING)
typedef struct { void* inl[_AE_CTX_INLINE]; _aether_ctx_release_fn rel_inl[_AE_CTX_INLINE]; void** heap; _aether_ctx_release_fn* rel_heap; int depth; int cap; } _AeCtxStack;
static void _aether_ctx_stack_release(void* p) { _AeCtxStack* s = (_AeCtxStack*)p; free(s->heap); free((void*)s->rel_heap); }
static const char _aether_ctx_key = 0;
static _AeCtxStack* _aether_ctx_state(void) { _AeCtxStack* s = (_AeCtxStack*)aether_context_local(&_aether_ctx_key, sizeof(_AeCtxStack), _aether_ctx_stack_release); if (!s) aether_panic("builder blocks: no memory for this task's stack"); return s; }
#define _aether_ctx_inline (_aether_ctx_state()->inl)
#define _aether_ctx_release_inline (_aether_ctx_state()->rel_inl)
#define _aether_ctx_heap (_aether_ctx_state()->heap)
#define _aether_ctx_release_heap (_aether_ctx_state()->rel_heap)
#define _aether_ctx_depth (_aether_ctx_state()->depth)
#define _aether_ctx_cap (_aether_ctx_state()->cap)
#else
#if defined(_MSC_VER)
#  define _AE_CTX_TLS __declspec(thread)
#elif defined(__GNUC__) && !defined(_WIN32) && !defined(__APPLE__)
#  define _AE_CTX_TLS __thread __attribute__((tls_model("global-dynamic")))
#elif defined(__GNUC__)
#  define _AE_CTX_TLS __thread
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
#  define _AE_CTX_TLS _Thread_local
#else
#  define _AE_CTX_TLS
#endif
static _AE_CTX_TLS void* _aether_ctx_inline[_AE_CTX_INLINE];
static _AE_CTX_TLS _aether_ctx_release_fn _aether_ctx_release_inline[_AE_CTX_INLINE];
static _AE_CTX_TLS void** _aether_ctx_heap = 0;
static _AE_CTX_TLS _aether_ctx_release_fn* _aether_ctx_release_heap = 0;
static _AE_CTX_TLS int _aether_ctx_depth = 0;
static _AE_CTX_TLS int _aether_ctx_cap = 0;
#endif
#define _aether_ctx_stack (_aether_ctx_heap ? _aether_ctx_heap : _aether_ctx_inline)
#define _aether_ctx_release (_aether_ctx_release_heap ? _aether_ctx_release_heap : _aether_ctx_release_inline)
static inline void _aether_ctx_grow(void) { int cap = _aether_ctx_heap ? _aether_ctx_cap * 2 : _AE_CTX_INLINE * 2; void** s = (void**)malloc(sizeof(void*) * (size_t)cap); _aether_ctx_release_fn* r = (_aether_ctx_release_fn*)malloc(sizeof(_aether_ctx_release_fn) * (size_t)cap); if (!s || !r) aether_panic("builder blocks nest deeper than memory allows"); memcpy(s, _aether_ctx_stack, sizeof(void*) * (size_t)_aether_ctx_depth); memcpy(r, _aether_ctx_release, sizeof(_aether_ctx_release_fn) * (size_t)_aether_ctx_depth); free(_aether_ctx_heap); free((void*)_aether_ctx_release_heap); _aether_ctx_heap = s; _aether_ctx_release_heap = r; _aether_ctx_cap = cap; }
static inline void _aether_ctx_fit(void) { if (!_aether_ctx_heap || _aether_ctx_depth > _AE_CTX_INLINE / 2) return; memcpy(_aether_ctx_inline, _aether_ctx_heap, sizeof(void*) * (size_t)_aether_ctx_depth); memcpy(_aether_ctx_release_inline, _aether_ctx_release_heap, sizeof(_aether_ctx_release_fn) * (size_t)_aether_ctx_depth); free(_aether_ctx_heap); free((void*)_aether_ctx_release_heap); _aether_ctx_heap = 0; _aether_ctx_release_heap = 0; _aether_ctx_cap = 0; }
static inline void _aether_ctx_push(void* ctx) { if (_aether_ctx_depth == (_aether_ctx_heap ? _aether_ctx_cap : _AE_CTX_INLINE)) _aether_ctx_grow(); _aether_ctx_release[_aether_ctx_depth] = 0; _aether_ctx_stack[_aether_ctx_depth++] = ctx; }
static inline void _aether_ctx_pop(void) { if (_aether_ctx_depth > 0) _aether_ctx_depth--; _aether_ctx_fit(); }
static inline void* _aether_ctx_get(void) { return _aether_ctx_depth > 0 ? _aether_ctx_stack[_aether_ctx_depth-1] : (void*)0; }
static inline void _aether_ctx_own(void* ctx, void (*release)(void*)) { if (_aether_ctx_depth > 0 && _aether_ctx_stack[_aether_ctx_depth-1] == ctx) _aether_ctx_release[_aether_ctx_depth-1] = release; }
static inline void _aether_ctx_unwind(int depth) { while (_aether_ctx_depth > depth) { _aether_ctx_depth--; void (*r)(void*) = _aether_ctx_release[_aether_ctx_depth]; _aether_ctx_release[_aether_ctx_depth] = 0; if (r && _aether_ctx_stack[_aether_ctx_depth]) r(_aether_ctx_stack[_aether_ctx_depth]); } _aether_ctx_fit(); }
static inline void _aether_ctx_unwind_at(const void* depth) { _aether_ctx_unwind(*(const int*)depth); }

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif

void aether_args_init(int argc, char** argv);
int aether_main_status(int rc);
void aether_capsicum_autosandbox(void);
#ifdef _WIN32
void aether_console_init(void);
#endif

#ifdef _WIN32
#undef DELETE
#undef ERROR
#undef IN
#undef OUT
#undef OPTIONAL
#undef CONST
#undef interface
#undef small
#undef near
#undef far
#undef NEAR
#undef FAR
#endif
#ifdef _MSC_VER
#undef min
#undef max
#endif


/* The program's string literals: static, pinned AetherStrings. */
typedef struct { unsigned int magic; int ref_count; size_t length; size_t capacity; char* data; } _AeStaticStr;
static const char _ae_slit_089c3f07b5458feb_bytes[] = "ae";
static const _AeStaticStr _ae_slit_089c3f07b5458feb = { 0xAE57C0DEu, 0x7FFFFFFF, 2, 3, (char*)_ae_slit_089c3f07b5458feb_bytes };
static const char _ae_slit_cbf29ce484222325_bytes[] = "";
static const _AeStaticStr _ae_slit_cbf29ce484222325 = { 0xAE57C0DEu, 0x7FFFFFFF, 0, 1, (char*)_ae_slit_cbf29ce484222325_bytes };
static const char _ae_slit_aea61ffa11aab221_bytes[] = "AETHER_CACHE_DIR";
static const _AeStaticStr _ae_slit_aea61ffa11aab221 = { 0xAE57C0DEu, 0x7FFFFFFF, 16, 17, (char*)_ae_slit_aea61ffa11aab221_bytes };
static const char _ae_slit_6274b9572c05f3d4_bytes[] = "AETHER_LIB_DIR";
static const _AeStaticStr _ae_slit_6274b9572c05f3d4 = { 0xAE57C0DEu, 0x7FFFFFFF, 14, 15, (char*)_ae_slit_6274b9572c05f3d4_bytes };
static const char _ae_slit_830cf17637260a67_bytes[] = "check";
static const _AeStaticStr _ae_slit_830cf17637260a67 = { 0xAE57C0DEu, 0x7FFFFFFF, 5, 6, (char*)_ae_slit_830cf17637260a67_bytes };
static const char _ae_slit_c7f6384f39728b1e_bytes[] = "error[";
static const _AeStaticStr _ae_slit_c7f6384f39728b1e = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_c7f6384f39728b1e_bytes };
static const char _ae_slit_802517e298c70b03_bytes[] = "build";
static const _AeStaticStr _ae_slit_802517e298c70b03 = { 0xAE57C0DEu, 0x7FFFFFFF, 5, 6, (char*)_ae_slit_802517e298c70b03_bytes };
static const char _ae_slit_07d05907b49855b5_bytes[] = "-o";
static const _AeStaticStr _ae_slit_07d05907b49855b5 = { 0xAE57C0DEu, 0x7FFFFFFF, 2, 3, (char*)_ae_slit_07d05907b49855b5_bytes };
static const char _ae_slit_b909423de85e9493_bytes[] = "AE_SPEC_FORMAT";
static const _AeStaticStr _ae_slit_b909423de85e9493 = { 0xAE57C0DEu, 0x7FFFFFFF, 14, 15, (char*)_ae_slit_b909423de85e9493_bytes };
static const char _ae_slit_3fe10a01412fdb2a_bytes[] = "AE_SPEC_REPORT";
static const _AeStaticStr _ae_slit_3fe10a01412fdb2a = { 0xAE57C0DEu, 0x7FFFFFFF, 14, 15, (char*)_ae_slit_3fe10a01412fdb2a_bytes };
static const char _ae_slit_d00dee394164836a_bytes[] = "aeocha";
static const _AeStaticStr _ae_slit_d00dee394164836a = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_d00dee394164836a_bytes };
static const char _ae_slit_d0270c241875d18b_bytes[] = "failed=";
static const _AeStaticStr _ae_slit_d0270c241875d18b = { 0xAE57C0DEu, 0x7FFFFFFF, 7, 8, (char*)_ae_slit_d0270c241875d18b_bytes };
static const char _ae_slit_af63a24c860189fe_bytes[] = "/";
static const _AeStaticStr _ae_slit_af63a24c860189fe = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63a24c860189fe_bytes };
static const char _ae_slit_af63a34c86018bb1_bytes[] = ".";
static const _AeStaticStr _ae_slit_af63a34c86018bb1 = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63a34c86018bb1_bytes };
static const char _ae_slit_34468d73a67c35de_bytes[] = " >= ";
static const _AeStaticStr _ae_slit_34468d73a67c35de = { 0xAE57C0DEu, 0x7FFFFFFF, 4, 5, (char*)_ae_slit_34468d73a67c35de_bytes };
static const char _ae_slit_c351ea17ce62531b_bytes[] = " < ";
static const _AeStaticStr _ae_slit_c351ea17ce62531b = { 0xAE57C0DEu, 0x7FFFFFFF, 3, 4, (char*)_ae_slit_c351ea17ce62531b_bytes };
static const char _ae_slit_a480dfeaa56cf34e_bytes[] = "GTE->LT";
static const _AeStaticStr _ae_slit_a480dfeaa56cf34e = { 0xAE57C0DEu, 0x7FFFFFFF, 7, 8, (char*)_ae_slit_a480dfeaa56cf34e_bytes };
static const char _ae_slit_463c6373b0d65e24_bytes[] = " <= ";
static const _AeStaticStr _ae_slit_463c6373b0d65e24 = { 0xAE57C0DEu, 0x7FFFFFFF, 4, 5, (char*)_ae_slit_463c6373b0d65e24_bytes };
static const char _ae_slit_c34ade17ce5c2009_bytes[] = " > ";
static const _AeStaticStr _ae_slit_c34ade17ce5c2009 = { 0xAE57C0DEu, 0x7FFFFFFF, 3, 4, (char*)_ae_slit_c34ade17ce5c2009_bytes };
static const char _ae_slit_2aae11ceda2d3d88_bytes[] = "LTE->GT";
static const _AeStaticStr _ae_slit_2aae11ceda2d3d88 = { 0xAE57C0DEu, 0x7FFFFFFF, 7, 8, (char*)_ae_slit_2aae11ceda2d3d88_bytes };
static const char _ae_slit_3d482473abaed9f3_bytes[] = " == ";
static const _AeStaticStr _ae_slit_3d482473abaed9f3 = { 0xAE57C0DEu, 0x7FFFFFFF, 4, 5, (char*)_ae_slit_3d482473abaed9f3_bytes };
static const char _ae_slit_2f49a874349b363f_bytes[] = " != ";
static const _AeStaticStr _ae_slit_2f49a874349b363f = { 0xAE57C0DEu, 0x7FFFFFFF, 4, 5, (char*)_ae_slit_2f49a874349b363f_bytes };
static const char _ae_slit_d172898eb4b777a9_bytes[] = "EQ->NE";
static const _AeStaticStr _ae_slit_d172898eb4b777a9 = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_d172898eb4b777a9_bytes };
static const char _ae_slit_0f59cd60c48f1cf5_bytes[] = "NE->EQ";
static const _AeStaticStr _ae_slit_0f59cd60c48f1cf5 = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_0f59cd60c48f1cf5_bytes };
static const char _ae_slit_c38b7017ce92fc14_bytes[] = " + ";
static const _AeStaticStr _ae_slit_c38b7017ce92fc14 = { 0xAE57C0DEu, 0x7FFFFFFF, 3, 4, (char*)_ae_slit_c38b7017ce92fc14_bytes };
static const char _ae_slit_c384e417ce8da282_bytes[] = " - ";
static const _AeStaticStr _ae_slit_c384e417ce8da282 = { 0xAE57C0DEu, 0x7FFFFFFF, 3, 4, (char*)_ae_slit_c384e417ce8da282_bytes };
static const char _ae_slit_4663f27f598dbe93_bytes[] = "ADD->SUB";
static const _AeStaticStr _ae_slit_4663f27f598dbe93 = { 0xAE57C0DEu, 0x7FFFFFFF, 8, 9, (char*)_ae_slit_4663f27f598dbe93_bytes };
static const char _ae_slit_e7dfb7de04e774b9_bytes[] = "SUB->ADD";
static const _AeStaticStr _ae_slit_e7dfb7de04e774b9 = { 0xAE57C0DEu, 0x7FFFFFFF, 8, 9, (char*)_ae_slit_e7dfb7de04e774b9_bytes };
static const char _ae_slit_c38ed617ce95df3d_bytes[] = " * ";
static const _AeStaticStr _ae_slit_c38ed617ce95df3d = { 0xAE57C0DEu, 0x7FFFFFFF, 3, 4, (char*)_ae_slit_c38ed617ce95df3d_bytes };
static const char _ae_slit_c37dd817ce876f70_bytes[] = " / ";
static const _AeStaticStr _ae_slit_c37dd817ce876f70 = { 0xAE57C0DEu, 0x7FFFFFFF, 3, 4, (char*)_ae_slit_c37dd817ce876f70_bytes };
static const char _ae_slit_c8ba6a9e170d62f9_bytes[] = "MUL->DIV";
static const _AeStaticStr _ae_slit_c8ba6a9e170d62f9 = { 0xAE57C0DEu, 0x7FFFFFFF, 8, 9, (char*)_ae_slit_c8ba6a9e170d62f9_bytes };
static const char _ae_slit_0441df741c504c05_bytes[] = " && ";
static const _AeStaticStr _ae_slit_0441df741c504c05 = { 0xAE57C0DEu, 0x7FFFFFFF, 4, 5, (char*)_ae_slit_0441df741c504c05_bytes };
static const char _ae_slit_1cbac9727792cd8d_bytes[] = " || ";
static const _AeStaticStr _ae_slit_1cbac9727792cd8d = { 0xAE57C0DEu, 0x7FFFFFFF, 4, 5, (char*)_ae_slit_1cbac9727792cd8d_bytes };
static const char _ae_slit_dfac043b0acb5f6c_bytes[] = "AND->OR";
static const _AeStaticStr _ae_slit_dfac043b0acb5f6c = { 0xAE57C0DEu, 0x7FFFFFFF, 7, 8, (char*)_ae_slit_dfac043b0acb5f6c_bytes };
static const char _ae_slit_fe84486533cf5b18_bytes[] = "OR->AND";
static const _AeStaticStr _ae_slit_fe84486533cf5b18 = { 0xAE57C0DEu, 0x7FFFFFFF, 7, 8, (char*)_ae_slit_fe84486533cf5b18_bytes };
static const char _ae_slit_649d60efb656d3c5_bytes[] = "GT->LT";
static const _AeStaticStr _ae_slit_649d60efb656d3c5 = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_649d60efb656d3c5_bytes };
static const char _ae_slit_10f3dbd2311dec29_bytes[] = "LT->GT";
static const _AeStaticStr _ae_slit_10f3dbd2311dec29 = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_10f3dbd2311dec29_bytes };
static const char _ae_slit_5f121efff13b5b58_bytes[] = "STR->EMPTY";
static const _AeStaticStr _ae_slit_5f121efff13b5b58 = { 0xAE57C0DEu, 0x7FFFFFFF, 10, 11, (char*)_ae_slit_5f121efff13b5b58_bytes };
static const char _ae_slit_d0049a649c83d1d3_bytes[] = "AE_MUTANT";
static const _AeStaticStr _ae_slit_d0049a649c83d1d3 = { 0xAE57C0DEu, 0x7FFFFFFF, 9, 10, (char*)_ae_slit_d0049a649c83d1d3_bytes };
static const char _ae_slit_ec177ed78a8eea0d_bytes[] = "EMPTY->NONEMPTY";
static const _AeStaticStr _ae_slit_ec177ed78a8eea0d = { 0xAE57C0DEu, 0x7FFFFFFF, 15, 16, (char*)_ae_slit_ec177ed78a8eea0d_bytes };
static const char _ae_slit_7f7de39c4bcebddb_bytes[] = "/tmp";
static const _AeStaticStr _ae_slit_7f7de39c4bcebddb = { 0xAE57C0DEu, 0x7FFFFFFF, 4, 5, (char*)_ae_slit_7f7de39c4bcebddb_bytes };
static const char _ae_slit_eb818f5722690794_bytes[] = "cannot set env var";
static const _AeStaticStr _ae_slit_eb818f5722690794 = { 0xAE57C0DEu, 0x7FFFFFFF, 18, 19, (char*)_ae_slit_eb818f5722690794_bytes };
static const char _ae_slit_2336f721d59b3d61_bytes[] = "cannot unset env var";
static const _AeStaticStr _ae_slit_2336f721d59b3d61 = { 0xAE57C0DEu, 0x7FFFFFFF, 20, 21, (char*)_ae_slit_2336f721d59b3d61_bytes };
static const char _ae_slit_a4bd59cabf640345_bytes[] = "cannot delete file";
static const _AeStaticStr _ae_slit_a4bd59cabf640345 = { 0xAE57C0DEu, 0x7FFFFFFF, 18, 19, (char*)_ae_slit_a4bd59cabf640345_bytes };
static const char _ae_slit_1c37595465e15fea_bytes[] = "cannot delete directory";
static const _AeStaticStr _ae_slit_1c37595465e15fea = { 0xAE57C0DEu, 0x7FFFFFFF, 23, 24, (char*)_ae_slit_1c37595465e15fea_bytes };
static const char _ae_slit_6df5d3096916e8fb_bytes[] = "cannot stat path";
static const _AeStaticStr _ae_slit_6df5d3096916e8fb = { 0xAE57C0DEu, 0x7FFFFFFF, 16, 17, (char*)_ae_slit_6df5d3096916e8fb_bytes };
static const char _ae_slit_987b3535d2076c14_bytes[] = "null list";
static const _AeStaticStr _ae_slit_987b3535d2076c14 = { 0xAE57C0DEu, 0x7FFFFFFF, 9, 10, (char*)_ae_slit_987b3535d2076c14_bytes };
static const char _ae_slit_a8e0aadbc74149a1_bytes[] = "index out of range";
static const _AeStaticStr _ae_slit_a8e0aadbc74149a1 = { 0xAE57C0DEu, 0x7FFFFFFF, 18, 19, (char*)_ae_slit_a8e0aadbc74149a1_bytes };
static const char _ae_slit_07605f1c8d2c9d62_bytes[] = "not a string";
static const _AeStaticStr _ae_slit_07605f1c8d2c9d62 = { 0xAE57C0DEu, 0x7FFFFFFF, 12, 13, (char*)_ae_slit_07605f1c8d2c9d62_bytes };
typedef struct os_LocalTime os_LocalTime;
typedef struct fs_Stat fs_Stat;
typedef struct os_LocalTime {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
    int nanos;
    int tz_offset_minutes;
} os_LocalTime;

typedef struct fs_Stat {
    int kind;
    int mode;
    int64_t nlink;
    int64_t ino;
    int64_t dev;
    int64_t size;
    int64_t mtime_ns;
    int64_t allocated;
} fs_Stat;

typedef struct { const char* _0; int _1; const char* _2; } _tuple_string_int_string;
typedef struct { int _0; int _1; const char* _2; } _tuple_int_int_string;
typedef struct { int _0; int _1; int _2; const char* _3; } _tuple_int_int_int_string;
typedef struct { int _0; const char* _1; } _tuple_int_string;
typedef struct { void* _0; const char* _1; } _tuple_ptr_string;
typedef struct { const char* _0; const char* _1; int _2; const char* _3; } _tuple_string_string_int_string;
typedef struct { const char* _0; const char* _1; } _tuple_string_string;
typedef struct { void* _0; int _1; const char* _2; } _tuple_ptr_int_string;
typedef struct { int64_t _0; int _1; const char* _2; } _tuple_int64_t_int_string;
typedef struct { void* _0; int _1; } _tuple_ptr_int;
typedef struct { int _0; int64_t _1; int64_t _2; const char* _3; } _tuple_int_int64_t_int64_t_string;

/* Ownership of composite values (#2921): retain and drop every part. */
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_string_string_int_string(_tuple_string_string_int_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_string_string_int_string(_tuple_string_string_int_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_string_string_int_string(_tuple_string_string_int_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_string_string(_tuple_string_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_string_string(_tuple_string_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_string_string(_tuple_string_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_int_int_string(_tuple_int_int_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_int_int_string(_tuple_int_int_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_int_int_string(_tuple_int_int_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_int_int64_t_int64_t_string(_tuple_int_int64_t_int64_t_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_int_int64_t_int64_t_string(_tuple_int_int64_t_int64_t_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_int_int64_t_int64_t_string(_tuple_int_int64_t_int64_t_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_string_string_int_string(_tuple_string_string_int_string* p) {
    p->_0 = aether_uniform_heap_str(p->_0, 0);
    p->_1 = aether_uniform_heap_str(p->_1, 0);
    p->_3 = aether_uniform_heap_str(p->_3, 0);
}
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_string_string_int_string(_tuple_string_string_int_string* p) {
    aether_heap_str_free(p->_0); p->_0 = (const char*)0;
    aether_heap_str_free(p->_1); p->_1 = (const char*)0;
    aether_heap_str_free(p->_3); p->_3 = (const char*)0;
}
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_string_string_int_string(_tuple_string_string_int_string* p) {
    aether_string_publish(p->_0);
    aether_string_publish(p->_1);
    aether_string_publish(p->_3);
}
static AETHER_MAYBE_UNUSED void _ae_drop_unwind__tuple_string_string_int_string(const void* p) {
    _ae_drop__tuple_string_string_int_string((_tuple_string_string_int_string*)(void*)p);
}
static AETHER_MAYBE_UNUSED void _ae_cell_release__tuple_string_string_int_string(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _ae_drop__tuple_string_string_int_string((_tuple_string_string_int_string*)(void*)cell); free(h); }
}
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_string_string(_tuple_string_string* p) {
    p->_0 = aether_uniform_heap_str(p->_0, 0);
    p->_1 = aether_uniform_heap_str(p->_1, 0);
}
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_string_string(_tuple_string_string* p) {
    aether_heap_str_free(p->_0); p->_0 = (const char*)0;
    aether_heap_str_free(p->_1); p->_1 = (const char*)0;
}
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_string_string(_tuple_string_string* p) {
    aether_string_publish(p->_0);
    aether_string_publish(p->_1);
}
static AETHER_MAYBE_UNUSED void _ae_drop_unwind__tuple_string_string(const void* p) {
    _ae_drop__tuple_string_string((_tuple_string_string*)(void*)p);
}
static AETHER_MAYBE_UNUSED void _ae_cell_release__tuple_string_string(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _ae_drop__tuple_string_string((_tuple_string_string*)(void*)cell); free(h); }
}
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_int_int_string(_tuple_int_int_string* p) {
    p->_2 = aether_uniform_heap_str(p->_2, 0);
}
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_int_int_string(_tuple_int_int_string* p) {
    aether_heap_str_free(p->_2); p->_2 = (const char*)0;
}
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_int_int_string(_tuple_int_int_string* p) {
    aether_string_publish(p->_2);
}
static AETHER_MAYBE_UNUSED void _ae_drop_unwind__tuple_int_int_string(const void* p) {
    _ae_drop__tuple_int_int_string((_tuple_int_int_string*)(void*)p);
}
static AETHER_MAYBE_UNUSED void _ae_cell_release__tuple_int_int_string(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _ae_drop__tuple_int_int_string((_tuple_int_int_string*)(void*)cell); free(h); }
}
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_int_int64_t_int64_t_string(_tuple_int_int64_t_int64_t_string* p) {
    p->_3 = aether_uniform_heap_str(p->_3, 0);
}
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_int_int64_t_int64_t_string(_tuple_int_int64_t_int64_t_string* p) {
    aether_heap_str_free(p->_3); p->_3 = (const char*)0;
}
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_int_int64_t_int64_t_string(_tuple_int_int64_t_int64_t_string* p) {
    aether_string_publish(p->_3);
}
static AETHER_MAYBE_UNUSED void _ae_drop_unwind__tuple_int_int64_t_int64_t_string(const void* p) {
    _ae_drop__tuple_int_int64_t_int64_t_string((_tuple_int_int64_t_int64_t_string*)(void*)p);
}
static AETHER_MAYBE_UNUSED void _ae_cell_release__tuple_int_int64_t_int64_t_string(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _ae_drop__tuple_int_int64_t_int64_t_string((_tuple_int_int64_t_int64_t_string*)(void*)cell); free(h); }
}
static const int ae_const_mutation_SURVIVED = (0);
static const int ae_const_mutation_KILLED = (1);
static const int ae_const_mutation_NOCOMPILE = (2);
static const int ae_const_fs_STAT_KIND_DIR = (2);
// Forward declarations
static inline AETHER_MAYBE_UNUSED const char* mutation__ae_bin(void);
static inline AETHER_MAYBE_UNUSED const char* mutation__probe_binary(const char*);
static inline AETHER_MAYBE_UNUSED void mutation__remove_if_present(const char*);
static inline AETHER_MAYBE_UNUSED void mutation__restore_env(const char*, const char*);
static AETHER_MAYBE_UNUSED int mutation__oracle(const char*, const char*, const char*);
static AETHER_MAYBE_UNUSED int mutation__report_failed(const char*);
static AETHER_MAYBE_UNUSED int mutation__in_string(const char*, int);
static AETHER_MAYBE_UNUSED int mutation__line_at(const char*, int);
static AETHER_MAYBE_UNUSED int mutation__offset_of_nth(const char*, const char*, int);
static AETHER_MAYBE_UNUSED int mutation__count(const char*, const char*);
static AETHER_MAYBE_UNUSED const char* mutation__replace_nth(const char*, const char*, const char*, int);
static AETHER_MAYBE_UNUSED int mutation__count_strings(const char*, int);
static AETHER_MAYBE_UNUSED int mutation__offset_of_nth_string(const char*, int, int);
static AETHER_MAYBE_UNUSED const char* mutation__mutate_nth_string(const char*, int, int, const char*);
static AETHER_MAYBE_UNUSED const char* mutation__basename(const char*);
static inline AETHER_MAYBE_UNUSED void mutation__classify(const char*, const char*, const char*, const char*, const char*, void*, void*, void*, void*);
static AETHER_MAYBE_UNUSED void mutation__run_operator(const char*, const char*, const char*, const char*, const char*, const char*, const char*, const char*, void*, void*, void*, void*);
static AETHER_MAYBE_UNUSED void mutation__run_string_operator(const char*, const char*, int, const char*, const char*, const char*, const char*, const char*, void*, void*, void*, void*);
static AETHER_MAYBE_UNUSED int mutation_run(const char*, const char*, const char*);
static inline AETHER_MAYBE_UNUSED int os_args_count(void);
static inline AETHER_MAYBE_UNUSED const char* os_args_get(int);
static inline AETHER_MAYBE_UNUSED _tuple_string_string_int_string os_run_full(const char*, void*, void*, const char*);
static inline AETHER_MAYBE_UNUSED const char* os_temp_dir(void);
static inline AETHER_MAYBE_UNUSED int os_getpid(void);
static inline AETHER_MAYBE_UNUSED const char* os_setenv(const char*, const char*);
static inline AETHER_MAYBE_UNUSED const char* os_unsetenv(const char*);
static inline AETHER_MAYBE_UNUSED _tuple_string_string fs_read(const char*);
static inline AETHER_MAYBE_UNUSED const char* fs_write(const char*, const char*);
static inline AETHER_MAYBE_UNUSED const char* fs_delete(const char*);
static inline AETHER_MAYBE_UNUSED int fs_exists(const char*);
static inline AETHER_MAYBE_UNUSED const char* fs_delete_dir(const char*);
static inline AETHER_MAYBE_UNUSED _tuple_int_int_string fs_unlink(const char*);
static inline AETHER_MAYBE_UNUSED _tuple_int_int64_t_int64_t_string fs_file_stat(const char*);
static inline AETHER_MAYBE_UNUSED int fs__is_dot_entry(const char*);
static AETHER_MAYBE_UNUSED const char* fs_remove_tree(const char*);
static inline AETHER_MAYBE_UNUSED _tuple_string_string list_get_string(void*, int);

// Extern C function: os_system
int os_system(const char*);

// Extern C function: os_exec_raw
const char* os_exec_raw(const char*);

// Extern C function: os_run
int os_run(const char*, void*, void*);

// Extern C function: os_run_capture_raw
const char* os_run_capture_raw(const char*, void*, void*);

// Extern C function: os_run_capture_status_raw
_tuple_string_int_string os_run_capture_status_raw(const char*, void*, void*);

// Extern C function: os_run_pipe_raw
_tuple_int_int_string os_run_pipe_raw(const char*, void*, void*);

// Extern C function: os_run_socket_raw
_tuple_int_int_string os_run_socket_raw(const char*, void*, void*);

// Extern C function: os_socketpair_raw
_tuple_int_int_string os_socketpair_raw(void);

// Extern C function: os_run_stdio_raw
_tuple_int_int_int_string os_run_stdio_raw(const char*, void*, void*, int, const char*, const char*);

// Extern C function: os_wait_pid_raw
_tuple_int_string os_wait_pid_raw(int);

// Extern C function: os_run_pipe_drain_and_wait_raw
_tuple_string_int_string os_run_pipe_drain_and_wait_raw(const char*, void*, void*);

// Extern C function: os_spawn_raw
_tuple_int_string os_spawn_raw(const char*, void*, void*);

// Extern C function: os_spawn_to_raw
_tuple_int_string os_spawn_to_raw(const char*, void*, void*, const char*);

// Extern C function: os_spawn_detached_raw
_tuple_int_string os_spawn_detached_raw(const char*, void*, void*, const char*);

// Extern C function: os_spawn_tree_to_raw
_tuple_ptr_string os_spawn_tree_to_raw(const char*, void*, void*, const char*, int);

// Extern C function: os_tree_token_raw
int os_tree_token_raw(void*);

// Extern C function: os_tree_pid_raw
int os_tree_pid_raw(void*);

// Extern C function: os_tree_kill_raw
int os_tree_kill_raw(void*);

// Extern C function: os_tree_free_raw
void os_tree_free_raw(void*);

// Extern C function: os_wait_raw
_tuple_int_string os_wait_raw(int);

// Extern C function: os_wait_any_raw
_tuple_int_int_string os_wait_any_raw(void*);

// Extern C function: os_wait_any_timeout_raw
_tuple_int_int_int_string os_wait_any_timeout_raw(void*, int);

// Extern C function: os_getenv
const char* os_getenv(const char*);

// Extern C function: io_setenv_raw
int io_setenv_raw(const char*, const char*);

// Extern C function: io_unsetenv_raw
int io_unsetenv_raw(const char*);

// Extern C function: os_which
const char* os_which(const char*);

// Extern C function: aether_args_count
int aether_args_count(void);

// Extern C function: aether_args_get
const char* aether_args_get(int);

// Extern C function: aether_argv0
const char* aether_argv0(void);

// Extern C function: aether_argv_raw
void* aether_argv_raw(void);

// Extern C function: aether_args_seal
void aether_args_seal(void);

// Extern C function: aether_args_sealed
int aether_args_sealed(void);

// Extern C function: os_execv
int os_execv(const char*, void*);

// Extern C function: string_concat
const char* string_concat(const char*, const char*);

// Extern C function: os_kill_raw
int os_kill_raw(int, int);

// Extern C function: os_wait_pid_timeout_raw
_tuple_int_int_string os_wait_pid_timeout_raw(int, int);

// Extern C function: os_run_supervised_raw
_tuple_int_string os_run_supervised_raw(const char*, void*, void*, int, int, int, int);

// Extern C function: aether_string_length_inline (@c_import, header owns the prototype)
// Extern C function: os_run_full_raw
_tuple_string_string_int_string os_run_full_raw(const char*, void*, void*, const char*, int);

// Extern C function: os_chdir_raw
int os_chdir_raw(const char*);

// Extern C function: os_getcwd_raw
const char* os_getcwd_raw(void);

// Extern C function: os_environ_raw
StringSeq* os_environ_raw(void);

// Extern C function: os_signal_watch_raw
_tuple_ptr_string os_signal_watch_raw(void*, int);

// Extern C function: os_signal_received_raw
int os_signal_received_raw(void*);

// Extern C function: os_signal_unwatch_raw
void os_signal_unwatch_raw(void*);

// Extern C function: os_executable_path_raw
_tuple_string_string os_executable_path_raw(const char*);

// Extern C function: os_now_utc_iso8601_raw
const char* os_now_utc_iso8601_raw(void);

// Extern C function: os_now_local_fill_raw
void os_now_local_fill_raw(void*);

// Extern C function: os_now_local_iso8601_raw
const char* os_now_local_iso8601_raw(void);

// Extern C function: malloc (libc-provided, declaration skipped)
// Extern C function: os_local_offset_raw
int os_local_offset_raw(int64_t);

// Extern C function: os_platform_raw
const char* os_platform_raw(void);

// Extern C function: os_arch_raw
const char* os_arch_raw(void);

// Extern C function: os_temp_dir_raw
const char* os_temp_dir_raw(void);

// Extern C function: os_cpu_count_raw
int os_cpu_count_raw(void);

// Extern C function: os_getpid_raw
int os_getpid_raw(void);

// Extern C function: os_user_id_raw
int os_user_id_raw(void);

// Extern C function: exit (libc-provided, declaration skipped)
// Extern C function: aether_process_resident
int64_t aether_process_resident(void);

// Extern C function: aether_process_private
int64_t aether_process_private(void);

// Extern C function: os_wall_seconds_raw
int64_t os_wall_seconds_raw(void);

// Extern C function: os_wall_micros_raw
int os_wall_micros_raw(void);

// Extern C function: os_now_monotonic_ms_raw
int64_t os_now_monotonic_ms_raw(void);

// Extern C function: os_now_monotonic_ns_raw
int64_t os_now_monotonic_ns_raw(void);

// Extern C function: os_now_unix_ms_raw
int64_t os_now_unix_ms_raw(void);

// Extern C function: string_new
const char* string_new(const char*);

// Extern C function: string_from_cstr
const char* string_from_cstr(const char*);

// Extern C function: string_from_literal
const char* string_from_literal(const char*);

// Extern C function: string_new_with_length
const char* string_new_with_length(void*, size_t);

// Extern C function: string_empty
const char* string_empty(void);

// Extern C function: string_retain
void string_retain(const char*);

// Extern C function: string_release
void string_release(const char*);

// Extern C function: string_free
void string_free(const char*);

// Extern C function: string_concat
const char* string_concat(const char*, const char*);

// Extern C function: string_concat_wrapped
const char* string_concat_wrapped(const char*, const char*);

// Extern C function: aether_string_length_inline (@c_import, header owns the prototype)
// Extern C function: aether_string_char_at_inline (@c_import, header owns the prototype)
// Extern C function: string_equals
int string_equals(const char*, const char*);

// Extern C function: string_compare
int string_compare(const char*, const char*);

// Extern C function: string_starts_with
int string_starts_with(const char*, const char*);

// Extern C function: string_ends_with
int string_ends_with(const char*, const char*);

// Extern C function: string_contains
int string_contains(const char*, const char*);

// Extern C function: string_index_of
int string_index_of(const char*, const char*);

// Extern C function: string_index_of_from
int string_index_of_from(const char*, const char*, int);

// Extern C function: string_replace
const char* string_replace(const char*, const char*, const char*);

// Extern C function: string_replace_all
const char* string_replace_all(const char*, const char*, const char*);

// Extern C function: string_substring
const char* string_substring(const char*, int, int);

// Extern C function: string_substring_n
const char* string_substring_n(const char*, int, int, int);

// Extern C function: string_length_n
int string_length_n(const char*, int);

// Extern C function: string_char_at_n
int string_char_at_n(const char*, int, int);

// Extern C function: string_index_of_from_n
int string_index_of_from_n(const char*, int, const char*, int);

// Extern C function: string_from_char
const char* string_from_char(int);

// Extern C function: string_to_upper
const char* string_to_upper(const char*);

// Extern C function: string_to_lower
const char* string_to_lower(const char*);

// Extern C function: string_trim
const char* string_trim(const char*);

// Extern C function: string_split
void* string_split(const char*, const char*);

// Extern C function: string_array_size
int string_array_size(void*);

// Extern C function: string_array_get
const char* string_array_get(void*, int);

// Extern C function: string_array_free
void string_array_free(void*);

// Extern C function: string_split_to_seq
StringSeq* string_split_to_seq(const char*, const char*);

// Extern C function: string_join
const char* string_join(StringSeq*, const char*);

// Extern C function: string_seq_empty
StringSeq* string_seq_empty(void);

// Extern C function: string_seq_cons_adopt
StringSeq* string_seq_cons_adopt(const char*, StringSeq*);

// Extern C function: string_seq_head
const char* string_seq_head(StringSeq*);

// Extern C function: string_seq_tail
StringSeq* string_seq_tail(StringSeq*);

// Extern C function: string_seq_is_empty
int string_seq_is_empty(StringSeq*);

// Extern C function: string_seq_length
int string_seq_length(StringSeq*);

// Extern C function: string_seq_retain
StringSeq* string_seq_retain(StringSeq*);

// Extern C function: string_seq_free
void string_seq_free(StringSeq*);

// Extern C function: string_seq_from_array
StringSeq* string_seq_from_array(void*, int);

// Extern C function: string_seq_to_array
void* string_seq_to_array(StringSeq*);

// Extern C function: string_seq_reverse
StringSeq* string_seq_reverse(StringSeq*);

// Extern C function: string_seq_concat
StringSeq* string_seq_concat(StringSeq*, StringSeq*);

// Extern C function: string_seq_join
const char* string_seq_join(StringSeq*, const char*);

// Extern C function: string_seq_take
StringSeq* string_seq_take(StringSeq*, int);

// Extern C function: string_seq_drop
StringSeq* string_seq_drop(StringSeq*, int);

// Extern C function: string_seq_each
void string_seq_each(StringSeq*, void*);

// Extern C function: string_seq_map
StringSeq* string_seq_map(StringSeq*, void*);

// Extern C function: string_seq_filter
StringSeq* string_seq_filter(StringSeq*, void*);

// Extern C function: string_seq_reduce
void* string_seq_reduce(StringSeq*, void*, void*);

// Extern C function: string_seq_zip_each
void string_seq_zip_each(StringSeq*, StringSeq*, void*);

// Extern C function: string_to_cstr
const char* string_to_cstr(const char*);

// Extern C function: string_from_int
const char* string_from_int(int);

// Extern C function: string_from_long
const char* string_from_long(int64_t);

// Extern C function: string_from_float
const char* string_from_float(double);

// Extern C function: string_from_double
const char* string_from_double(double);

// Extern C function: string_from_int_radix
const char* string_from_int_radix(int64_t, int);

// Extern C function: string_pad_start
const char* string_pad_start(const char*, int, int);

// Extern C function: string_pad_end
const char* string_pad_end(const char*, int, int);

// Extern C function: string_to_int_raw
int string_to_int_raw(const char*, void*);

// Extern C function: string_to_long_raw
int string_to_long_raw(const char*, void*);

// Extern C function: string_to_float_raw
int string_to_float_raw(const char*, void*);

// Extern C function: string_to_f32_raw
int string_to_f32_raw(const char*, void*);

// Extern C function: string_to_double_raw
int string_to_double_raw(const char*, void*);

// Extern C function: string_to_int_radix_raw
int string_to_int_radix_raw(const char*, int, void*);

// Extern C function: string_try_int
int string_try_int(const char*);

// Extern C function: string_get_int
int string_get_int(const char*);

// Extern C function: string_try_long
int string_try_long(const char*);

// Extern C function: string_get_long
int64_t string_get_long(const char*);

// Extern C function: string_try_float
int string_try_float(const char*);

// Extern C function: string_get_float
double string_get_float(const char*);

// Extern C function: string_try_f32
int string_try_f32(const char*);

// Extern C function: string_get_f32
float string_get_f32(const char*);

// Extern C function: string_try_double
int string_try_double(const char*);

// Extern C function: string_get_double
double string_get_double(const char*);

// Extern C function: string_try_int_radix
int string_try_int_radix(const char*, int);

// Extern C function: string_get_int_radix
int64_t string_get_int_radix(const char*, int);

// Extern C function: string_format_list
const char* string_format_list(const char*, void*);

// Extern C function: string_glob_match_raw
int string_glob_match_raw(const char*, const char*, int);

// Extern C function: aether_string_raw_ptr
void* aether_string_raw_ptr(void*);

// Extern C function: aether_string_keep
void* aether_string_keep(const char*);

// Extern C function: aether_string_release_kept
void aether_string_release_kept(void*);

// Extern C function: aether_string_is_string
int aether_string_is_string(void*);

// Extern C function: file_open_raw
void* file_open_raw(const char*, const char*);

// Extern C function: file_close_raw
int file_close_raw(void*);

// Extern C function: file_read_all_raw
const char* file_read_all_raw(void*);

// Extern C function: file_write_raw
int file_write_raw(void*, const char*, int);

// Extern C function: file_exists
int file_exists(const char*);

// Extern C function: fs_path_exists
int fs_path_exists(const char*);

// Extern C function: file_delete_raw
int file_delete_raw(const char*);

// Extern C function: file_size_raw
int64_t file_size_raw(const char*);

// Extern C function: file_mtime
int64_t file_mtime(const char*);

// Extern C function: file_mtime_raw
int64_t file_mtime_raw(const char*);

// Extern C function: dir_exists
int dir_exists(const char*);

// Extern C function: dir_create_raw
int dir_create_raw(const char*);

// Extern C function: dir_create_mode_raw
_tuple_int_int_string dir_create_mode_raw(const char*, int);

// Extern C function: dir_delete_raw
int dir_delete_raw(const char*);

// Extern C function: dir_list_raw
void* dir_list_raw(const char*);

// Extern C function: dir_list_error
const char* dir_list_error(const char*);

// Extern C function: fs_mkdir_p_raw
int fs_mkdir_p_raw(const char*);

// Extern C function: fs_symlink_raw
int fs_symlink_raw(const char*, const char*);

// Extern C function: fs_hard_link_raw
int fs_hard_link_raw(const char*, const char*);

// Extern C function: fs_readlink_raw
const char* fs_readlink_raw(const char*);

// Extern C function: fs_make_temp_dir_raw
const char* fs_make_temp_dir_raw(const char*, const char*);

// Extern C function: fs_make_temp_file_raw
const char* fs_make_temp_file_raw(const char*, const char*);

// Extern C function: fs_is_symlink
int fs_is_symlink(const char*);

// Extern C function: fs_is_socket
int fs_is_socket(const char*);

// Extern C function: fs_unlink_raw
_tuple_int_int_string fs_unlink_raw(const char*);

// Extern C function: fs_write_binary_raw
int fs_write_binary_raw(const char*, void*, int);

// Extern C function: fs_write_atomic_raw
int fs_write_atomic_raw(const char*, void*, int);

// Extern C function: fs_rename_raw
int fs_rename_raw(const char*, const char*);

// Extern C function: fs_last_os_error
int fs_last_os_error(void);

// Extern C function: fs_error_message
const char* fs_error_message(const char*, const char*);

// Extern C function: fs_try_stat
int fs_try_stat(const char*);

// Extern C function: fs_get_stat_kind
int fs_get_stat_kind(void);

// Extern C function: fs_get_stat_size
int64_t fs_get_stat_size(void);

// Extern C function: fs_get_stat_mtime
int64_t fs_get_stat_mtime(void);

// Extern C function: fs_try_statvfs
int fs_try_statvfs(const char*);

// Extern C function: fs_get_statvfs_total
int64_t fs_get_statvfs_total(void);

// Extern C function: fs_get_statvfs_free
int64_t fs_get_statvfs_free(void);

// Extern C function: fs_get_statvfs_avail
int64_t fs_get_statvfs_avail(void);

// Extern C function: fs_try_mounts
int fs_try_mounts(void);

// Extern C function: fs_get_mount_count
int fs_get_mount_count(void);

// Extern C function: fs_get_mount_source
const char* fs_get_mount_source(int);

// Extern C function: fs_get_mount_point
const char* fs_get_mount_point(int);

// Extern C function: fs_get_mount_fstype
const char* fs_get_mount_fstype(int);

// Extern C function: fs_get_mount_options
const char* fs_get_mount_options(int);

// Extern C function: fs_release_mounts
void fs_release_mounts(void);

// Extern C function: fs_try_block_info
int fs_try_block_info(const char*);

// Extern C function: fs_get_block_size_bytes
int64_t fs_get_block_size_bytes(void);

// Extern C function: fs_get_block_removable
int fs_get_block_removable(void);

// Extern C function: fs_get_block_transport
const char* fs_get_block_transport(void);

// Extern C function: fs_try_read_binary
int fs_try_read_binary(const char*);

// Extern C function: fs_get_read_binary
void* fs_get_read_binary(void);

// Extern C function: fs_get_read_binary_length
int fs_get_read_binary_length(void);

// Extern C function: fs_release_read_binary
void fs_release_read_binary(void);

// Extern C function: fs_read_binary_tuple
_tuple_string_int_string fs_read_binary_tuple(const char*);

// Extern C function: fs_copy_raw
_tuple_int_int_string fs_copy_raw(const char*, const char*);

// Extern C function: fs_move_raw
_tuple_int_int_string fs_move_raw(const char*, const char*);

// Extern C function: fs_realpath_raw
_tuple_string_int_string fs_realpath_raw(const char*);

// Extern C function: fs_chmod_raw
_tuple_int_int_string fs_chmod_raw(const char*, int);

// Extern C function: fs_getxattr_raw
_tuple_string_int_string fs_getxattr_raw(const char*, const char*);

// Extern C function: fs_setxattr_raw
_tuple_int_int_string fs_setxattr_raw(const char*, const char*, void*, int);

// Extern C function: fs_removexattr_raw
_tuple_int_int_string fs_removexattr_raw(const char*, const char*);

// Extern C function: fs_listxattr_raw
_tuple_ptr_int_string fs_listxattr_raw(const char*);

// Extern C function: dir_list_count
int dir_list_count(void*);

// Extern C function: dir_list_get
const char* dir_list_get(void*, int);

// Extern C function: dir_list_kind
int dir_list_kind(void*, int);

// Extern C function: dir_list_free
void dir_list_free(void*);

// Extern C function: path_join
const char* path_join(const char*, const char*);

// Extern C function: path_dirname
const char* path_dirname(const char*);

// Extern C function: path_basename
const char* path_basename(const char*);

// Extern C function: path_extension
const char* path_extension(const char*);

// Extern C function: path_is_absolute
int path_is_absolute(const char*);

// Extern C function: path_clean
const char* path_clean(const char*);

// Extern C function: path_is_within_base
int path_is_within_base(const char*, const char*);

// Extern C function: path_rel
const char* path_rel(const char*, const char*);

// Extern C function: path_separator
const char* path_separator(void);

// Extern C function: path_list_separator
const char* path_list_separator(void);

// Extern C function: fs_pwrite_raw
int64_t fs_pwrite_raw(void*, void*, int, int64_t);

// Extern C function: fs_pread_raw
int fs_pread_raw(void*, int, int64_t);

// Extern C function: fs_pread_into_raw
int fs_pread_into_raw(void*, void*, int, int64_t);

// Extern C function: fs_get_pread
void* fs_get_pread(void);

// Extern C function: fs_get_pread_length
int fs_get_pread_length(void);

// Extern C function: fs_release_pread
void fs_release_pread(void);

// Extern C function: fs_ftruncate_raw
const char* fs_ftruncate_raw(void*, int64_t);

// Extern C function: fs_fsync_raw
const char* fs_fsync_raw(void*);

// Extern C function: file_fd_raw
int file_fd_raw(void*);

// Extern C function: fs_glob_raw
void* fs_glob_raw(const char*);

// Extern C function: fs_glob_multi_raw
void* fs_glob_multi_raw(void*);

// Extern C function: fs_walk_raw
int fs_walk_raw(const char*, void*);

// Extern C function: fs_watch_open_raw
void* fs_watch_open_raw(const char*);

// Extern C function: fs_watch_wait
int fs_watch_wait(void*, int);

// Extern C function: fs_watch_close
void fs_watch_close(void*);

// Extern C function: string_concat
const char* string_concat(const char*, const char*);

// Extern C function: aether_string_length_inline (@c_import, header owns the prototype)
// Extern C function: aether_string_raw_ptr
void* aether_string_raw_ptr(void*);

// Extern C function: aether_string_char_at_inline (@c_import, header owns the prototype)
// Extern C function: string_substring
const char* string_substring(const char*, int, int);

// Extern C function: string_new_with_length
const char* string_new_with_length(void*, size_t);

// Extern C function: os_temp_dir_raw
const char* os_temp_dir_raw(void);

// Extern C function: fs_stat_fill_raw
_tuple_int_int_string fs_stat_fill_raw(const char*, int, void*);

// Extern C function: fs_lock_open_raw
_tuple_int_int_string fs_lock_open_raw(const char*);

// Extern C function: fs_try_lock_raw
_tuple_int_int_string fs_try_lock_raw(int, int);

// Extern C function: fs_unlock_raw
_tuple_int_int_string fs_unlock_raw(int);

// Extern C function: fs_create_exclusive_raw
_tuple_int_int_string fs_create_exclusive_raw(const char*, int);

// Extern C function: fs_fchmod_raw
_tuple_int_int_string fs_fchmod_raw(int, int);

// Extern C function: fs_fd_fsync_raw
_tuple_int_int_string fs_fd_fsync_raw(int);

// Extern C function: fs_fd_truncate_raw
_tuple_int_int_string fs_fd_truncate_raw(int, int64_t);

// Extern C function: fs_fd_size_raw
_tuple_int64_t_int_string fs_fd_size_raw(int);

// Extern C function: fs_fd_pwrite_raw
_tuple_int_int_string fs_fd_pwrite_raw(int, void*, int, int64_t);

// Extern C function: fs_stat_new_raw
void* fs_stat_new_raw(void);

// Extern C function: fs_stat_free_raw
void fs_stat_free_raw(void*);

// Extern C function: list_new
void* list_new(void);

// Extern C function: list_new_in
void* list_new_in(void*);

// Extern C function: list_add_raw
int list_add_raw(void*, void*);

// Extern C function: list_add
const char* list_add(void*, void*);

// Extern C function: list_add_string_owned
int list_add_string_owned(void*, void*);

// Extern C function: list_get_raw
void* list_get_raw(void*, int);

// Extern C function: list_set
void list_set(void*, int, void*);

// Extern C function: list_size
int list_size(void*);

// Extern C function: list_remove
void list_remove(void*, int);

// Extern C function: list_clear
void list_clear(void*);

// Extern C function: list_free
void list_free(void*);

// Extern C function: aether_string_is_string
int aether_string_is_string(void*);

// Extern C function: aether_string_length_inline (@c_import, header owns the prototype)
// Extern C function: aether_string_length_inline (@c_import, header owns the prototype)
// Extern C function: aether_string_char_at_inline (@c_import, header owns the prototype)
// Extern C function: string_seq_cons_adopt
StringSeq* string_seq_cons_adopt(const char*, StringSeq*);

// Extern C function: aether_strbuilder_new
void* aether_strbuilder_new(int);

// Extern C function: aether_strbuilder_append
int aether_strbuilder_append(void*, const char*);

// Extern C function: aether_strbuilder_append_string_n
int aether_strbuilder_append_string_n(void*, const char*, int);

// Extern C function: aether_strbuilder_append_bytes
int aether_strbuilder_append_bytes(void*, void*, int);

// Extern C function: aether_strbuilder_append_byte
int aether_strbuilder_append_byte(void*, int);

// Extern C function: aether_strbuilder_append_int
int aether_strbuilder_append_int(void*, int);

// Extern C function: aether_strbuilder_append_long
int aether_strbuilder_append_long(void*, int64_t);

// Extern C function: aether_strbuilder_append_hex
int aether_strbuilder_append_hex(void*, int64_t, int);

// Extern C function: aether_strbuilder_append_codepoint
int aether_strbuilder_append_codepoint(void*, int);

// Extern C function: aether_strbuilder_length
int aether_strbuilder_length(void*);

// Extern C function: aether_strbuilder_capacity
int aether_strbuilder_capacity(void*);

// Extern C function: aether_strbuilder_reserve
int aether_strbuilder_reserve(void*, int);

// Extern C function: aether_strbuilder_truncate
int aether_strbuilder_truncate(void*, int);

// Extern C function: aether_strbuilder_clear
int aether_strbuilder_clear(void*);

// Extern C function: aether_strbuilder_finish
const char* aether_strbuilder_finish(void*);

// Extern C function: aether_strbuilder_finish_with_length
_tuple_ptr_int aether_strbuilder_finish_with_length(void*);

// Extern C function: aether_strbuilder_free
void aether_strbuilder_free(void*);

// Extern C function: aether_strbuilder_append_format
int aether_strbuilder_append_format(void*, const char*, ...);

// Extern C function: aether_string_length_inline (@c_import, header owns the prototype)
// Extern C function: aether_string_char_at_inline (@c_import, header owns the prototype)
// Extern C function: aether_strbuilder_append_format
int aether_strbuilder_append_format(void*, const char*, ...);


typedef struct { void* to; const void* from; size_t size; } _AeBack;
static void _ae_write_back(const void* _ae_p) {
    for (const _AeBack* b = (const _AeBack*)_ae_p; b->to; b++) memcpy(b->to, b->from, b->size);
}
static void _ae_defer_0(const void* _ae_p);
static void _ae_defer_1(const void* _ae_p);
static void _ae_defer_2(const void* _ae_p);
static void _ae_defer_3(const void* _ae_p);
// Import: std.mutation
// Import: std.os
// Import: std.string
// Import: std.fs
// Import: std.list
#line 67 "std/mutation/module.ae"
static inline AETHER_MAYBE_UNUSED const char* mutation__ae_bin(void) {
    const char* b = NULL;
    aether_unwind_track_str_place((const void*)&b, NULL);
#line 68 "std/mutation/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(os_getenv("AE_BIN"))); const char* _ae_tmp_old = b; b = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 69 "std/mutation/module.ae"
if (b == NULL) {
        {
            {
                const char* _ae_builder_ret = ((const char*)&_ae_slit_089c3f07b5458feb);
#line 69 "std/mutation/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&b); aether_heap_str_free(b); b = NULL;
#line 69 "std/mutation/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 70 "std/mutation/module.ae"
if (string_equals(b, ((const char*)&_ae_slit_cbf29ce484222325)) == 1) {
        {
            {
                const char* _ae_builder_ret = ((const char*)&_ae_slit_089c3f07b5458feb);
#line 70 "std/mutation/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&b); aether_heap_str_free(b); b = NULL;
#line 70 "std/mutation/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 71 "std/mutation/module.ae"
    {
        const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(b), 0);
#line 71 "std/mutation/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&b); aether_heap_str_free(b); b = NULL;
#line 71 "std/mutation/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&b); aether_heap_str_free(b); b = NULL;
}

#line 99 "std/mutation/module.ae"
static inline AETHER_MAYBE_UNUSED const char* mutation__probe_binary(const char* bin) {
    const char* exe = NULL;
    aether_unwind_track_str_place((const void*)&exe, NULL);
#line 100 "std/mutation/module.ae"
if (fs_exists(bin) == 1) {
        {
            {
                const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(bin), 0);
#line 100 "std/mutation/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&exe); aether_heap_str_free(exe); exe = NULL;
#line 100 "std/mutation/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 101 "std/mutation/module.ae"
{ const char* _ae_new = (const char*)(_aether_interp("%s.exe", (const void*)(bin))); const char* _ae_tmp_old = exe; exe = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 102 "std/mutation/module.ae"
if (fs_exists(exe) == 1) {
        {
            {
                const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(exe), 0);
#line 102 "std/mutation/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&exe); aether_heap_str_free(exe); exe = NULL;
#line 102 "std/mutation/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 103 "std/mutation/module.ae"
    {
        const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 103 "std/mutation/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&exe); aether_heap_str_free(exe); exe = NULL;
#line 103 "std/mutation/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&exe); aether_heap_str_free(exe); exe = NULL;
}

#line 106 "std/mutation/module.ae"
static inline AETHER_MAYBE_UNUSED void mutation__remove_if_present(const char* path) {
#line 107 "std/mutation/module.ae"
if (fs_exists(path) == 1) {
        {
            aether_heap_str_free((void*)(fs_delete(path)));
        }
    }
}

#line 115 "std/mutation/module.ae"
static inline AETHER_MAYBE_UNUSED void mutation__restore_env(const char* name, const char* previous) {
#line 116 "std/mutation/module.ae"
    const char* _ = NULL; (void)_;
if (previous == NULL) {
        {
#line 117 "std/mutation/module.ae"
            aether_heap_str_free((void*)(os_unsetenv(name)));
        }
#line 118 "std/mutation/module.ae"
    } else {
        {
#line 119 "std/mutation/module.ae"
            aether_heap_str_free((void*)(os_setenv(name, previous)));
        }
    }
}

#line 123 "std/mutation/module.ae"
static AETHER_MAYBE_UNUSED int mutation__oracle(const char* test_path, const char* incl, const char* bin) {
    const char* ae = NULL;
    const char* cache = NULL;
    const char* saved_cache = NULL;
    const char* saved_lib = NULL;
    const char* chk_out = NULL;
    const char* chk_err = NULL;
    const char* _chk_e = NULL;
    const char* _bo = NULL;
    const char* _be = NULL;
    const char* _bee = NULL;
    const char* probe = NULL;
    const char* rpt = NULL;
    const char* saved_fmt = NULL;
    const char* saved_rpt = NULL;
    const char* _ro = NULL;
    const char* _re = NULL;
    const char* run_err = NULL;
    const char* report = NULL;
    const char* _rerr = NULL;
    aether_unwind_track_str_place((const void*)&ae, NULL);
    aether_unwind_track_str_place((const void*)&cache, NULL);
    aether_unwind_track_str_place((const void*)&saved_cache, NULL);
    aether_unwind_track_str_place((const void*)&saved_lib, NULL);
    aether_unwind_track_str_place((const void*)&chk_out, NULL);
    aether_unwind_track_str_place((const void*)&chk_err, NULL);
    aether_unwind_track_str_place((const void*)&_chk_e, NULL);
    aether_unwind_track_str_place((const void*)&_bo, NULL);
    aether_unwind_track_str_place((const void*)&_be, NULL);
    aether_unwind_track_str_place((const void*)&_bee, NULL);
    aether_unwind_track_str_place((const void*)&probe, NULL);
    aether_unwind_track_str_place((const void*)&rpt, NULL);
    aether_unwind_track_str_place((const void*)&saved_fmt, NULL);
    aether_unwind_track_str_place((const void*)&saved_rpt, NULL);
    aether_unwind_track_str_place((const void*)&_ro, NULL);
    aether_unwind_track_str_place((const void*)&_re, NULL);
    aether_unwind_track_str_place((const void*)&run_err, NULL);
    aether_unwind_track_str_place((const void*)&report, NULL);
    aether_unwind_track_str_place((const void*)&_rerr, NULL);
#line 124 "std/mutation/module.ae"
{ const char* _ae_new = (const char*)(mutation__ae_bin()); const char* _ae_tmp_old = ae; ae = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 125 "std/mutation/module.ae"
{ const char* _ae_new = (const char*)(_aether_interp("%s.cache", (const void*)(bin))); const char* _ae_tmp_old = cache; cache = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 133 "std/mutation/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(os_getenv("AETHER_CACHE_DIR"))); const char* _ae_tmp_old = saved_cache; saved_cache = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 134 "std/mutation/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(os_getenv("AETHER_LIB_DIR"))); const char* _ae_tmp_old = saved_lib; saved_lib = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 135 "std/mutation/module.ae"
    aether_heap_str_free((void*)(os_setenv(((const char*)&_ae_slit_aea61ffa11aab221), cache)));
#line 136 "std/mutation/module.ae"
    aether_heap_str_free((void*)(os_setenv(((const char*)&_ae_slit_6274b9572c05f3d4), incl)));
#line 144 "std/mutation/module.ae"
void* chk_argv = list_new();
#line 145 "std/mutation/module.ae"
list_add((void*)(chk_argv), (void*)((const char*)&_ae_slit_830cf17637260a67));
void* _ae_cc0; void* _ae_cv1; 
#line 146 "std/mutation/module.ae"
(_ae_cc0 = (void*)(chk_argv), _ae_cv1 = (void*)aether_uniform_heap_str((const char*)(test_path), 0), _aether_list_add_adopted(_ae_cc0, _ae_cv1));
#line 147 "std/mutation/module.ae"
    _tuple_string_string_int_string _ae_tup0 = os_run_full(ae, chk_argv, NULL, ((const char*)&_ae_slit_cbf29ce484222325));
    { const char* _ae_tmp_old = chk_out; chk_out = _ae_tup0._0; aether_heap_str_free(_ae_tmp_old); }
    { const char* _ae_tmp_old = chk_err; chk_err = _ae_tup0._1; aether_heap_str_free(_ae_tmp_old); }
    int _chk_rc = _ae_tup0._2; (void)_chk_rc;
    { const char* _ae_tmp_old = _chk_e; _chk_e = _ae_tup0._3; aether_heap_str_free(_ae_tmp_old); }
#line 148 "std/mutation/module.ae"
list_free(chk_argv);
#line 149 "std/mutation/module.ae"
if ((string_contains(chk_out, ((const char*)&_ae_slit_c7f6384f39728b1e)) == 1) || (string_contains(chk_err, ((const char*)&_ae_slit_c7f6384f39728b1e)) == 1)) {
        {
#line 150 "std/mutation/module.ae"
mutation__restore_env(((const char*)&_ae_slit_aea61ffa11aab221), saved_cache);
#line 151 "std/mutation/module.ae"
mutation__restore_env(((const char*)&_ae_slit_6274b9572c05f3d4), saved_lib);
#line 152 "std/mutation/module.ae"
            {
                int _ae_builder_ret = ae_const_mutation_NOCOMPILE;
#line 152 "std/mutation/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&_rerr); aether_heap_str_free(_rerr); _rerr = NULL;
                /* deferred */ aether_unwind_forget((const void*)&report); aether_heap_str_free(report); report = NULL;
                /* deferred */ aether_unwind_forget((const void*)&run_err); aether_heap_str_free(run_err); run_err = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_re); aether_heap_str_free(_re); _re = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_ro); aether_heap_str_free(_ro); _ro = NULL;
                /* deferred */ aether_unwind_forget((const void*)&saved_rpt); aether_heap_str_free(saved_rpt); saved_rpt = NULL;
                /* deferred */ aether_unwind_forget((const void*)&saved_fmt); aether_heap_str_free(saved_fmt); saved_fmt = NULL;
                /* deferred */ aether_unwind_forget((const void*)&rpt); aether_heap_str_free(rpt); rpt = NULL;
                /* deferred */ aether_unwind_forget((const void*)&probe); aether_heap_str_free(probe); probe = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_bee); aether_heap_str_free(_bee); _bee = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_be); aether_heap_str_free(_be); _be = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_bo); aether_heap_str_free(_bo); _bo = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_chk_e); aether_heap_str_free(_chk_e); _chk_e = NULL;
                /* deferred */ aether_unwind_forget((const void*)&chk_err); aether_heap_str_free(chk_err); chk_err = NULL;
                /* deferred */ aether_unwind_forget((const void*)&chk_out); aether_heap_str_free(chk_out); chk_out = NULL;
                /* deferred */ aether_unwind_forget((const void*)&saved_lib); aether_heap_str_free(saved_lib); saved_lib = NULL;
                /* deferred */ aether_unwind_forget((const void*)&saved_cache); aether_heap_str_free(saved_cache); saved_cache = NULL;
                /* deferred */ aether_unwind_forget((const void*)&cache); aether_heap_str_free(cache); cache = NULL;
                /* deferred */ aether_unwind_forget((const void*)&ae); aether_heap_str_free(ae); ae = NULL;
#line 152 "std/mutation/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 157 "std/mutation/module.ae"
mutation__remove_if_present(bin);
char* _ae_ad_0; int _ae_ad_0_j; 
#line 158 "std/mutation/module.ae"
(_ae_ad_0 = (char*)(_aether_interp("%s.exe", (const void*)(bin))), _ae_ad_0_j = aether_unwind_track_str_place((const void*)&_ae_ad_0, NULL), mutation__remove_if_present(_ae_ad_0), aether_unwind_forget_tok(_ae_ad_0_j, (const void*)&_ae_ad_0), aether_heap_str_free(_ae_ad_0));
#line 159 "std/mutation/module.ae"
void* bld_argv = list_new();
#line 160 "std/mutation/module.ae"
list_add((void*)(bld_argv), (void*)((const char*)&_ae_slit_802517e298c70b03));
void* _ae_cc2; void* _ae_cv3; 
#line 161 "std/mutation/module.ae"
(_ae_cc2 = (void*)(bld_argv), _ae_cv3 = (void*)aether_uniform_heap_str((const char*)(test_path), 0), _aether_list_add_adopted(_ae_cc2, _ae_cv3));
#line 162 "std/mutation/module.ae"
list_add((void*)(bld_argv), (void*)((const char*)&_ae_slit_07d05907b49855b5));
void* _ae_cc4; void* _ae_cv5; 
#line 163 "std/mutation/module.ae"
(_ae_cc4 = (void*)(bld_argv), _ae_cv5 = (void*)aether_uniform_heap_str((const char*)(bin), 0), _aether_list_add_adopted(_ae_cc4, _ae_cv5));
#line 164 "std/mutation/module.ae"
    _tuple_string_string_int_string _ae_tup1 = os_run_full(ae, bld_argv, NULL, ((const char*)&_ae_slit_cbf29ce484222325));
    { const char* _ae_tmp_old = _bo; _bo = _ae_tup1._0; aether_heap_str_free(_ae_tmp_old); }
    { const char* _ae_tmp_old = _be; _be = _ae_tup1._1; aether_heap_str_free(_ae_tmp_old); }
    int _brc = _ae_tup1._2; (void)_brc;
    { const char* _ae_tmp_old = _bee; _bee = _ae_tup1._3; aether_heap_str_free(_ae_tmp_old); }
#line 165 "std/mutation/module.ae"
list_free(bld_argv);
#line 166 "std/mutation/module.ae"
mutation__restore_env(((const char*)&_ae_slit_aea61ffa11aab221), saved_cache);
#line 167 "std/mutation/module.ae"
mutation__restore_env(((const char*)&_ae_slit_6274b9572c05f3d4), saved_lib);
#line 168 "std/mutation/module.ae"
{ const char* _ae_new = (const char*)(mutation__probe_binary(bin)); const char* _ae_tmp_old = probe; probe = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 169 "std/mutation/module.ae"
if (string_equals(probe, ((const char*)&_ae_slit_cbf29ce484222325)) == 1) {
        {
#line 170 "std/mutation/module.ae"
            {
                int _ae_builder_ret = ae_const_mutation_NOCOMPILE;
#line 170 "std/mutation/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&_rerr); aether_heap_str_free(_rerr); _rerr = NULL;
                /* deferred */ aether_unwind_forget((const void*)&report); aether_heap_str_free(report); report = NULL;
                /* deferred */ aether_unwind_forget((const void*)&run_err); aether_heap_str_free(run_err); run_err = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_re); aether_heap_str_free(_re); _re = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_ro); aether_heap_str_free(_ro); _ro = NULL;
                /* deferred */ aether_unwind_forget((const void*)&saved_rpt); aether_heap_str_free(saved_rpt); saved_rpt = NULL;
                /* deferred */ aether_unwind_forget((const void*)&saved_fmt); aether_heap_str_free(saved_fmt); saved_fmt = NULL;
                /* deferred */ aether_unwind_forget((const void*)&rpt); aether_heap_str_free(rpt); rpt = NULL;
                /* deferred */ aether_unwind_forget((const void*)&probe); aether_heap_str_free(probe); probe = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_bee); aether_heap_str_free(_bee); _bee = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_be); aether_heap_str_free(_be); _be = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_bo); aether_heap_str_free(_bo); _bo = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_chk_e); aether_heap_str_free(_chk_e); _chk_e = NULL;
                /* deferred */ aether_unwind_forget((const void*)&chk_err); aether_heap_str_free(chk_err); chk_err = NULL;
                /* deferred */ aether_unwind_forget((const void*)&chk_out); aether_heap_str_free(chk_out); chk_out = NULL;
                /* deferred */ aether_unwind_forget((const void*)&saved_lib); aether_heap_str_free(saved_lib); saved_lib = NULL;
                /* deferred */ aether_unwind_forget((const void*)&saved_cache); aether_heap_str_free(saved_cache); saved_cache = NULL;
                /* deferred */ aether_unwind_forget((const void*)&cache); aether_heap_str_free(cache); cache = NULL;
                /* deferred */ aether_unwind_forget((const void*)&ae); aether_heap_str_free(ae); ae = NULL;
#line 170 "std/mutation/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 179 "std/mutation/module.ae"
{ const char* _ae_new = (const char*)(_aether_interp("%s.report", (const void*)(bin))); const char* _ae_tmp_old = rpt; rpt = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 180 "std/mutation/module.ae"
mutation__remove_if_present(rpt);
#line 181 "std/mutation/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(os_getenv("AE_SPEC_FORMAT"))); const char* _ae_tmp_old = saved_fmt; saved_fmt = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 182 "std/mutation/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(os_getenv("AE_SPEC_REPORT"))); const char* _ae_tmp_old = saved_rpt; saved_rpt = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 183 "std/mutation/module.ae"
    aether_heap_str_free((void*)(os_setenv(((const char*)&_ae_slit_b909423de85e9493), ((const char*)&_ae_slit_d00dee394164836a))));
#line 184 "std/mutation/module.ae"
    aether_heap_str_free((void*)(os_setenv(((const char*)&_ae_slit_3fe10a01412fdb2a), rpt)));
#line 185 "std/mutation/module.ae"
void* run_argv = list_new();
#line 186 "std/mutation/module.ae"
    _tuple_string_string_int_string _ae_tup2 = os_run_full(probe, run_argv, NULL, ((const char*)&_ae_slit_cbf29ce484222325));
    { const char* _ae_tmp_old = _ro; _ro = _ae_tup2._0; aether_heap_str_free(_ae_tmp_old); }
    { const char* _ae_tmp_old = _re; _re = _ae_tup2._1; aether_heap_str_free(_ae_tmp_old); }
    int _rrc = _ae_tup2._2; (void)_rrc;
    { const char* _ae_tmp_old = run_err; run_err = _ae_tup2._3; aether_heap_str_free(_ae_tmp_old); }
#line 187 "std/mutation/module.ae"
list_free(run_argv);
#line 188 "std/mutation/module.ae"
mutation__restore_env(((const char*)&_ae_slit_b909423de85e9493), saved_fmt);
#line 189 "std/mutation/module.ae"
mutation__restore_env(((const char*)&_ae_slit_3fe10a01412fdb2a), saved_rpt);
#line 190 "std/mutation/module.ae"
if (string_equals(run_err, ((const char*)&_ae_slit_cbf29ce484222325)) == 0) {
        {
#line 205 "std/mutation/module.ae"
_aether_interp_print("  (could not run the test: %s)\n", (const void*)(run_err));
#line 206 "std/mutation/module.ae"
            {
                int _ae_builder_ret = ae_const_mutation_SURVIVED;
#line 206 "std/mutation/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&_rerr); aether_heap_str_free(_rerr); _rerr = NULL;
                /* deferred */ aether_unwind_forget((const void*)&report); aether_heap_str_free(report); report = NULL;
                /* deferred */ aether_unwind_forget((const void*)&run_err); aether_heap_str_free(run_err); run_err = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_re); aether_heap_str_free(_re); _re = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_ro); aether_heap_str_free(_ro); _ro = NULL;
                /* deferred */ aether_unwind_forget((const void*)&saved_rpt); aether_heap_str_free(saved_rpt); saved_rpt = NULL;
                /* deferred */ aether_unwind_forget((const void*)&saved_fmt); aether_heap_str_free(saved_fmt); saved_fmt = NULL;
                /* deferred */ aether_unwind_forget((const void*)&rpt); aether_heap_str_free(rpt); rpt = NULL;
                /* deferred */ aether_unwind_forget((const void*)&probe); aether_heap_str_free(probe); probe = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_bee); aether_heap_str_free(_bee); _bee = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_be); aether_heap_str_free(_be); _be = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_bo); aether_heap_str_free(_bo); _bo = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_chk_e); aether_heap_str_free(_chk_e); _chk_e = NULL;
                /* deferred */ aether_unwind_forget((const void*)&chk_err); aether_heap_str_free(chk_err); chk_err = NULL;
                /* deferred */ aether_unwind_forget((const void*)&chk_out); aether_heap_str_free(chk_out); chk_out = NULL;
                /* deferred */ aether_unwind_forget((const void*)&saved_lib); aether_heap_str_free(saved_lib); saved_lib = NULL;
                /* deferred */ aether_unwind_forget((const void*)&saved_cache); aether_heap_str_free(saved_cache); saved_cache = NULL;
                /* deferred */ aether_unwind_forget((const void*)&cache); aether_heap_str_free(cache); cache = NULL;
                /* deferred */ aether_unwind_forget((const void*)&ae); aether_heap_str_free(ae); ae = NULL;
#line 206 "std/mutation/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 208 "std/mutation/module.ae"
    _tuple_string_string _ae_tup3 = fs_read(rpt);
    { const char* _ae_tmp_old = report; report = _ae_tup3._0; aether_heap_str_free(_ae_tmp_old); }
    { const char* _ae_tmp_old = _rerr; _rerr = _ae_tup3._1; aether_heap_str_free(_ae_tmp_old); }
#line 209 "std/mutation/module.ae"
mutation__remove_if_present(rpt);
#line 210 "std/mutation/module.ae"
int failed = mutation__report_failed(report);
#line 211 "std/mutation/module.ae"
if (failed > 0) {
        {
            {
                int _ae_builder_ret = ae_const_mutation_KILLED;
#line 211 "std/mutation/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&_rerr); aether_heap_str_free(_rerr); _rerr = NULL;
                /* deferred */ aether_unwind_forget((const void*)&report); aether_heap_str_free(report); report = NULL;
                /* deferred */ aether_unwind_forget((const void*)&run_err); aether_heap_str_free(run_err); run_err = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_re); aether_heap_str_free(_re); _re = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_ro); aether_heap_str_free(_ro); _ro = NULL;
                /* deferred */ aether_unwind_forget((const void*)&saved_rpt); aether_heap_str_free(saved_rpt); saved_rpt = NULL;
                /* deferred */ aether_unwind_forget((const void*)&saved_fmt); aether_heap_str_free(saved_fmt); saved_fmt = NULL;
                /* deferred */ aether_unwind_forget((const void*)&rpt); aether_heap_str_free(rpt); rpt = NULL;
                /* deferred */ aether_unwind_forget((const void*)&probe); aether_heap_str_free(probe); probe = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_bee); aether_heap_str_free(_bee); _bee = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_be); aether_heap_str_free(_be); _be = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_bo); aether_heap_str_free(_bo); _bo = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_chk_e); aether_heap_str_free(_chk_e); _chk_e = NULL;
                /* deferred */ aether_unwind_forget((const void*)&chk_err); aether_heap_str_free(chk_err); chk_err = NULL;
                /* deferred */ aether_unwind_forget((const void*)&chk_out); aether_heap_str_free(chk_out); chk_out = NULL;
                /* deferred */ aether_unwind_forget((const void*)&saved_lib); aether_heap_str_free(saved_lib); saved_lib = NULL;
                /* deferred */ aether_unwind_forget((const void*)&saved_cache); aether_heap_str_free(saved_cache); saved_cache = NULL;
                /* deferred */ aether_unwind_forget((const void*)&cache); aether_heap_str_free(cache); cache = NULL;
                /* deferred */ aether_unwind_forget((const void*)&ae); aether_heap_str_free(ae); ae = NULL;
#line 211 "std/mutation/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 212 "std/mutation/module.ae"
    {
        int _ae_builder_ret = ae_const_mutation_SURVIVED;
#line 212 "std/mutation/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&_rerr); aether_heap_str_free(_rerr); _rerr = NULL;
        /* deferred */ aether_unwind_forget((const void*)&report); aether_heap_str_free(report); report = NULL;
        /* deferred */ aether_unwind_forget((const void*)&run_err); aether_heap_str_free(run_err); run_err = NULL;
        /* deferred */ aether_unwind_forget((const void*)&_re); aether_heap_str_free(_re); _re = NULL;
        /* deferred */ aether_unwind_forget((const void*)&_ro); aether_heap_str_free(_ro); _ro = NULL;
        /* deferred */ aether_unwind_forget((const void*)&saved_rpt); aether_heap_str_free(saved_rpt); saved_rpt = NULL;
        /* deferred */ aether_unwind_forget((const void*)&saved_fmt); aether_heap_str_free(saved_fmt); saved_fmt = NULL;
        /* deferred */ aether_unwind_forget((const void*)&rpt); aether_heap_str_free(rpt); rpt = NULL;
        /* deferred */ aether_unwind_forget((const void*)&probe); aether_heap_str_free(probe); probe = NULL;
        /* deferred */ aether_unwind_forget((const void*)&_bee); aether_heap_str_free(_bee); _bee = NULL;
        /* deferred */ aether_unwind_forget((const void*)&_be); aether_heap_str_free(_be); _be = NULL;
        /* deferred */ aether_unwind_forget((const void*)&_bo); aether_heap_str_free(_bo); _bo = NULL;
        /* deferred */ aether_unwind_forget((const void*)&_chk_e); aether_heap_str_free(_chk_e); _chk_e = NULL;
        /* deferred */ aether_unwind_forget((const void*)&chk_err); aether_heap_str_free(chk_err); chk_err = NULL;
        /* deferred */ aether_unwind_forget((const void*)&chk_out); aether_heap_str_free(chk_out); chk_out = NULL;
        /* deferred */ aether_unwind_forget((const void*)&saved_lib); aether_heap_str_free(saved_lib); saved_lib = NULL;
        /* deferred */ aether_unwind_forget((const void*)&saved_cache); aether_heap_str_free(saved_cache); saved_cache = NULL;
        /* deferred */ aether_unwind_forget((const void*)&cache); aether_heap_str_free(cache); cache = NULL;
        /* deferred */ aether_unwind_forget((const void*)&ae); aether_heap_str_free(ae); ae = NULL;
#line 212 "std/mutation/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&_rerr); aether_heap_str_free(_rerr); _rerr = NULL;
    /* deferred */ aether_unwind_forget((const void*)&report); aether_heap_str_free(report); report = NULL;
    /* deferred */ aether_unwind_forget((const void*)&run_err); aether_heap_str_free(run_err); run_err = NULL;
    /* deferred */ aether_unwind_forget((const void*)&_re); aether_heap_str_free(_re); _re = NULL;
    /* deferred */ aether_unwind_forget((const void*)&_ro); aether_heap_str_free(_ro); _ro = NULL;
    /* deferred */ aether_unwind_forget((const void*)&saved_rpt); aether_heap_str_free(saved_rpt); saved_rpt = NULL;
    /* deferred */ aether_unwind_forget((const void*)&saved_fmt); aether_heap_str_free(saved_fmt); saved_fmt = NULL;
    /* deferred */ aether_unwind_forget((const void*)&rpt); aether_heap_str_free(rpt); rpt = NULL;
    /* deferred */ aether_unwind_forget((const void*)&probe); aether_heap_str_free(probe); probe = NULL;
    /* deferred */ aether_unwind_forget((const void*)&_bee); aether_heap_str_free(_bee); _bee = NULL;
    /* deferred */ aether_unwind_forget((const void*)&_be); aether_heap_str_free(_be); _be = NULL;
    /* deferred */ aether_unwind_forget((const void*)&_bo); aether_heap_str_free(_bo); _bo = NULL;
    /* deferred */ aether_unwind_forget((const void*)&_chk_e); aether_heap_str_free(_chk_e); _chk_e = NULL;
    /* deferred */ aether_unwind_forget((const void*)&chk_err); aether_heap_str_free(chk_err); chk_err = NULL;
    /* deferred */ aether_unwind_forget((const void*)&chk_out); aether_heap_str_free(chk_out); chk_out = NULL;
    /* deferred */ aether_unwind_forget((const void*)&saved_lib); aether_heap_str_free(saved_lib); saved_lib = NULL;
    /* deferred */ aether_unwind_forget((const void*)&saved_cache); aether_heap_str_free(saved_cache); saved_cache = NULL;
    /* deferred */ aether_unwind_forget((const void*)&cache); aether_heap_str_free(cache); cache = NULL;
    /* deferred */ aether_unwind_forget((const void*)&ae); aether_heap_str_free(ae); ae = NULL;
}

#line 217 "std/mutation/module.ae"
static AETHER_MAYBE_UNUSED int mutation__report_failed(const char* report) {
    const char* key = NULL;
    aether_unwind_track_str_place((const void*)&key, NULL);
#line 218 "std/mutation/module.ae"
{ const char* _ae_new = ((const char*)&_ae_slit_d0270c241875d18b); const char* _ae_tmp_old = key; key = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 219 "std/mutation/module.ae"
int pos = string_index_of_from(report, key, 0);
#line 220 "std/mutation/module.ae"
if (pos < 0) {
        {
            {
                int _ae_builder_ret = (-(1));
#line 220 "std/mutation/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&key); aether_heap_str_free(key); key = NULL;
#line 220 "std/mutation/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 221 "std/mutation/module.ae"
int start = (pos + aether_string_length_inline(key));
#line 222 "std/mutation/module.ae"
int rlen = aether_string_length_inline(report);
#line 224 "std/mutation/module.ae"
int end = start;
#line 225 "std/mutation/module.ae"
int scanning = 1;
    int c = 0;
while (scanning == 1) {
        {
#line 227 "std/mutation/module.ae"
if (end >= rlen) {
                {
#line 228 "std/mutation/module.ae"
scanning = 0;
                }
#line 229 "std/mutation/module.ae"
            } else {
                {
#line 230 "std/mutation/module.ae"
c = string_char_at_n(report, rlen, end);
#line 231 "std/mutation/module.ae"
if ((c >= 48) && (c <= 57)) {
                        {
#line 232 "std/mutation/module.ae"
end = (end + 1);
                        }
#line 233 "std/mutation/module.ae"
                    } else {
                        {
#line 234 "std/mutation/module.ae"
scanning = 0;
                        }
                    }
                }
            }
        }
    }
#line 238 "std/mutation/module.ae"
if (end == start) {
        {
            {
                int _ae_builder_ret = (-(1));
#line 238 "std/mutation/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&key); aether_heap_str_free(key); key = NULL;
#line 238 "std/mutation/module.ae"
                return _ae_builder_ret;
            }
        }
    }
char* _ae_ad_1; int _ae_ad_1_j; int _ae_ad_r6; 
#line 239 "std/mutation/module.ae"
    {
        int _ae_builder_ret = (_ae_ad_1 = (char*)(aether_string_adopt(string_substring(report, start, end))), _ae_ad_1_j = aether_unwind_track_str_place((const void*)&_ae_ad_1, NULL), _ae_ad_r6 = string_get_int(_ae_ad_1), aether_unwind_forget_tok(_ae_ad_1_j, (const void*)&_ae_ad_1), aether_heap_str_free(_ae_ad_1), _ae_ad_r6);
#line 239 "std/mutation/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&key); aether_heap_str_free(key); key = NULL;
#line 239 "std/mutation/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&key); aether_heap_str_free(key); key = NULL;
}

#line 252 "std/mutation/module.ae"
static AETHER_MAYBE_UNUSED int mutation__in_string(const char* src, int off) {
#line 253 "std/mutation/module.ae"
int slen = aether_string_length_inline(src);
#line 254 "std/mutation/module.ae"
int i = 0;
#line 255 "std/mutation/module.ae"
int instr = 0;
    int c = 0;
while (i < off) {
        {
#line 257 "std/mutation/module.ae"
c = string_char_at_n(src, slen, i);
#line 258 "std/mutation/module.ae"
if (instr == 1) {
                {
#line 259 "std/mutation/module.ae"
if (c == 92) {
                        {
#line 260 "std/mutation/module.ae"
i = (i + 2);
                        }
#line 261 "std/mutation/module.ae"
                    } else {
                        {
#line 262 "std/mutation/module.ae"
if (c == 34) {
                                {
instr = 0;
                                }
                            }
#line 263 "std/mutation/module.ae"
i = (i + 1);
                        }
                    }
                }
#line 265 "std/mutation/module.ae"
            } else {
                {
#line 266 "std/mutation/module.ae"
if (c == 34) {
                        {
instr = 1;
                        }
                    }
#line 267 "std/mutation/module.ae"
i = (i + 1);
                }
            }
        }
    }
#line 270 "std/mutation/module.ae"
    {
        int _ae_builder_ret = instr;
#line 270 "std/mutation/module.ae"
#line 270 "std/mutation/module.ae"
        return _ae_builder_ret;
    }
}

#line 275 "std/mutation/module.ae"
static AETHER_MAYBE_UNUSED int mutation__line_at(const char* src, int off) {
#line 276 "std/mutation/module.ae"
int slen = aether_string_length_inline(src);
#line 277 "std/mutation/module.ae"
int line = 1;
#line 278 "std/mutation/module.ae"
int i = 0;
while (i < off) {
        {
#line 280 "std/mutation/module.ae"
if (i < slen) {
                {
#line 281 "std/mutation/module.ae"
if (string_char_at_n(src, slen, i) == 10) {
                        {
line = (line + 1);
                        }
                    }
                }
            }
#line 283 "std/mutation/module.ae"
i = (i + 1);
        }
    }
#line 285 "std/mutation/module.ae"
    {
        int _ae_builder_ret = line;
#line 285 "std/mutation/module.ae"
#line 285 "std/mutation/module.ae"
        return _ae_builder_ret;
    }
}

#line 291 "std/mutation/module.ae"
static AETHER_MAYBE_UNUSED int mutation__offset_of_nth(const char* src, const char* find, int n) {
#line 292 "std/mutation/module.ae"
int flen = aether_string_length_inline(find);
#line 293 "std/mutation/module.ae"
int k = 0;
#line 294 "std/mutation/module.ae"
int pos = string_index_of_from(src, find, 0);
while (pos >= 0) {
        {
#line 296 "std/mutation/module.ae"
if (mutation__in_string(src, pos) == 0) {
                {
#line 297 "std/mutation/module.ae"
if (k == n) {
                        {
                            {
                                int _ae_builder_ret = pos;
#line 297 "std/mutation/module.ae"
#line 297 "std/mutation/module.ae"
                                return _ae_builder_ret;
                            }
                        }
                    }
#line 298 "std/mutation/module.ae"
k = (k + 1);
                }
            }
#line 300 "std/mutation/module.ae"
pos = string_index_of_from(src, find, (pos + flen));
        }
    }
#line 302 "std/mutation/module.ae"
    {
        int _ae_builder_ret = (-(1));
#line 302 "std/mutation/module.ae"
#line 302 "std/mutation/module.ae"
        return _ae_builder_ret;
    }
}

#line 306 "std/mutation/module.ae"
static AETHER_MAYBE_UNUSED int mutation__count(const char* src, const char* find) {
#line 307 "std/mutation/module.ae"
int flen = aether_string_length_inline(find);
#line 308 "std/mutation/module.ae"
int n = 0;
#line 309 "std/mutation/module.ae"
int pos = string_index_of_from(src, find, 0);
while (pos >= 0) {
        {
#line 311 "std/mutation/module.ae"
if (mutation__in_string(src, pos) == 0) {
                {
n = (n + 1);
                }
            }
#line 312 "std/mutation/module.ae"
pos = string_index_of_from(src, find, (pos + flen));
        }
    }
#line 314 "std/mutation/module.ae"
    {
        int _ae_builder_ret = n;
#line 314 "std/mutation/module.ae"
#line 314 "std/mutation/module.ae"
        return _ae_builder_ret;
    }
}

#line 320 "std/mutation/module.ae"
static AETHER_MAYBE_UNUSED const char* mutation__replace_nth(const char* src, const char* find, const char* repl, int n) {
    const char* head = NULL;
    const char* tail = NULL;
    aether_unwind_track_str_place((const void*)&head, NULL);
    aether_unwind_track_str_place((const void*)&tail, NULL);
#line 321 "std/mutation/module.ae"
int slen = aether_string_length_inline(src);
#line 322 "std/mutation/module.ae"
int flen = aether_string_length_inline(find);
#line 323 "std/mutation/module.ae"
int k = 0;
#line 324 "std/mutation/module.ae"
int found = (-(1));
#line 325 "std/mutation/module.ae"
int pos = string_index_of_from(src, find, 0);
while (pos >= 0) {
        {
#line 327 "std/mutation/module.ae"
if (mutation__in_string(src, pos) == 0) {
                {
#line 328 "std/mutation/module.ae"
if (k == n) {
                        {
#line 329 "std/mutation/module.ae"
found = pos;
#line 330 "std/mutation/module.ae"
pos = (-(1));
                        }
#line 331 "std/mutation/module.ae"
                    } else {
                        {
#line 332 "std/mutation/module.ae"
k = (k + 1);
#line 333 "std/mutation/module.ae"
pos = string_index_of_from(src, find, (pos + flen));
                        }
                    }
                }
#line 335 "std/mutation/module.ae"
            } else {
                {
#line 336 "std/mutation/module.ae"
pos = string_index_of_from(src, find, (pos + flen));
                }
            }
        }
    }
#line 339 "std/mutation/module.ae"
if (found < 0) {
        {
            {
                const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 339 "std/mutation/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&tail); aether_heap_str_free(tail); tail = NULL;
                /* deferred */ aether_unwind_forget((const void*)&head); aether_heap_str_free(head); head = NULL;
#line 339 "std/mutation/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 340 "std/mutation/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(string_substring(src, 0, found))); const char* _ae_tmp_old = head; head = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 341 "std/mutation/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(string_substring(src, (found + flen), slen))); const char* _ae_tmp_old = tail; tail = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 342 "std/mutation/module.ae"
    {
        const char* _ae_builder_ret = (const char*)(_aether_interp("%s%s%s", (const void*)(head), (const void*)(repl), (const void*)(tail)));
#line 342 "std/mutation/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&tail); aether_heap_str_free(tail); tail = NULL;
        /* deferred */ aether_unwind_forget((const void*)&head); aether_heap_str_free(head); head = NULL;
#line 342 "std/mutation/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&tail); aether_heap_str_free(tail); tail = NULL;
    /* deferred */ aether_unwind_forget((const void*)&head); aether_heap_str_free(head); head = NULL;
}

#line 356 "std/mutation/module.ae"
static AETHER_MAYBE_UNUSED int mutation__count_strings(const char* src, int want_empty) {
#line 357 "std/mutation/module.ae"
int slen = aether_string_length_inline(src);
#line 358 "std/mutation/module.ae"
int i = 0;
#line 359 "std/mutation/module.ae"
int n = 0;
    int c = 0;
    int j = 0;
    int scanning = 0;
    int cj = 0;
    int empty = 0;
while (i < slen) {
        {
#line 361 "std/mutation/module.ae"
c = string_char_at_n(src, slen, i);
#line 362 "std/mutation/module.ae"
if (c == 34) {
                {
#line 363 "std/mutation/module.ae"
j = (i + 1);
#line 364 "std/mutation/module.ae"
scanning = 1;
while (scanning == 1) {
                        {
#line 366 "std/mutation/module.ae"
if (j >= slen) {
                                {
scanning = 0;
                                }
#line 367 "std/mutation/module.ae"
                            } else {
                                {
#line 368 "std/mutation/module.ae"
cj = string_char_at_n(src, slen, j);
#line 369 "std/mutation/module.ae"
if (cj == 92) {
                                        {
j = (j + 2);
                                        }
#line 370 "std/mutation/module.ae"
                                    } else {
                                        {
if (cj == 34) {
                                                {
scanning = 0;
                                                }
                                            } else {
                                                {
j = (j + 1);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
#line 373 "std/mutation/module.ae"
empty = 0;
#line 374 "std/mutation/module.ae"
if ((j - i - 1) == 0) {
                        {
empty = 1;
                        }
                    }
#line 375 "std/mutation/module.ae"
if (empty == want_empty) {
                        {
n = (n + 1);
                        }
                    }
#line 376 "std/mutation/module.ae"
i = (j + 1);
                }
#line 377 "std/mutation/module.ae"
            } else {
                {
#line 378 "std/mutation/module.ae"
i = (i + 1);
                }
            }
        }
    }
#line 381 "std/mutation/module.ae"
    {
        int _ae_builder_ret = n;
#line 381 "std/mutation/module.ae"
#line 381 "std/mutation/module.ae"
        return _ae_builder_ret;
    }
}

#line 386 "std/mutation/module.ae"
static AETHER_MAYBE_UNUSED int mutation__offset_of_nth_string(const char* src, int n, int want_empty) {
#line 387 "std/mutation/module.ae"
int slen = aether_string_length_inline(src);
#line 388 "std/mutation/module.ae"
int i = 0;
#line 389 "std/mutation/module.ae"
int k = 0;
    int c = 0;
    int j = 0;
    int scanning = 0;
    int cj = 0;
    int empty = 0;
while (i < slen) {
        {
#line 391 "std/mutation/module.ae"
c = string_char_at_n(src, slen, i);
#line 392 "std/mutation/module.ae"
if (c == 34) {
                {
#line 393 "std/mutation/module.ae"
j = (i + 1);
#line 394 "std/mutation/module.ae"
scanning = 1;
while (scanning == 1) {
                        {
#line 396 "std/mutation/module.ae"
if (j >= slen) {
                                {
scanning = 0;
                                }
#line 397 "std/mutation/module.ae"
                            } else {
                                {
#line 398 "std/mutation/module.ae"
cj = string_char_at_n(src, slen, j);
#line 399 "std/mutation/module.ae"
if (cj == 92) {
                                        {
j = (j + 2);
                                        }
#line 400 "std/mutation/module.ae"
                                    } else {
                                        {
if (cj == 34) {
                                                {
scanning = 0;
                                                }
                                            } else {
                                                {
j = (j + 1);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
#line 403 "std/mutation/module.ae"
empty = 0;
#line 404 "std/mutation/module.ae"
if ((j - i - 1) == 0) {
                        {
empty = 1;
                        }
                    }
#line 405 "std/mutation/module.ae"
if (empty == want_empty) {
                        {
#line 406 "std/mutation/module.ae"
if (k == n) {
                                {
                                    {
                                        int _ae_builder_ret = i;
#line 406 "std/mutation/module.ae"
#line 406 "std/mutation/module.ae"
                                        return _ae_builder_ret;
                                    }
                                }
                            }
#line 407 "std/mutation/module.ae"
k = (k + 1);
                        }
                    }
#line 409 "std/mutation/module.ae"
i = (j + 1);
                }
#line 410 "std/mutation/module.ae"
            } else {
                {
#line 411 "std/mutation/module.ae"
i = (i + 1);
                }
            }
        }
    }
#line 414 "std/mutation/module.ae"
    {
        int _ae_builder_ret = (-(1));
#line 414 "std/mutation/module.ae"
#line 414 "std/mutation/module.ae"
        return _ae_builder_ret;
    }
}

#line 419 "std/mutation/module.ae"
static AETHER_MAYBE_UNUSED const char* mutation__mutate_nth_string(const char* src, int n, int want_empty, const char* content) {
    const char* head = NULL;
    const char* tail = NULL;
    aether_unwind_track_str_place((const void*)&head, NULL);
    aether_unwind_track_str_place((const void*)&tail, NULL);
#line 420 "std/mutation/module.ae"
int slen = aether_string_length_inline(src);
#line 421 "std/mutation/module.ae"
int i = 0;
#line 422 "std/mutation/module.ae"
int k = 0;
    int c = 0;
    int j = 0;
    int scanning = 0;
    int cj = 0;
    int empty = 0;
while (i < slen) {
        {
#line 424 "std/mutation/module.ae"
c = string_char_at_n(src, slen, i);
#line 425 "std/mutation/module.ae"
if (c == 34) {
                {
#line 426 "std/mutation/module.ae"
j = (i + 1);
#line 427 "std/mutation/module.ae"
scanning = 1;
while (scanning == 1) {
                        {
#line 429 "std/mutation/module.ae"
if (j >= slen) {
                                {
scanning = 0;
                                }
#line 430 "std/mutation/module.ae"
                            } else {
                                {
#line 431 "std/mutation/module.ae"
cj = string_char_at_n(src, slen, j);
#line 432 "std/mutation/module.ae"
if (cj == 92) {
                                        {
j = (j + 2);
                                        }
#line 433 "std/mutation/module.ae"
                                    } else {
                                        {
if (cj == 34) {
                                                {
scanning = 0;
                                                }
                                            } else {
                                                {
j = (j + 1);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
#line 436 "std/mutation/module.ae"
empty = 0;
#line 437 "std/mutation/module.ae"
if ((j - i - 1) == 0) {
                        {
empty = 1;
                        }
                    }
#line 438 "std/mutation/module.ae"
if (empty == want_empty) {
                        {
#line 439 "std/mutation/module.ae"
if (k == n) {
                                {
#line 442 "std/mutation/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(string_substring(src, 0, (i + 1)))); const char* _ae_tmp_old = head; head = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 443 "std/mutation/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(string_substring(src, j, slen))); const char* _ae_tmp_old = tail; tail = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 444 "std/mutation/module.ae"
                                    {
                                        const char* _ae_builder_ret = (const char*)(_aether_interp("%s%s%s", (const void*)(head), (const void*)(content), (const void*)(tail)));
#line 444 "std/mutation/module.ae"
                                        /* deferred */ aether_unwind_forget((const void*)&tail); aether_heap_str_free(tail); tail = NULL;
                                        /* deferred */ aether_unwind_forget((const void*)&head); aether_heap_str_free(head); head = NULL;
#line 444 "std/mutation/module.ae"
                                        return _ae_builder_ret;
                                    }
                                }
                            }
#line 446 "std/mutation/module.ae"
k = (k + 1);
                        }
                    }
#line 448 "std/mutation/module.ae"
i = (j + 1);
                }
#line 449 "std/mutation/module.ae"
            } else {
                {
#line 450 "std/mutation/module.ae"
i = (i + 1);
                }
            }
        }
    }
#line 453 "std/mutation/module.ae"
    {
        const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 453 "std/mutation/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&tail); aether_heap_str_free(tail); tail = NULL;
        /* deferred */ aether_unwind_forget((const void*)&head); aether_heap_str_free(head); head = NULL;
#line 453 "std/mutation/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&tail); aether_heap_str_free(tail); tail = NULL;
    /* deferred */ aether_unwind_forget((const void*)&head); aether_heap_str_free(head); head = NULL;
}

#line 465 "std/mutation/module.ae"
static AETHER_MAYBE_UNUSED const char* mutation__basename(const char* path) {
#line 466 "std/mutation/module.ae"
int plen = aether_string_length_inline(path);
#line 467 "std/mutation/module.ae"
int last = (-(1));
#line 468 "std/mutation/module.ae"
int p = string_index_of_from(path, ((const char*)&_ae_slit_af63a24c860189fe), 0);
while (p >= 0) {
        {
#line 470 "std/mutation/module.ae"
last = p;
#line 471 "std/mutation/module.ae"
p = string_index_of_from(path, ((const char*)&_ae_slit_af63a24c860189fe), (p + 1));
        }
    }
#line 473 "std/mutation/module.ae"
if (last < 0) {
        {
            {
                const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(path), 0);
#line 473 "std/mutation/module.ae"
#line 473 "std/mutation/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 474 "std/mutation/module.ae"
    {
        const char* _ae_builder_ret = (const char*)(aether_string_adopt(string_substring(path, (last + 1), plen)));
#line 474 "std/mutation/module.ae"
#line 474 "std/mutation/module.ae"
        return _ae_builder_ret;
    }
}

#line 479 "std/mutation/module.ae"
static inline AETHER_MAYBE_UNUSED void mutation__classify(const char* loc, const char* label, const char* test_path, const char* incl, const char* bin, void* killed, void* survived, void* nocompile, void* survivors) {
#line 481 "std/mutation/module.ae"
int verdict = mutation__oracle(test_path, incl, bin);
void* _ae_cc7; void* _ae_cv8; 
#line 482 "std/mutation/module.ae"
if (verdict == ae_const_mutation_SURVIVED) {
        {
#line 483 "std/mutation/module.ae"
(*(intptr_t*)survived = (intptr_t)(((*(intptr_t*)survived) + (int64_t)1)));
#line 484 "std/mutation/module.ae"
(_ae_cc7 = (void*)(survivors), _ae_cv8 = (void*)(const char*)(_aether_interp("%s  %s", (const void*)(loc), (const void*)(label))), _aether_list_add_adopted(_ae_cc7, _ae_cv8));
#line 485 "std/mutation/module.ae"
_aether_interp_print("  SURVIVED   %s  %s\n", (const void*)(loc), (const void*)(label));
        }
#line 486 "std/mutation/module.ae"
    } else {
        {
#line 487 "std/mutation/module.ae"
if (verdict == ae_const_mutation_KILLED) {
                {
#line 488 "std/mutation/module.ae"
(*(intptr_t*)killed = (intptr_t)(((*(intptr_t*)killed) + (int64_t)1)));
#line 489 "std/mutation/module.ae"
_aether_interp_print("  killed     %s  %s\n", (const void*)(loc), (const void*)(label));
                }
#line 490 "std/mutation/module.ae"
            } else {
                {
#line 494 "std/mutation/module.ae"
(*(intptr_t*)nocompile = (intptr_t)(((*(intptr_t*)nocompile) + (int64_t)1)));
#line 495 "std/mutation/module.ae"
_aether_interp_print("  no-compile %s  %s\n", (const void*)(loc), (const void*)(label));
                }
            }
        }
    }
}

#line 503 "std/mutation/module.ae"
static AETHER_MAYBE_UNUSED void mutation__run_operator(const char* sut_path, const char* original, const char* find, const char* repl, const char* label, const char* test_path, const char* incl, const char* bin, void* killed, void* survived, void* nocompile, void* survivors) {
    const char* base = NULL;
    const char* mutant = NULL;
    aether_unwind_track_str_place((const void*)&base, NULL);
    aether_unwind_track_str_place((const void*)&mutant, NULL);
#line 506 "std/mutation/module.ae"
{ const char* _ae_new = (const char*)(mutation__basename(sut_path)); const char* _ae_tmp_old = base; base = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 507 "std/mutation/module.ae"
int n = mutation__count(original, find);
#line 508 "std/mutation/module.ae"
int i = 0;
char* _ae_ad_2; int _ae_ad_2_j;     int line = 0;
while (i < n) {
        {
#line 510 "std/mutation/module.ae"
{ const char* _ae_new = (const char*)(mutation__replace_nth(original, find, repl, i)); const char* _ae_tmp_old = mutant; mutant = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 511 "std/mutation/module.ae"
if (aether_string_length_inline(mutant) > 0) {
                {
#line 512 "std/mutation/module.ae"
line = mutation__line_at(original, mutation__offset_of_nth(original, find, i));
#line 513 "std/mutation/module.ae"
aether_heap_str_free((void*)(fs_write(sut_path, mutant)));
#line 514 "std/mutation/module.ae"
(_ae_ad_2 = (char*)(_aether_interp("%s:%d", (const void*)(base), (int)line)), _ae_ad_2_j = aether_unwind_track_str_place((const void*)&_ae_ad_2, NULL), mutation__classify(_ae_ad_2, label, test_path, incl, bin, killed, survived, nocompile, survivors), aether_unwind_forget_tok(_ae_ad_2_j, (const void*)&_ae_ad_2), aether_heap_str_free(_ae_ad_2));
                }
            }
#line 516 "std/mutation/module.ae"
i = (i + 1);
        }
    }
    /* deferred */ aether_unwind_forget((const void*)&mutant); aether_heap_str_free(mutant); mutant = NULL;
    /* deferred */ aether_unwind_forget((const void*)&base); aether_heap_str_free(base); base = NULL;
}

#line 523 "std/mutation/module.ae"
static AETHER_MAYBE_UNUSED void mutation__run_string_operator(const char* sut_path, const char* original, int want_empty, const char* content, const char* label, const char* test_path, const char* incl, const char* bin, void* killed, void* survived, void* nocompile, void* survivors) {
    const char* base = NULL;
    const char* mutant = NULL;
    aether_unwind_track_str_place((const void*)&base, NULL);
    aether_unwind_track_str_place((const void*)&mutant, NULL);
#line 527 "std/mutation/module.ae"
{ const char* _ae_new = (const char*)(mutation__basename(sut_path)); const char* _ae_tmp_old = base; base = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 528 "std/mutation/module.ae"
int n = mutation__count_strings(original, want_empty);
#line 529 "std/mutation/module.ae"
int i = 0;
char* _ae_ad_3; int _ae_ad_3_j;     int line = 0;
while (i < n) {
        {
#line 531 "std/mutation/module.ae"
{ const char* _ae_new = (const char*)(mutation__mutate_nth_string(original, i, want_empty, content)); const char* _ae_tmp_old = mutant; mutant = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 532 "std/mutation/module.ae"
if (aether_string_length_inline(mutant) > 0) {
                {
#line 533 "std/mutation/module.ae"
line = mutation__line_at(original, mutation__offset_of_nth_string(original, i, want_empty));
#line 534 "std/mutation/module.ae"
aether_heap_str_free((void*)(fs_write(sut_path, mutant)));
#line 535 "std/mutation/module.ae"
(_ae_ad_3 = (char*)(_aether_interp("%s:%d", (const void*)(base), (int)line)), _ae_ad_3_j = aether_unwind_track_str_place((const void*)&_ae_ad_3, NULL), mutation__classify(_ae_ad_3, label, test_path, incl, bin, killed, survived, nocompile, survivors), aether_unwind_forget_tok(_ae_ad_3_j, (const void*)&_ae_ad_3), aether_heap_str_free(_ae_ad_3));
                }
            }
#line 537 "std/mutation/module.ae"
i = (i + 1);
        }
    }
    /* deferred */ aether_unwind_forget((const void*)&mutant); aether_heap_str_free(mutant); mutant = NULL;
    /* deferred */ aether_unwind_forget((const void*)&base); aether_heap_str_free(base); base = NULL;
}

#line 549 "std/mutation/module.ae"
static AETHER_MAYBE_UNUSED int mutation_run(const char* sut_path, const char* test_path, const char* lib_dir) {
    const char* incl = NULL;
    const char* original = NULL;
    const char* rerr = NULL;
    const char* bin = NULL;
    const char* desc = NULL;
    aether_unwind_track_str_place((const void*)&incl, NULL);
    aether_unwind_track_str_place((const void*)&original, NULL);
    aether_unwind_track_str_place((const void*)&rerr, NULL);
    aether_unwind_track_str_place((const void*)&bin, NULL);
    aether_unwind_track_str_place((const void*)&desc, NULL);
#line 550 "std/mutation/module.ae"
{ const char* _ae_new = aether_uniform_heap_str((const char*)(lib_dir), 0); const char* _ae_tmp_old = incl; incl = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 551 "std/mutation/module.ae"
if (string_equals(incl, ((const char*)&_ae_slit_cbf29ce484222325)) == 1) {
        {
#line 553 "std/mutation/module.ae"
int last = (-(1));
#line 554 "std/mutation/module.ae"
int p = string_index_of_from(sut_path, ((const char*)&_ae_slit_af63a24c860189fe), 0);
while (p >= 0) {
                {
#line 556 "std/mutation/module.ae"
last = p;
#line 557 "std/mutation/module.ae"
p = string_index_of_from(sut_path, ((const char*)&_ae_slit_af63a24c860189fe), (p + 1));
                }
            }
#line 559 "std/mutation/module.ae"
if (last >= 0) {
                {
#line 560 "std/mutation/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(string_substring(sut_path, 0, last))); const char* _ae_tmp_old = incl; incl = _ae_new; aether_heap_str_free(_ae_tmp_old); }
                }
#line 561 "std/mutation/module.ae"
            } else {
                {
#line 562 "std/mutation/module.ae"
{ const char* _ae_new = ((const char*)&_ae_slit_af63a34c86018bb1); const char* _ae_tmp_old = incl; incl = _ae_new; aether_heap_str_free(_ae_tmp_old); }
                }
            }
        }
    }
#line 566 "std/mutation/module.ae"
    _tuple_string_string _ae_tup4 = fs_read(sut_path);
    { const char* _ae_tmp_old = original; original = _ae_tup4._0; aether_heap_str_free(_ae_tmp_old); }
    { const char* _ae_tmp_old = rerr; rerr = _ae_tup4._1; aether_heap_str_free(_ae_tmp_old); }
#line 567 "std/mutation/module.ae"
if (string_equals(rerr, ((const char*)&_ae_slit_cbf29ce484222325)) == 0) {
        {
#line 568 "std/mutation/module.ae"
_aether_interp_print("error: could not read SUT '%s': %s\n", (const void*)(sut_path), (const void*)(rerr));
#line 569 "std/mutation/module.ae"
            {
                int _ae_builder_ret = (-(1));
#line 569 "std/mutation/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&desc); aether_heap_str_free(desc); desc = NULL;
                /* deferred */ aether_unwind_forget((const void*)&bin); aether_heap_str_free(bin); bin = NULL;
                /* deferred */ aether_unwind_forget((const void*)&rerr); aether_heap_str_free(rerr); rerr = NULL;
                /* deferred */ aether_unwind_forget((const void*)&original); aether_heap_str_free(original); original = NULL;
                /* deferred */ aether_unwind_forget((const void*)&incl); aether_heap_str_free(incl); incl = NULL;
#line 569 "std/mutation/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 571 "std/mutation/module.ae"
if (aether_string_length_inline(original) == 0) {
        {
#line 572 "std/mutation/module.ae"
_aether_interp_print("error: SUT '%s' is empty\n", (const void*)(sut_path));
#line 573 "std/mutation/module.ae"
            {
                int _ae_builder_ret = (-(1));
#line 573 "std/mutation/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&desc); aether_heap_str_free(desc); desc = NULL;
                /* deferred */ aether_unwind_forget((const void*)&bin); aether_heap_str_free(bin); bin = NULL;
                /* deferred */ aether_unwind_forget((const void*)&rerr); aether_heap_str_free(rerr); rerr = NULL;
                /* deferred */ aether_unwind_forget((const void*)&original); aether_heap_str_free(original); original = NULL;
                /* deferred */ aether_unwind_forget((const void*)&incl); aether_heap_str_free(incl); incl = NULL;
#line 573 "std/mutation/module.ae"
                return _ae_builder_ret;
            }
        }
    }
const char* _ae_ad_4; int _ae_ad_5; const char* _ae_it_r9; 
#line 579 "std/mutation/module.ae"
{ const char* _ae_new = (const char*)((_ae_ad_4 = (const char*)(os_temp_dir()), _ae_ad_5 = (int)(os_getpid()), _ae_it_r9 = _aether_interp("%s/ae_mutate_probe_%d", (const void*)(_ae_ad_4), (int)_ae_ad_5), aether_heap_str_free(_ae_ad_4), _ae_it_r9)); const char* _ae_tmp_old = bin; bin = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 581 "std/mutation/module.ae"
puts("Aether mutation testing (std.mutation)");
#line 582 "std/mutation/module.ae"
_aether_interp_print("  SUT:  %s\n", (const void*)(sut_path));
#line 583 "std/mutation/module.ae"
_aether_interp_print("  test: %s\n", (const void*)(test_path));
#line 584 "std/mutation/module.ae"
puts("");
#line 588 "std/mutation/module.ae"
int baseline = mutation__oracle(test_path, incl, bin);
#line 589 "std/mutation/module.ae"
if (baseline != ae_const_mutation_SURVIVED) {
        {
#line 590 "std/mutation/module.ae"
if (baseline == ae_const_mutation_NOCOMPILE) {
                {
#line 591 "std/mutation/module.ae"
puts("ABORT: the unmutated test does not compile (check lib_dir / SUT)");
                }
#line 592 "std/mutation/module.ae"
            } else {
                {
#line 593 "std/mutation/module.ae"
puts("ABORT: the test suite does not pass on the unmutated SUT");
#line 594 "std/mutation/module.ae"
puts("       (fix the suite first; mutation score is meaningless otherwise)");
                }
            }
#line 596 "std/mutation/module.ae"
aether_heap_str_free((void*)(fs_write(sut_path, original)));
#line 597 "std/mutation/module.ae"
            {
                int _ae_builder_ret = (-(1));
#line 597 "std/mutation/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&desc); aether_heap_str_free(desc); desc = NULL;
                /* deferred */ aether_unwind_forget((const void*)&bin); aether_heap_str_free(bin); bin = NULL;
                /* deferred */ aether_unwind_forget((const void*)&rerr); aether_heap_str_free(rerr); rerr = NULL;
                /* deferred */ aether_unwind_forget((const void*)&original); aether_heap_str_free(original); original = NULL;
                /* deferred */ aether_unwind_forget((const void*)&incl); aether_heap_str_free(incl); incl = NULL;
#line 597 "std/mutation/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 599 "std/mutation/module.ae"
puts("  baseline: suite passes on unmutated SUT ✓");
#line 600 "std/mutation/module.ae"
puts("");
#line 602 "std/mutation/module.ae"
void* killed = 
#if AETHER_GCC_COMPAT
({ intptr_t* _ae_r = (intptr_t*)_aether_alloc(sizeof(intptr_t), 0, "out of memory allocating a ref"); *_ae_r = (intptr_t)(0); (void*)_ae_r; })
#else
_aether_ref_new((intptr_t)(0))
#endif
;
#line 603 "std/mutation/module.ae"
    void* _ae_dfc0[1] = { (void*)&killed }; int _ae_dt0 = aether_unwind_track((const void*)_ae_dfc0, _ae_defer_0);
    (void)_ae_dt0;
#line 604 "std/mutation/module.ae"
void* survived = 
#if AETHER_GCC_COMPAT
({ intptr_t* _ae_r = (intptr_t*)_aether_alloc(sizeof(intptr_t), 0, "out of memory allocating a ref"); *_ae_r = (intptr_t)(0); (void*)_ae_r; })
#else
_aether_ref_new((intptr_t)(0))
#endif
;
#line 605 "std/mutation/module.ae"
    void* _ae_dfc1[1] = { (void*)&survived }; int _ae_dt1 = aether_unwind_track((const void*)_ae_dfc1, _ae_defer_1);
    (void)_ae_dt1;
#line 606 "std/mutation/module.ae"
void* nocompile = 
#if AETHER_GCC_COMPAT
({ intptr_t* _ae_r = (intptr_t*)_aether_alloc(sizeof(intptr_t), 0, "out of memory allocating a ref"); *_ae_r = (intptr_t)(0); (void*)_ae_r; })
#else
_aether_ref_new((intptr_t)(0))
#endif
;
#line 607 "std/mutation/module.ae"
    void* _ae_dfc2[1] = { (void*)&nocompile }; int _ae_dt2 = aether_unwind_track((const void*)_ae_dfc2, _ae_defer_2);
    (void)_ae_dt2;
#line 608 "std/mutation/module.ae"
void* survivors = list_new();
#line 609 "std/mutation/module.ae"
    void* _ae_dfc3[1] = { (void*)&survivors }; int _ae_dt3 = aether_unwind_track((const void*)_ae_dfc3, _ae_defer_3);
    (void)_ae_dt3;
#line 613 "std/mutation/module.ae"
mutation__run_operator(sut_path, original, ((const char*)&_ae_slit_34468d73a67c35de), ((const char*)&_ae_slit_c351ea17ce62531b), ((const char*)&_ae_slit_a480dfeaa56cf34e), test_path, incl, bin, killed, survived, nocompile, survivors);
#line 614 "std/mutation/module.ae"
mutation__run_operator(sut_path, original, ((const char*)&_ae_slit_463c6373b0d65e24), ((const char*)&_ae_slit_c34ade17ce5c2009), ((const char*)&_ae_slit_2aae11ceda2d3d88), test_path, incl, bin, killed, survived, nocompile, survivors);
#line 615 "std/mutation/module.ae"
mutation__run_operator(sut_path, original, ((const char*)&_ae_slit_3d482473abaed9f3), ((const char*)&_ae_slit_2f49a874349b363f), ((const char*)&_ae_slit_d172898eb4b777a9), test_path, incl, bin, killed, survived, nocompile, survivors);
#line 616 "std/mutation/module.ae"
mutation__run_operator(sut_path, original, ((const char*)&_ae_slit_2f49a874349b363f), ((const char*)&_ae_slit_3d482473abaed9f3), ((const char*)&_ae_slit_0f59cd60c48f1cf5), test_path, incl, bin, killed, survived, nocompile, survivors);
#line 617 "std/mutation/module.ae"
mutation__run_operator(sut_path, original, ((const char*)&_ae_slit_c38b7017ce92fc14), ((const char*)&_ae_slit_c384e417ce8da282), ((const char*)&_ae_slit_4663f27f598dbe93), test_path, incl, bin, killed, survived, nocompile, survivors);
#line 618 "std/mutation/module.ae"
mutation__run_operator(sut_path, original, ((const char*)&_ae_slit_c384e417ce8da282), ((const char*)&_ae_slit_c38b7017ce92fc14), ((const char*)&_ae_slit_e7dfb7de04e774b9), test_path, incl, bin, killed, survived, nocompile, survivors);
#line 619 "std/mutation/module.ae"
mutation__run_operator(sut_path, original, ((const char*)&_ae_slit_c38ed617ce95df3d), ((const char*)&_ae_slit_c37dd817ce876f70), ((const char*)&_ae_slit_c8ba6a9e170d62f9), test_path, incl, bin, killed, survived, nocompile, survivors);
#line 620 "std/mutation/module.ae"
mutation__run_operator(sut_path, original, ((const char*)&_ae_slit_0441df741c504c05), ((const char*)&_ae_slit_1cbac9727792cd8d), ((const char*)&_ae_slit_dfac043b0acb5f6c), test_path, incl, bin, killed, survived, nocompile, survivors);
#line 621 "std/mutation/module.ae"
mutation__run_operator(sut_path, original, ((const char*)&_ae_slit_1cbac9727792cd8d), ((const char*)&_ae_slit_0441df741c504c05), ((const char*)&_ae_slit_fe84486533cf5b18), test_path, incl, bin, killed, survived, nocompile, survivors);
#line 624 "std/mutation/module.ae"
mutation__run_operator(sut_path, original, ((const char*)&_ae_slit_c34ade17ce5c2009), ((const char*)&_ae_slit_c351ea17ce62531b), ((const char*)&_ae_slit_649d60efb656d3c5), test_path, incl, bin, killed, survived, nocompile, survivors);
#line 625 "std/mutation/module.ae"
mutation__run_operator(sut_path, original, ((const char*)&_ae_slit_c351ea17ce62531b), ((const char*)&_ae_slit_c34ade17ce5c2009), ((const char*)&_ae_slit_10f3dbd2311dec29), test_path, incl, bin, killed, survived, nocompile, survivors);
#line 633 "std/mutation/module.ae"
mutation__run_string_operator(sut_path, original, 0, ((const char*)&_ae_slit_cbf29ce484222325), ((const char*)&_ae_slit_5f121efff13b5b58), test_path, incl, bin, killed, survived, nocompile, survivors);
#line 634 "std/mutation/module.ae"
mutation__run_string_operator(sut_path, original, 1, ((const char*)&_ae_slit_d0049a649c83d1d3), ((const char*)&_ae_slit_ec177ed78a8eea0d), test_path, incl, bin, killed, survived, nocompile, survivors);
#line 638 "std/mutation/module.ae"
aether_heap_str_free((void*)(fs_write(sut_path, original)));
#line 639 "std/mutation/module.ae"
mutation__remove_if_present(bin);
char* _ae_ad_6; int _ae_ad_6_j; 
#line 640 "std/mutation/module.ae"
(_ae_ad_6 = (char*)(_aether_interp("%s.exe", (const void*)(bin))), _ae_ad_6_j = aether_unwind_track_str_place((const void*)&_ae_ad_6, NULL), mutation__remove_if_present(_ae_ad_6), aether_unwind_forget_tok(_ae_ad_6_j, (const void*)&_ae_ad_6), aether_heap_str_free(_ae_ad_6));
char* _ae_ad_7; int _ae_ad_7_j; 
#line 641 "std/mutation/module.ae"
(_ae_ad_7 = (char*)(_aether_interp("%s.report", (const void*)(bin))), _ae_ad_7_j = aether_unwind_track_str_place((const void*)&_ae_ad_7, NULL), mutation__remove_if_present(_ae_ad_7), aether_unwind_forget_tok(_ae_ad_7_j, (const void*)&_ae_ad_7), aether_heap_str_free(_ae_ad_7));
char* _ae_ad_8; int _ae_ad_8_j; const char* _ae_ad_r10; 
#line 642 "std/mutation/module.ae"
    aether_heap_str_free((void*)((_ae_ad_8 = (char*)(_aether_interp("%s.cache", (const void*)(bin))), _ae_ad_8_j = aether_unwind_track_str_place((const void*)&_ae_ad_8, NULL), _ae_ad_r10 = fs_remove_tree(_ae_ad_8), aether_unwind_forget_tok(_ae_ad_8_j, (const void*)&_ae_ad_8), aether_heap_str_free(_ae_ad_8), _ae_ad_r10)));
#line 644 "std/mutation/module.ae"
int64_t k = (*(intptr_t*)killed);
#line 645 "std/mutation/module.ae"
int64_t s = (*(intptr_t*)survived);
#line 646 "std/mutation/module.ae"
int64_t nc = (*(intptr_t*)nocompile);
#line 651 "std/mutation/module.ae"
int64_t scored = (k + s);
#line 652 "std/mutation/module.ae"
puts("");
#line 653 "std/mutation/module.ae"
if (scored == 0) {
        {
#line 654 "std/mutation/module.ae"
if (nc > 0) {
                {
#line 655 "std/mutation/module.ae"
_aether_interp_print("  no scorable mutants (%lld did not compile)\n", (long long)nc);
                }
#line 656 "std/mutation/module.ae"
            } else {
                {
#line 657 "std/mutation/module.ae"
puts("  no mutation sites found (no padded operators in the SUT)");
                }
            }
#line 659 "std/mutation/module.ae"
            {
                int _ae_builder_ret = 0;
#line 659 "std/mutation/module.ae"
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt3, (const void*)_ae_dfc3);
#line 609 "std/mutation/module.ae"
list_free(survivors);
                }
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt2, (const void*)_ae_dfc2);
#line 607 "std/mutation/module.ae"
free(nocompile);
                }
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt1, (const void*)_ae_dfc1);
#line 605 "std/mutation/module.ae"
free(survived);
                }
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt0, (const void*)_ae_dfc0);
#line 603 "std/mutation/module.ae"
free(killed);
                }
                /* deferred */ aether_unwind_forget((const void*)&desc); aether_heap_str_free(desc); desc = NULL;
                /* deferred */ aether_unwind_forget((const void*)&bin); aether_heap_str_free(bin); bin = NULL;
                /* deferred */ aether_unwind_forget((const void*)&rerr); aether_heap_str_free(rerr); rerr = NULL;
                /* deferred */ aether_unwind_forget((const void*)&original); aether_heap_str_free(original); original = NULL;
                /* deferred */ aether_unwind_forget((const void*)&incl); aether_heap_str_free(incl); incl = NULL;
#line 659 "std/mutation/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 661 "std/mutation/module.ae"
int64_t score = _ae_div_i64((k * (int64_t)100), scored, "division_by_zero: division by zero at " "std/mutation/module.ae" ":661:23");
#line 662 "std/mutation/module.ae"
_aether_interp_print("  %lld/%lld mutants killed, mutation score %lld%%\n", (long long)k, (long long)scored, (long long)score);
#line 663 "std/mutation/module.ae"
if (nc > 0) {
        {
#line 664 "std/mutation/module.ae"
_aether_interp_print("  (%lld excluded: did not compile)\n", (long long)nc);
        }
    }
#line 666 "std/mutation/module.ae"
if (s > 0) {
        {
#line 667 "std/mutation/module.ae"
_aether_interp_print("  %lld survived (test gaps):\n", (long long)s);
#line 668 "std/mutation/module.ae"
int m = list_size(survivors);
#line 669 "std/mutation/module.ae"
int j = 0;
while (j < m) {
                {
#line 671 "std/mutation/module.ae"
                    _tuple_string_string _ae_tup5 = list_get_string(survivors, j);
                    { const char* _ae_tmp_old = desc; desc = _ae_tup5._0; aether_heap_str_free(_ae_tmp_old); }
                    if (_ae_tup5._1) aether_heap_str_free(_ae_tup5._1);
#line 672 "std/mutation/module.ae"
_aether_interp_print("    - %s\n", (const void*)(desc));
#line 673 "std/mutation/module.ae"
j = (j + 1);
                }
            }
        }
    }
#line 676 "std/mutation/module.ae"
    {
        int _ae_builder_ret = s;
#line 676 "std/mutation/module.ae"
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt3, (const void*)_ae_dfc3);
#line 609 "std/mutation/module.ae"
list_free(survivors);
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt2, (const void*)_ae_dfc2);
#line 607 "std/mutation/module.ae"
free(nocompile);
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt1, (const void*)_ae_dfc1);
#line 605 "std/mutation/module.ae"
free(survived);
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt0, (const void*)_ae_dfc0);
#line 603 "std/mutation/module.ae"
free(killed);
        }
        /* deferred */ aether_unwind_forget((const void*)&desc); aether_heap_str_free(desc); desc = NULL;
        /* deferred */ aether_unwind_forget((const void*)&bin); aether_heap_str_free(bin); bin = NULL;
        /* deferred */ aether_unwind_forget((const void*)&rerr); aether_heap_str_free(rerr); rerr = NULL;
        /* deferred */ aether_unwind_forget((const void*)&original); aether_heap_str_free(original); original = NULL;
        /* deferred */ aether_unwind_forget((const void*)&incl); aether_heap_str_free(incl); incl = NULL;
#line 676 "std/mutation/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt3, (const void*)_ae_dfc3);
#line 609 "std/mutation/module.ae"
list_free(survivors);
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt2, (const void*)_ae_dfc2);
#line 607 "std/mutation/module.ae"
free(nocompile);
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt1, (const void*)_ae_dfc1);
#line 605 "std/mutation/module.ae"
free(survived);
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt0, (const void*)_ae_dfc0);
#line 603 "std/mutation/module.ae"
free(killed);
    }
    /* deferred */ aether_unwind_forget((const void*)&desc); aether_heap_str_free(desc); desc = NULL;
    /* deferred */ aether_unwind_forget((const void*)&bin); aether_heap_str_free(bin); bin = NULL;
    /* deferred */ aether_unwind_forget((const void*)&rerr); aether_heap_str_free(rerr); rerr = NULL;
    /* deferred */ aether_unwind_forget((const void*)&original); aether_heap_str_free(original); original = NULL;
    /* deferred */ aether_unwind_forget((const void*)&incl); aether_heap_str_free(incl); incl = NULL;
}

#line 318 "std/os/module.ae"
static inline AETHER_MAYBE_UNUSED int os_args_count(void) {
#line 319 "std/os/module.ae"
    {
        int _ae_builder_ret = aether_args_count();
#line 319 "std/os/module.ae"
#line 319 "std/os/module.ae"
        return _ae_builder_ret;
    }
}

#line 325 "std/os/module.ae"
static inline AETHER_MAYBE_UNUSED const char* os_args_get(int index) {
    const char* raw = NULL;
    aether_unwind_track_str_place((const void*)&raw, NULL);
#line 326 "std/os/module.ae"
{ const char* _ae_new = aether_uniform_heap_str((const char*)(aether_args_get(index)), 0); const char* _ae_tmp_old = raw; raw = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 327 "std/os/module.ae"
if (raw == NULL) {
        {
#line 328 "std/os/module.ae"
            {
                const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 328 "std/os/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&raw); aether_heap_str_free(raw); raw = NULL;
#line 328 "std/os/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 330 "std/os/module.ae"
    {
        const char* _ae_builder_ret = (const char*)(aether_string_adopt(string_concat(raw, ((const char*)&_ae_slit_cbf29ce484222325))));
#line 330 "std/os/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&raw); aether_heap_str_free(raw); raw = NULL;
#line 330 "std/os/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&raw); aether_heap_str_free(raw); raw = NULL;
}

#line 761 "std/os/module.ae"
static inline AETHER_MAYBE_UNUSED _tuple_string_string_int_string os_run_full(const char* prog, void* argv, void* env, const char* stdin_data) {
_tuple_string_string_int_string _ae_ct11; 
#line 762 "std/os/module.ae"
    {
        _tuple_string_string_int_string _ae_builder_ret = (_ae_ct11 = os_run_full_raw(aether_string_data(prog), argv, env, aether_string_data(stdin_data), aether_string_length_inline(stdin_data)), _ae_ct11._3 = aether_uniform_heap_str(_ae_ct11._3, 0), _ae_ct11);
#line 762 "std/os/module.ae"
#line 762 "std/os/module.ae"
        return _ae_builder_ret;
    }
}

#line 1044 "std/os/module.ae"
static inline AETHER_MAYBE_UNUSED const char* os_temp_dir(void) {
    const char* s = NULL;
    aether_unwind_track_str_place((const void*)&s, NULL);
#line 1045 "std/os/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(os_temp_dir_raw())); const char* _ae_tmp_old = s; s = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 1046 "std/os/module.ae"
if (s == NULL) {
        {
#line 1047 "std/os/module.ae"
            {
                const char* _ae_builder_ret = ((const char*)&_ae_slit_7f7de39c4bcebddb);
#line 1047 "std/os/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&s); aether_heap_str_free(s); s = NULL;
#line 1047 "std/os/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1049 "std/os/module.ae"
    {
        const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(s), 0);
#line 1049 "std/os/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&s); aether_heap_str_free(s); s = NULL;
#line 1049 "std/os/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&s); aether_heap_str_free(s); s = NULL;
}

#line 1070 "std/os/module.ae"
static inline AETHER_MAYBE_UNUSED int os_getpid(void) {
#line 1071 "std/os/module.ae"
    {
        int _ae_builder_ret = os_getpid_raw();
#line 1071 "std/os/module.ae"
#line 1071 "std/os/module.ae"
        return _ae_builder_ret;
    }
}

#line 1165 "std/os/module.ae"
static inline AETHER_MAYBE_UNUSED const char* os_setenv(const char* name, const char* value) {
#line 1166 "std/os/module.ae"
int ok = io_setenv_raw(aether_string_data(name), aether_string_data(value));
#line 1167 "std/os/module.ae"
if (ok == 0) {
        {
#line 1168 "std/os/module.ae"
            {
                const char* _ae_builder_ret = ((const char*)&_ae_slit_eb818f5722690794);
#line 1168 "std/os/module.ae"
#line 1168 "std/os/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1170 "std/os/module.ae"
    {
        const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 1170 "std/os/module.ae"
#line 1170 "std/os/module.ae"
        return _ae_builder_ret;
    }
}

#line 1175 "std/os/module.ae"
static inline AETHER_MAYBE_UNUSED const char* os_unsetenv(const char* name) {
#line 1176 "std/os/module.ae"
int ok = io_unsetenv_raw(aether_string_data(name));
#line 1177 "std/os/module.ae"
if (ok == 0) {
        {
#line 1178 "std/os/module.ae"
            {
                const char* _ae_builder_ret = ((const char*)&_ae_slit_2336f721d59b3d61);
#line 1178 "std/os/module.ae"
#line 1178 "std/os/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1180 "std/os/module.ae"
    {
        const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 1180 "std/os/module.ae"
#line 1180 "std/os/module.ae"
        return _ae_builder_ret;
    }
}

// Import: std.strbuilder
#line 505 "std/fs/module.ae"
static inline AETHER_MAYBE_UNUSED _tuple_string_string fs_read(const char* path) {
    const char* content = NULL;
    const char* content_copy = NULL;
    aether_unwind_track_str_place((const void*)&content, NULL);
    aether_unwind_track_str_place((const void*)&content_copy, NULL);
#line 510 "std/fs/module.ae"
void* handle = file_open_raw(aether_string_data(path), "rb");
#line 511 "std/fs/module.ae"
if ((intptr_t)handle == 0) {
        {
#line 515 "std/fs/module.ae"
            {
                _tuple_string_string _ae_builder_ret = (_tuple_string_string){((const char*)&_ae_slit_cbf29ce484222325), aether_uniform_heap_str((const char*)(fs_error_message(aether_string_data(path), "cannot open file")), 0)};
#line 515 "std/fs/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&content_copy); aether_heap_str_free(content_copy); content_copy = NULL;
                /* deferred */ aether_unwind_forget((const void*)&content); aether_heap_str_free(content); content = NULL;
#line 515 "std/fs/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 517 "std/fs/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(file_read_all_raw(handle))); const char* _ae_tmp_old = content; content = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 518 "std/fs/module.ae"
if (content == 0) {
        {
#line 519 "std/fs/module.ae"
file_close_raw(handle);
#line 520 "std/fs/module.ae"
            {
                _tuple_string_string _ae_builder_ret = (_tuple_string_string){((const char*)&_ae_slit_cbf29ce484222325), aether_uniform_heap_str((const char*)(fs_error_message(aether_string_data(path), "cannot read file")), 0)};
#line 520 "std/fs/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&content_copy); aether_heap_str_free(content_copy); content_copy = NULL;
                /* deferred */ aether_unwind_forget((const void*)&content); aether_heap_str_free(content); content = NULL;
#line 520 "std/fs/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 522 "std/fs/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(string_concat(content, ((const char*)&_ae_slit_cbf29ce484222325)))); const char* _ae_tmp_old = content_copy; content_copy = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 523 "std/fs/module.ae"
file_close_raw(handle);
const char* _ae_mv12; 
#line 524 "std/fs/module.ae"
    {
        _tuple_string_string _ae_builder_ret = (_tuple_string_string){(_ae_mv12 = content_copy, content_copy = NULL, _ae_mv12), ((const char*)&_ae_slit_cbf29ce484222325)};
#line 524 "std/fs/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&content_copy); aether_heap_str_free(content_copy); content_copy = NULL;
        /* deferred */ aether_unwind_forget((const void*)&content); aether_heap_str_free(content); content = NULL;
#line 524 "std/fs/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&content_copy); aether_heap_str_free(content_copy); content_copy = NULL;
    /* deferred */ aether_unwind_forget((const void*)&content); aether_heap_str_free(content); content = NULL;
}

#line 529 "std/fs/module.ae"
static inline AETHER_MAYBE_UNUSED const char* fs_write(const char* path, const char* content) {
    const char* err = NULL;
    aether_unwind_track_str_place((const void*)&err, NULL);
#line 534 "std/fs/module.ae"
void* handle = file_open_raw(aether_string_data(path), "wb");
#line 535 "std/fs/module.ae"
if ((intptr_t)handle == 0) {
        {
#line 536 "std/fs/module.ae"
            {
                const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(fs_error_message(aether_string_data(path), "cannot open file for writing")), 0);
#line 536 "std/fs/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 536 "std/fs/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 538 "std/fs/module.ae"
int length = aether_string_length_inline(content);
#line 539 "std/fs/module.ae"
int ok = file_write_raw(handle, aether_string_data(content), length);
const char* _ae_mv13; 
#line 540 "std/fs/module.ae"
if (ok == 0) {
        {
#line 541 "std/fs/module.ae"
{ const char* _ae_new = aether_uniform_heap_str((const char*)(fs_error_message(aether_string_data(path), "write failed")), 0); const char* _ae_tmp_old = err; err = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 542 "std/fs/module.ae"
file_close_raw(handle);
#line 543 "std/fs/module.ae"
            {
                const char* _ae_builder_ret = (_ae_mv13 = err, err = NULL, _ae_mv13);
#line 543 "std/fs/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 543 "std/fs/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 545 "std/fs/module.ae"
int closed = file_close_raw(handle);
#line 546 "std/fs/module.ae"
if (closed < 0) {
        {
#line 547 "std/fs/module.ae"
            {
                const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(fs_error_message(aether_string_data(path), "close failed: buffered data was not written")), 0);
#line 547 "std/fs/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 547 "std/fs/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 549 "std/fs/module.ae"
    {
        const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 549 "std/fs/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 549 "std/fs/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
}

#line 553 "std/fs/module.ae"
static inline AETHER_MAYBE_UNUSED const char* fs_delete(const char* path) {
#line 554 "std/fs/module.ae"
int ok = file_delete_raw(aether_string_data(path));
#line 555 "std/fs/module.ae"
if (ok == 0) {
        {
#line 556 "std/fs/module.ae"
            {
                const char* _ae_builder_ret = ((const char*)&_ae_slit_a4bd59cabf640345);
#line 556 "std/fs/module.ae"
#line 556 "std/fs/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 558 "std/fs/module.ae"
    {
        const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 558 "std/fs/module.ae"
#line 558 "std/fs/module.ae"
        return _ae_builder_ret;
    }
}

#line 596 "std/fs/module.ae"
static inline AETHER_MAYBE_UNUSED int fs_exists(const char* path) {
#line 597 "std/fs/module.ae"
    {
        int _ae_builder_ret = fs_path_exists(aether_string_data(path));
#line 597 "std/fs/module.ae"
#line 597 "std/fs/module.ae"
        return _ae_builder_ret;
    }
}

#line 624 "std/fs/module.ae"
static inline AETHER_MAYBE_UNUSED const char* fs_delete_dir(const char* path) {
#line 625 "std/fs/module.ae"
int ok = dir_delete_raw(aether_string_data(path));
#line 626 "std/fs/module.ae"
if (ok == 0) {
        {
#line 627 "std/fs/module.ae"
            {
                const char* _ae_builder_ret = ((const char*)&_ae_slit_1c37595465e15fea);
#line 627 "std/fs/module.ae"
#line 627 "std/fs/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 629 "std/fs/module.ae"
    {
        const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 629 "std/fs/module.ae"
#line 629 "std/fs/module.ae"
        return _ae_builder_ret;
    }
}

#line 784 "std/fs/module.ae"
static inline AETHER_MAYBE_UNUSED _tuple_int_int_string fs_unlink(const char* path) {
_tuple_int_int_string _ae_ct14; 
#line 785 "std/fs/module.ae"
    {
        _tuple_int_int_string _ae_builder_ret = (_ae_ct14 = fs_unlink_raw(aether_string_data(path)), _ae_ct14._2 = aether_uniform_heap_str(_ae_ct14._2, 0), _ae_ct14);
#line 785 "std/fs/module.ae"
#line 785 "std/fs/module.ae"
        return _ae_builder_ret;
    }
}

#line 977 "std/fs/module.ae"
static inline AETHER_MAYBE_UNUSED _tuple_int_int64_t_int64_t_string fs_file_stat(const char* path) {
#line 978 "std/fs/module.ae"
int ok = fs_try_stat(aether_string_data(path));
#line 979 "std/fs/module.ae"
int kind = fs_get_stat_kind();
#line 980 "std/fs/module.ae"
int64_t size = fs_get_stat_size();
#line 981 "std/fs/module.ae"
int64_t mtime = fs_get_stat_mtime();
#line 982 "std/fs/module.ae"
if (ok != 0) {
        {
#line 983 "std/fs/module.ae"
            {
                _tuple_int_int64_t_int64_t_string _ae_builder_ret = (_tuple_int_int64_t_int64_t_string){kind, size, mtime, ((const char*)&_ae_slit_cbf29ce484222325)};
#line 983 "std/fs/module.ae"
#line 983 "std/fs/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 985 "std/fs/module.ae"
    {
        _tuple_int_int64_t_int64_t_string _ae_builder_ret = (_tuple_int_int64_t_int64_t_string){0, 0, 0, ((const char*)&_ae_slit_6df5d3096916e8fb)};
#line 985 "std/fs/module.ae"
#line 985 "std/fs/module.ae"
        return _ae_builder_ret;
    }
}

#line 1644 "std/fs/module.ae"
static inline AETHER_MAYBE_UNUSED int fs__is_dot_entry(const char* name) {
#line 1645 "std/fs/module.ae"
int n = aether_string_length_inline(name);
#line 1646 "std/fs/module.ae"
if (n == 1) {
        {
#line 1647 "std/fs/module.ae"
if (aether_string_char_at_inline(name, 0) == 46) {
                {
                    {
                        int _ae_builder_ret = 1;
#line 1647 "std/fs/module.ae"
#line 1647 "std/fs/module.ae"
                        return _ae_builder_ret;
                    }
                }
            }
        }
    }
#line 1649 "std/fs/module.ae"
if (n == 2) {
        {
#line 1650 "std/fs/module.ae"
if (aether_string_char_at_inline(name, 0) == 46) {
                {
#line 1651 "std/fs/module.ae"
if (aether_string_char_at_inline(name, 1) == 46) {
                        {
                            {
                                int _ae_builder_ret = 1;
#line 1651 "std/fs/module.ae"
#line 1651 "std/fs/module.ae"
                                return _ae_builder_ret;
                            }
                        }
                    }
                }
            }
        }
    }
#line 1654 "std/fs/module.ae"
    {
        int _ae_builder_ret = 0;
#line 1654 "std/fs/module.ae"
#line 1654 "std/fs/module.ae"
        return _ae_builder_ret;
    }
}

#line 1660 "std/fs/module.ae"
static AETHER_MAYBE_UNUSED const char* fs_remove_tree(const char* path) {
    const char* msg = NULL;
    const char* serr = NULL;
    const char* name = NULL;
    const char* child = NULL;
    const char* cerr = NULL;
    aether_unwind_track_str_place((const void*)&msg, NULL);
    aether_unwind_track_str_place((const void*)&serr, NULL);
    aether_unwind_track_str_place((const void*)&name, NULL);
    aether_unwind_track_str_place((const void*)&child, NULL);
    aether_unwind_track_str_place((const void*)&cerr, NULL);
const char* _ae_mv15; 
#line 1671 "std/fs/module.ae"
if (fs_is_symlink(aether_string_data(path)) == 1) {
        {
#line 1672 "std/fs/module.ae"
            _tuple_int_int_string _ae_tup6 = fs_unlink(path);
            int _ok = _ae_tup6._0; (void)_ok;
            int _kind = _ae_tup6._1; (void)_kind;
            { const char* _ae_tmp_old = msg; msg = _ae_tup6._2; aether_heap_str_free(_ae_tmp_old); }
#line 1673 "std/fs/module.ae"
            {
                const char* _ae_builder_ret = (_ae_mv15 = msg, msg = NULL, _ae_mv15);
#line 1673 "std/fs/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&cerr); aether_heap_str_free(cerr); cerr = NULL;
                /* deferred */ aether_unwind_forget((const void*)&child); aether_heap_str_free(child); child = NULL;
                /* deferred */ aether_unwind_forget((const void*)&name); aether_heap_str_free(name); name = NULL;
                /* deferred */ aether_unwind_forget((const void*)&serr); aether_heap_str_free(serr); serr = NULL;
                /* deferred */ aether_unwind_forget((const void*)&msg); aether_heap_str_free(msg); msg = NULL;
#line 1673 "std/fs/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1676 "std/fs/module.ae"
if (fs_path_exists(aether_string_data(path)) == 0) {
        {
            {
                const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 1676 "std/fs/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&cerr); aether_heap_str_free(cerr); cerr = NULL;
                /* deferred */ aether_unwind_forget((const void*)&child); aether_heap_str_free(child); child = NULL;
                /* deferred */ aether_unwind_forget((const void*)&name); aether_heap_str_free(name); name = NULL;
                /* deferred */ aether_unwind_forget((const void*)&serr); aether_heap_str_free(serr); serr = NULL;
                /* deferred */ aether_unwind_forget((const void*)&msg); aether_heap_str_free(msg); msg = NULL;
#line 1676 "std/fs/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1678 "std/fs/module.ae"
    _tuple_int_int64_t_int64_t_string _ae_tup7 = fs_file_stat(path);
    int k = _ae_tup7._0;
    int64_t _s = _ae_tup7._1; (void)_s;
    int64_t _m = _ae_tup7._2; (void)_m;
    { const char* _ae_tmp_old = serr; serr = _ae_tup7._3; aether_heap_str_free(_ae_tmp_old); }
#line 1679 "std/fs/module.ae"
if (aether_string_length_inline(serr) == 0) {
        {
#line 1680 "std/fs/module.ae"
if (k != ae_const_fs_STAT_KIND_DIR) {
                {
#line 1681 "std/fs/module.ae"
                    {
                        const char* _ae_builder_ret = (const char*)(fs_delete(path));
#line 1681 "std/fs/module.ae"
                        /* deferred */ aether_unwind_forget((const void*)&cerr); aether_heap_str_free(cerr); cerr = NULL;
                        /* deferred */ aether_unwind_forget((const void*)&child); aether_heap_str_free(child); child = NULL;
                        /* deferred */ aether_unwind_forget((const void*)&name); aether_heap_str_free(name); name = NULL;
                        /* deferred */ aether_unwind_forget((const void*)&serr); aether_heap_str_free(serr); serr = NULL;
                        /* deferred */ aether_unwind_forget((const void*)&msg); aether_heap_str_free(msg); msg = NULL;
#line 1681 "std/fs/module.ae"
                        return _ae_builder_ret;
                    }
                }
            }
        }
    }
#line 1686 "std/fs/module.ae"
void* lst = dir_list_raw(aether_string_data(path));
#line 1687 "std/fs/module.ae"
if (lst == NULL) {
        {
            {
                const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(dir_list_error(aether_string_data(path))), 0);
#line 1687 "std/fs/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&cerr); aether_heap_str_free(cerr); cerr = NULL;
                /* deferred */ aether_unwind_forget((const void*)&child); aether_heap_str_free(child); child = NULL;
                /* deferred */ aether_unwind_forget((const void*)&name); aether_heap_str_free(name); name = NULL;
                /* deferred */ aether_unwind_forget((const void*)&serr); aether_heap_str_free(serr); serr = NULL;
                /* deferred */ aether_unwind_forget((const void*)&msg); aether_heap_str_free(msg); msg = NULL;
#line 1687 "std/fs/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1688 "std/fs/module.ae"
if (lst != NULL) {
        {
#line 1689 "std/fs/module.ae"
int cnt = dir_list_count(lst);
#line 1690 "std/fs/module.ae"
int i = 0;
while (i < cnt) {
                {
#line 1692 "std/fs/module.ae"
{ const char* _ae_new = aether_uniform_heap_str((const char*)(dir_list_get(lst, i)), 0); const char* _ae_tmp_old = name; name = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 1693 "std/fs/module.ae"
i = (i + 1);
#line 1694 "std/fs/module.ae"
if (aether_string_length_inline(name) == 0) {
                        {
                            continue;
                        }
                    }
#line 1695 "std/fs/module.ae"
if (fs__is_dot_entry(name) == 1) {
                        {
                            continue;
                        }
                    }
#line 1696 "std/fs/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(path_join(aether_string_data(path), aether_string_data(name)))); const char* _ae_tmp_old = child; child = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 1697 "std/fs/module.ae"
{ const char* _ae_new = (const char*)(fs_remove_tree(child)); const char* _ae_tmp_old = cerr; cerr = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 1698 "std/fs/module.ae"
if (aether_string_length_inline(cerr) > 0) {
                        {
#line 1699 "std/fs/module.ae"
dir_list_free(lst);
#line 1700 "std/fs/module.ae"
                            {
                                const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(cerr), 0);
#line 1700 "std/fs/module.ae"
                                /* deferred */ aether_unwind_forget((const void*)&cerr); aether_heap_str_free(cerr); cerr = NULL;
                                /* deferred */ aether_unwind_forget((const void*)&child); aether_heap_str_free(child); child = NULL;
                                /* deferred */ aether_unwind_forget((const void*)&name); aether_heap_str_free(name); name = NULL;
                                /* deferred */ aether_unwind_forget((const void*)&serr); aether_heap_str_free(serr); serr = NULL;
                                /* deferred */ aether_unwind_forget((const void*)&msg); aether_heap_str_free(msg); msg = NULL;
#line 1700 "std/fs/module.ae"
                                return _ae_builder_ret;
                            }
                        }
                    }
                }
            }
#line 1703 "std/fs/module.ae"
dir_list_free(lst);
        }
    }
#line 1705 "std/fs/module.ae"
    {
        const char* _ae_builder_ret = (const char*)(fs_delete_dir(path));
#line 1705 "std/fs/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&cerr); aether_heap_str_free(cerr); cerr = NULL;
        /* deferred */ aether_unwind_forget((const void*)&child); aether_heap_str_free(child); child = NULL;
        /* deferred */ aether_unwind_forget((const void*)&name); aether_heap_str_free(name); name = NULL;
        /* deferred */ aether_unwind_forget((const void*)&serr); aether_heap_str_free(serr); serr = NULL;
        /* deferred */ aether_unwind_forget((const void*)&msg); aether_heap_str_free(msg); msg = NULL;
#line 1705 "std/fs/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&cerr); aether_heap_str_free(cerr); cerr = NULL;
    /* deferred */ aether_unwind_forget((const void*)&child); aether_heap_str_free(child); child = NULL;
    /* deferred */ aether_unwind_forget((const void*)&name); aether_heap_str_free(name); name = NULL;
    /* deferred */ aether_unwind_forget((const void*)&serr); aether_heap_str_free(serr); serr = NULL;
    /* deferred */ aether_unwind_forget((const void*)&msg); aether_heap_str_free(msg); msg = NULL;
}

#line 80 "std/list/module.ae"
static inline AETHER_MAYBE_UNUSED _tuple_string_string list_get_string(void* list, int index) {
#line 81 "std/list/module.ae"
if (list == NULL) {
        {
#line 82 "std/list/module.ae"
            {
                _tuple_string_string _ae_builder_ret = (_tuple_string_string){aether_uniform_heap_str((const char*)(NULL), 0), ((const char*)&_ae_slit_987b3535d2076c14)};
#line 82 "std/list/module.ae"
#line 82 "std/list/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 84 "std/list/module.ae"
if ((index < 0) || (index >= list_size(list))) {
        {
#line 85 "std/list/module.ae"
            {
                _tuple_string_string _ae_builder_ret = (_tuple_string_string){aether_uniform_heap_str((const char*)(NULL), 0), ((const char*)&_ae_slit_a8e0aadbc74149a1)};
#line 85 "std/list/module.ae"
#line 85 "std/list/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 87 "std/list/module.ae"
void* v = list_get_raw(list, index);
#line 88 "std/list/module.ae"
if (v == NULL) {
        {
#line 89 "std/list/module.ae"
            {
                _tuple_string_string _ae_builder_ret = (_tuple_string_string){aether_uniform_heap_str((const char*)(NULL), 0), ((const char*)&_ae_slit_cbf29ce484222325)};
#line 89 "std/list/module.ae"
#line 89 "std/list/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 91 "std/list/module.ae"
if (aether_string_is_string(v) == 0) {
        {
#line 92 "std/list/module.ae"
            {
                _tuple_string_string _ae_builder_ret = (_tuple_string_string){aether_uniform_heap_str((const char*)(NULL), 0), ((const char*)&_ae_slit_07605f1c8d2c9d62)};
#line 92 "std/list/module.ae"
#line 92 "std/list/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 94 "std/list/module.ae"
    {
        _tuple_string_string _ae_builder_ret = (_tuple_string_string){aether_uniform_heap_str((const char*)(v), 0), ((const char*)&_ae_slit_cbf29ce484222325)};
#line 94 "std/list/module.ae"
#line 94 "std/list/module.ae"
        return _ae_builder_ret;
    }
}

#ifdef ESP_PLATFORM
int main(int argc, char** argv);
void app_main(void) { static char* argv[] = { "aether", 0 }; (void)main(1, argv); }
#endif
int main(int argc, char** argv) {
    #ifdef _WIN32
    aether_console_init();
    #endif
    aether_args_init(argc, argv);
    aether_capsicum_autosandbox();
    
    const char* lib_dir = NULL;
    aether_unwind_track_str_place((const void*)&lib_dir, NULL);
_AE_C11_ONLY(const char* _ae_eo0;) char* _ae_ad_9; int _ae_ad_9_j; char* _ae_ad_10; int _ae_ad_10_j; int _ae_ad_r16;     {
#line 27 "examples/06-tooling/02-mutation/mutate.ae"
if (os_args_count() < 3) {
            {
#line 28 "examples/06-tooling/02-mutation/mutate.ae"
puts("usage: mutate <code.ae> <its_test.ae> [lib_dir]");
#line 29 "examples/06-tooling/02-mutation/mutate.ae"
{ int _ae_exit_code = (int)(2);
                /* deferred */ aether_unwind_forget((const void*)&lib_dir); aether_heap_str_free(lib_dir); lib_dir = NULL;
                exit(_ae_exit_code); }
            }
        }
#line 31 "examples/06-tooling/02-mutation/mutate.ae"
{ const char* _ae_new = ((const char*)&_ae_slit_cbf29ce484222325); const char* _ae_tmp_old = lib_dir; lib_dir = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 32 "examples/06-tooling/02-mutation/mutate.ae"
if (os_args_count() > 3) {
            {
#line 33 "examples/06-tooling/02-mutation/mutate.ae"
{ const char* _ae_new = (const char*)(os_args_get(3)); const char* _ae_tmp_old = lib_dir; lib_dir = _ae_new; aether_heap_str_free(_ae_tmp_old); }
            }
        }
#line 35 "examples/06-tooling/02-mutation/mutate.ae"
int survivors = _AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo0) (os_args_get(1)) _AE_SEQ_NEXT (_ae_ad_9 = (char*)(_ae_eo0), _ae_ad_9_j = aether_unwind_track_str_place((const void*)&_ae_ad_9, NULL), _ae_ad_10 = (char*)(os_args_get(2)), _ae_ad_10_j = aether_unwind_track_str_place((const void*)&_ae_ad_10, NULL), _ae_ad_r16 = mutation_run(_ae_eo0, _ae_ad_10, lib_dir), aether_unwind_forget_tok(_ae_ad_9_j, (const void*)&_ae_ad_9), aether_heap_str_free(_ae_ad_9), aether_unwind_forget_tok(_ae_ad_10_j, (const void*)&_ae_ad_10), aether_heap_str_free(_ae_ad_10), _ae_ad_r16) _AE_SEQ_CLOSE;
#line 36 "examples/06-tooling/02-mutation/mutate.ae"
if (survivors < 0) {
            {
#line 37 "examples/06-tooling/02-mutation/mutate.ae"
{ int _ae_exit_code = (int)(1);
                /* deferred */ aether_unwind_forget((const void*)&lib_dir); aether_heap_str_free(lib_dir); lib_dir = NULL;
                exit(_ae_exit_code); }
            }
        }
    }
    /* deferred */ aether_unwind_forget((const void*)&lib_dir); aether_heap_str_free(lib_dir); lib_dir = NULL;
    return aether_main_status(0);
}

// Deferred statements a panic runs (#2923)
static void _ae_defer_0(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* killed; memcpy(&killed, _ae_c[0], sizeof(killed));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&killed, sizeof(killed) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 603 "std/mutation/module.ae"
free(killed);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
static void _ae_defer_1(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* survived; memcpy(&survived, _ae_c[0], sizeof(survived));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&survived, sizeof(survived) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 605 "std/mutation/module.ae"
free(survived);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
static void _ae_defer_2(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* nocompile; memcpy(&nocompile, _ae_c[0], sizeof(nocompile));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&nocompile, sizeof(nocompile) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 607 "std/mutation/module.ae"
free(nocompile);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
static void _ae_defer_3(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* survivors; memcpy(&survivors, _ae_c[0], sizeof(survivors));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&survivors, sizeof(survivors) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 609 "std/mutation/module.ae"
list_free(survivors);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
