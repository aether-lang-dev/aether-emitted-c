// aether-include: std/string
// aether-include: std/os
// aether-include: std/file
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
static const char _ae_slit_cbf29ce484222325_bytes[] = "";
static const _AeStaticStr _ae_slit_cbf29ce484222325 = { 0xAE57C0DEu, 0x7FFFFFFF, 0, 1, (char*)_ae_slit_cbf29ce484222325_bytes };
static const char _ae_slit_0b355fde970b0df9_bytes[] = "passed";
static const _AeStaticStr _ae_slit_0b355fde970b0df9 = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_0b355fde970b0df9_bytes };
static const char _ae_slit_d7338946b42394f4_bytes[] = "failed";
static const _AeStaticStr _ae_slit_d7338946b42394f4 = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_d7338946b42394f4_bytes };
static const char _ae_slit_eee13c69133b70b7_bytes[] = "skipped";
static const _AeStaticStr _ae_slit_eee13c69133b70b7 = { 0xAE57C0DEu, 0x7FFFFFFF, 7, 8, (char*)_ae_slit_eee13c69133b70b7_bytes };
static const char _ae_slit_2bb3ea192be54d99_bytes[] = "its";
static const _AeStaticStr _ae_slit_2bb3ea192be54d99 = { 0xAE57C0DEu, 0x7FFFFFFF, 3, 4, (char*)_ae_slit_2bb3ea192be54d99_bytes };
static const char _ae_slit_25f434b3031abb04_bytes[] = "suites";
static const _AeStaticStr _ae_slit_25f434b3031abb04 = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_25f434b3031abb04_bytes };
static const char _ae_slit_9992aa51a4ec0d68_bytes[] = "str_copies";
static const _AeStaticStr _ae_slit_9992aa51a4ec0d68 = { 0xAE57C0DEu, 0x7FFFFFFF, 10, 11, (char*)_ae_slit_9992aa51a4ec0d68_bytes };
static const char _ae_slit_60ebf334cf4202a2_bytes[] = "current_it";
static const _AeStaticStr _ae_slit_60ebf334cf4202a2 = { 0xAE57C0DEu, 0x7FFFFFFF, 10, 11, (char*)_ae_slit_60ebf334cf4202a2_bytes };
static const char _ae_slit_ae41e6258bded6a2_bytes[] = "t_start_ns_str";
static const _AeStaticStr _ae_slit_ae41e6258bded6a2 = { 0xAE57C0DEu, 0x7FFFFFFF, 14, 15, (char*)_ae_slit_ae41e6258bded6a2_bytes };
static const char _ae_slit_c4bcadba8e631b86_bytes[] = "name";
static const _AeStaticStr _ae_slit_c4bcadba8e631b86 = { 0xAE57C0DEu, 0x7FFFFFFF, 4, 5, (char*)_ae_slit_c4bcadba8e631b86_bytes };
static const char _ae_slit_be7153fc698cd257_bytes[] = "befores";
static const _AeStaticStr _ae_slit_be7153fc698cd257 = { 0xAE57C0DEu, 0x7FFFFFFF, 7, 8, (char*)_ae_slit_be7153fc698cd257_bytes };
static const char _ae_slit_dbd2673a5e91a3ae_bytes[] = "afters";
static const _AeStaticStr _ae_slit_dbd2673a5e91a3ae = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_dbd2673a5e91a3ae_bytes };
static const char _ae_slit_08985107b541c5aa_bytes[] = "fw";
static const _AeStaticStr _ae_slit_08985107b541c5aa = { 0xAE57C0DEu, 0x7FFFFFFF, 2, 3, (char*)_ae_slit_08985107b541c5aa_bytes };
static const char _ae_slit_664c41d7f144ef5d_bytes[] = "parent";
static const _AeStaticStr _ae_slit_664c41d7f144ef5d = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_664c41d7f144ef5d_bytes };
static const char _ae_slit_07ff7c07b4c001f0_bytes[] = "32";
static const _AeStaticStr _ae_slit_07ff7c07b4c001f0 = { 0xAE57C0DEu, 0x7FFFFFFF, 2, 3, (char*)_ae_slit_07ff7c07b4c001f0_bytes };
static const char _ae_slit_73fa047f599376c0_bytes[] = "  ✓";
static const _AeStaticStr _ae_slit_73fa047f599376c0 = { 0xAE57C0DEu, 0x7FFFFFFF, 5, 6, (char*)_ae_slit_73fa047f599376c0_bytes };
static const char _ae_slit_af639d4c8601817f_bytes[] = " ";
static const _AeStaticStr _ae_slit_af639d4c8601817f = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af639d4c8601817f_bytes };
static const char _ae_slit_af63c74c8601c8dd_bytes[] = "\n";
static const _AeStaticStr _ae_slit_af63c74c8601c8dd = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63c74c8601c8dd_bytes };
static const char _ae_slit_07ff7f07b4c00709_bytes[] = "31";
static const _AeStaticStr _ae_slit_07ff7f07b4c00709 = { 0xAE57C0DEu, 0x7FFFFFFF, 2, 3, (char*)_ae_slit_07ff7f07b4c00709_bytes };
static const char _ae_slit_73fa087f59937d8c_bytes[] = "  ✗";
static const _AeStaticStr _ae_slit_73fa087f59937d8c = { 0xAE57C0DEu, 0x7FFFFFFF, 5, 6, (char*)_ae_slit_73fa087f59937d8c_bytes };
static const char _ae_slit_c4d5696d6cc12c2f_bytes[] = "status";
static const _AeStaticStr _ae_slit_c4d5696d6cc12c2f = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_c4d5696d6cc12c2f_bytes };
static const char _ae_slit_2c9f6785b31cebed_bytes[] = "FAIL";
static const _AeStaticStr _ae_slit_2c9f6785b31cebed = { 0xAE57C0DEu, 0x7FFFFFFF, 4, 5, (char*)_ae_slit_2c9f6785b31cebed_bytes };
static const char _ae_slit_17cc25194f234ff8_bytes[] = "PASS";
static const _AeStaticStr _ae_slit_17cc25194f234ff8 = { 0xAE57C0DEu, 0x7FFFFFFF, 4, 5, (char*)_ae_slit_17cc25194f234ff8_bytes };
static const char _ae_slit_21ae19449c5e4aed_bytes[] = "duration_ns_str";
static const _AeStaticStr _ae_slit_21ae19449c5e4aed = { 0xAE57C0DEu, 0x7FFFFFFF, 15, 16, (char*)_ae_slit_21ae19449c5e4aed_bytes };
static const char _ae_slit_1f2798d2286de6d1_bytes[] = "failure_message";
static const _AeStaticStr _ae_slit_1f2798d2286de6d1 = { 0xAE57C0DEu, 0x7FFFFFFF, 15, 16, (char*)_ae_slit_1f2798d2286de6d1_bytes };
static const char _ae_slit_98c504696fdea82f_bytes[] = "assertion";
static const _AeStaticStr _ae_slit_98c504696fdea82f = { 0xAE57C0DEu, 0x7FFFFFFF, 9, 10, (char*)_ae_slit_98c504696fdea82f_bytes };
static const char _ae_slit_07ff7d07b4c003a3_bytes[] = "33";
static const _AeStaticStr _ae_slit_07ff7d07b4c003a3 = { 0xAE57C0DEu, 0x7FFFFFFF, 2, 3, (char*)_ae_slit_07ff7d07b4c003a3_bytes };
static const char _ae_slit_56d7c0194448c8a2_bytes[] = "tap";
static const _AeStaticStr _ae_slit_56d7c0194448c8a2 = { 0xAE57C0DEu, 0x7FFFFFFF, 3, 4, (char*)_ae_slit_56d7c0194448c8a2_bytes };
static const char _ae_slit_d00dee394164836a_bytes[] = "aeocha";
static const _AeStaticStr _ae_slit_d00dee394164836a = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_d00dee394164836a_bytes };
static const char _ae_slit_d3e922dff9fa43a8_bytes[] = "aeocha-v1";
static const _AeStaticStr _ae_slit_d3e922dff9fa43a8 = { 0xAE57C0DEu, 0x7FFFFFFF, 9, 10, (char*)_ae_slit_d3e922dff9fa43a8_bytes };
static const char _ae_slit_5747476de67e1f80_bytes[] = "TAP version 13\n";
static const _AeStaticStr _ae_slit_5747476de67e1f80 = { 0xAE57C0DEu, 0x7FFFFFFF, 15, 16, (char*)_ae_slit_5747476de67e1f80_bytes };
static const char _ae_slit_1a19e31921d930bd_bytes[] = "ok ";
static const _AeStaticStr _ae_slit_1a19e31921d930bd = { 0xAE57C0DEu, 0x7FFFFFFF, 3, 4, (char*)_ae_slit_1a19e31921d930bd_bytes };
static const char _ae_slit_b2de9e3938271d48_bytes[] = "not ok ";
static const _AeStaticStr _ae_slit_b2de9e3938271d48 = { 0xAE57C0DEu, 0x7FFFFFFF, 7, 8, (char*)_ae_slit_b2de9e3938271d48_bytes };
static const char _ae_slit_c384e417ce8da282_bytes[] = " - ";
static const _AeStaticStr _ae_slit_c384e417ce8da282 = { 0xAE57C0DEu, 0x7FFFFFFF, 3, 4, (char*)_ae_slit_c384e417ce8da282_bytes };
static const char _ae_slit_d9a4d94a06eaa679_bytes[] = "  ---\n  message: ";
static const _AeStaticStr _ae_slit_d9a4d94a06eaa679 = { 0xAE57C0DEu, 0x7FFFFFFF, 17, 18, (char*)_ae_slit_d9a4d94a06eaa679_bytes };
static const char _ae_slit_4dc52db0e2dac449_bytes[] = "\n  ...\n";
static const _AeStaticStr _ae_slit_4dc52db0e2dac449 = { 0xAE57C0DEu, 0x7FFFFFFF, 7, 8, (char*)_ae_slit_4dc52db0e2dac449_bytes };
static const char _ae_slit_457d4d18182e3b68_bytes[] = "1..";
static const _AeStaticStr _ae_slit_457d4d18182e3b68 = { 0xAE57C0DEu, 0x7FFFFFFF, 3, 4, (char*)_ae_slit_457d4d18182e3b68_bytes };
static const char _ae_slit_af63c04c8601bcf8_bytes[] = "\r";
static const _AeStaticStr _ae_slit_af63c04c8601bcf8 = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63c04c8601bcf8_bytes };
static const char _ae_slit_af639e4c86018332_bytes[] = "#";
static const _AeStaticStr _ae_slit_af639e4c86018332 = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af639e4c86018332_bytes };
static const char _ae_slit_6f6ff01b9659cf9f_bytes[] = "＃";
static const _AeStaticStr _ae_slit_6f6ff01b9659cf9f = { 0xAE57C0DEu, 0x7FFFFFFF, 3, 4, (char*)_ae_slit_6f6ff01b9659cf9f_bytes };
static const char _ae_slit_af64114c8602469b_bytes[] = "\\";
static const _AeStaticStr _ae_slit_af64114c8602469b = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af64114c8602469b_bytes };
static const char _ae_slit_09502c07b5de4425_bytes[] = "\\\\";
static const _AeStaticStr _ae_slit_09502c07b5de4425 = { 0xAE57C0DEu, 0x7FFFFFFF, 2, 3, (char*)_ae_slit_09502c07b5de4425_bytes };
static const char _ae_slit_af639f4c860184e5_bytes[] = "\"";
static const _AeStaticStr _ae_slit_af639f4c860184e5 = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af639f4c860184e5_bytes };
static const char _ae_slit_09501e07b5de2c5b_bytes[] = "\\\"";
static const _AeStaticStr _ae_slit_09501e07b5de2c5b = { 0xAE57C0DEu, 0x7FFFFFFF, 2, 3, (char*)_ae_slit_09501e07b5de2c5b_bytes };
static const char _ae_slit_0b26e6e9c6c16f32_bytes[] = "null map";
static const _AeStaticStr _ae_slit_0b26e6e9c6c16f32 = { 0xAE57C0DEu, 0x7FFFFFFF, 8, 9, (char*)_ae_slit_0b26e6e9c6c16f32_bytes };
static const char _ae_slit_07605f1c8d2c9d62_bytes[] = "not a string";
static const _AeStaticStr _ae_slit_07605f1c8d2c9d62 = { 0xAE57C0DEu, 0x7FFFFFFF, 12, 13, (char*)_ae_slit_07605f1c8d2c9d62_bytes };
static const char _ae_slit_4efe33b5d6391ee6_bytes[] = "clamp_percent";
static const _AeStaticStr _ae_slit_4efe33b5d6391ee6 = { 0xAE57C0DEu, 0x7FFFFFFF, 13, 14, (char*)_ae_slit_4efe33b5d6391ee6_bytes };
static const char _ae_slit_bc433211f14afc4b_bytes[] = "keeps a percent in range";
static const _AeStaticStr _ae_slit_bc433211f14afc4b = { 0xAE57C0DEu, 0x7FFFFFFF, 24, 25, (char*)_ae_slit_bc433211f14afc4b_bytes };
static const char _ae_slit_07ee8007b4b19589_bytes[] = "40";
static const _AeStaticStr _ae_slit_07ee8007b4b19589 = { 0xAE57C0DEu, 0x7FFFFFFF, 2, 3, (char*)_ae_slit_07ee8007b4b19589_bytes };
static const char _ae_slit_3dd4f360875e39c3_bytes[] = "raises a negative one to 0";
static const _AeStaticStr _ae_slit_3dd4f360875e39c3 = { 0xAE57C0DEu, 0x7FFFFFFF, 26, 27, (char*)_ae_slit_3dd4f360875e39c3_bytes };
static const char _ae_slit_07d00f07b497d7f7_bytes[] = "-5";
static const _AeStaticStr _ae_slit_07d00f07b497d7f7 = { 0xAE57C0DEu, 0x7FFFFFFF, 2, 3, (char*)_ae_slit_07d00f07b497d7f7_bytes };
static const char _ae_slit_735ef08e10b21e96_bytes[] = "lowers one over 100 to 100";
static const _AeStaticStr _ae_slit_735ef08e10b21e96 = { 0xAE57C0DEu, 0x7FFFFFFF, 26, 27, (char*)_ae_slit_735ef08e10b21e96_bytes };
static const char _ae_slit_455ec518181456c1_bytes[] = "150";
static const _AeStaticStr _ae_slit_455ec518181456c1 = { 0xAE57C0DEu, 0x7FFFFFFF, 3, 4, (char*)_ae_slit_455ec518181456c1_bytes };
static const char _ae_slit_f74a76a458bf1fbb_bytes[] = "apply";
static const _AeStaticStr _ae_slit_f74a76a458bf1fbb = { 0xAE57C0DEu, 0x7FFFFFFF, 5, 6, (char*)_ae_slit_f74a76a458bf1fbb_bytes };
static const char _ae_slit_f4f1020538ee4a3c_bytes[] = "takes the percent off";
static const _AeStaticStr _ae_slit_f4f1020538ee4a3c = { 0xAE57C0DEu, 0x7FFFFFFF, 21, 22, (char*)_ae_slit_f4f1020538ee4a3c_bytes };
static const char _ae_slit_052d1ac7fd3a26d1_bytes[] = "25% of 1000";
static const _AeStaticStr _ae_slit_052d1ac7fd3a26d1 = { 0xAE57C0DEu, 0x7FFFFFFF, 11, 12, (char*)_ae_slit_052d1ac7fd3a26d1_bytes };
static const char _ae_slit_123bb68e949fc211_bytes[] = "rounds down to a whole cent";
static const _AeStaticStr _ae_slit_123bb68e949fc211 = { 0xAE57C0DEu, 0x7FFFFFFF, 27, 28, (char*)_ae_slit_123bb68e949fc211_bytes };
static const char _ae_slit_9c8847d54a5faf09_bytes[] = "10% of 999";
static const _AeStaticStr _ae_slit_9c8847d54a5faf09 = { 0xAE57C0DEu, 0x7FFFFFFF, 10, 11, (char*)_ae_slit_9c8847d54a5faf09_bytes };
static const char _ae_slit_351db4ac557b6d3e_bytes[] = "never goes below zero";
static const _AeStaticStr _ae_slit_351db4ac557b6d3e = { 0xAE57C0DEu, 0x7FFFFFFF, 21, 22, (char*)_ae_slit_351db4ac557b6d3e_bytes };
static const char _ae_slit_2455176fb50dd48d_bytes[] = "120% of 500";
static const _AeStaticStr _ae_slit_2455176fb50dd48d = { 0xAE57C0DEu, 0x7FFFFFFF, 11, 12, (char*)_ae_slit_2455176fb50dd48d_bytes };
typedef struct spec_IntSubject spec_IntSubject;
typedef struct spec_StrSubject spec_StrSubject;
typedef struct spec_FloatSubject spec_FloatSubject;
typedef struct os_LocalTime os_LocalTime;
typedef struct spec_IntSubject {
    int value;
    int negated;
} spec_IntSubject;

typedef struct spec_StrSubject {
    const char* value;
    int negated;
} spec_StrSubject;
static inline AETHER_MAYBE_UNUSED void _aether_drop_spec_StrSubject(spec_StrSubject* s) {
    if (!s) return;
    aether_heap_str_free(s->value); s->value = (const char*)0;
}
static inline AETHER_MAYBE_UNUSED void spec_StrSubject_publish(spec_StrSubject* s) {
    aether_string_publish(s->value);
}
static inline AETHER_MAYBE_UNUSED void _aether_heap_free_spec_StrSubject(spec_StrSubject* s) {
    if (!s) return;
    _aether_drop_spec_StrSubject(s);
    free(s);
}
static inline AETHER_MAYBE_UNUSED void _aether_store_spec_StrSubject(spec_StrSubject* dst, spec_StrSubject src) {
    spec_StrSubject old = *dst;
    *dst = src;
    _aether_drop_spec_StrSubject(&old);
}
static inline AETHER_MAYBE_UNUSED void _aether_vdrop_spec_StrSubject(spec_StrSubject volatile* s) {
    spec_StrSubject _ae_v = *s; _aether_drop_spec_StrSubject(&_ae_v); *s = _ae_v;
}
static inline AETHER_MAYBE_UNUSED void _aether_udrop_spec_StrSubject(const void* p) {
    _aether_vdrop_spec_StrSubject((spec_StrSubject volatile*)p);
}
static inline AETHER_MAYBE_UNUSED void _aether_vstore_spec_StrSubject(spec_StrSubject volatile* dst, spec_StrSubject src) {
    spec_StrSubject _ae_v = *dst; _aether_store_spec_StrSubject(&_ae_v, src); *dst = _ae_v;
}
static inline AETHER_MAYBE_UNUSED spec_StrSubject _aether_copy_spec_StrSubject(spec_StrSubject src) {
    src.value = aether_uniform_heap_str(src.value, 0);
    return src;
}
static inline AETHER_MAYBE_UNUSED void _aether_dup_each_spec_StrSubject(spec_StrSubject* into, spec_StrSubject const volatile* src, int n) {
    for (int _ae_g_k = 0; _ae_g_k < n; _ae_g_k++) into[_ae_g_k] = _aether_copy_spec_StrSubject(src[_ae_g_k]);
}
static inline AETHER_MAYBE_UNUSED spec_StrSubject _aether_move_spec_StrSubject(spec_StrSubject* s) {
    spec_StrSubject v = *s;
    s->value = (const char*)0;
    return v;
}
static inline AETHER_MAYBE_UNUSED spec_StrSubject _aether_volatile_move_spec_StrSubject(spec_StrSubject volatile* s) {
    spec_StrSubject v = *s; spec_StrSubject w = v; (void)_aether_move_spec_StrSubject(&w); *s = w; return v;
}
static inline AETHER_MAYBE_UNUSED void _aether_cell_drop_spec_StrSubject(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _aether_drop_spec_StrSubject((spec_StrSubject*)(void*)cell); free(h); }
}

typedef struct spec_FloatSubject {
    double value;
} spec_FloatSubject;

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

typedef struct { void* _0; int _1; } _tuple_ptr_int;
typedef struct { const char* _0; int _1; const char* _2; } _tuple_string_int_string;
typedef struct { int _0; int _1; const char* _2; } _tuple_int_int_string;
typedef struct { int _0; int _1; int _2; const char* _3; } _tuple_int_int_int_string;
typedef struct { int _0; const char* _1; } _tuple_int_string;
typedef struct { void* _0; const char* _1; } _tuple_ptr_string;
typedef struct { const char* _0; const char* _1; int _2; const char* _3; } _tuple_string_string_int_string;
typedef struct { const char* _0; const char* _1; } _tuple_string_string;
typedef struct { void* _0; int _1; int64_t _2; } _tuple_ptr_int_int64_t;

/* Ownership of composite values (#2921): retain and drop every part. */
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_string_string(_tuple_string_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_string_string(_tuple_string_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_string_string(_tuple_string_string* p);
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
// Forward declarations
static inline AETHER_MAYBE_UNUSED int spec__color_on(void);
static inline AETHER_MAYBE_UNUSED const char* spec__paint(const char*, const char*);
static inline AETHER_MAYBE_UNUSED void* spec_init(void);
static inline AETHER_MAYBE_UNUSED void* spec__suite_new(const char*, void*, void*);
static AETHER_MAYBE_UNUSED int spec__depth_of(void*);
static inline AETHER_MAYBE_UNUSED void* spec__fw_of(void*);
static AETHER_MAYBE_UNUSED void* spec_describe(void*, const char*);
static AETHER_MAYBE_UNUSED void spec__run_befores(void*);
static AETHER_MAYBE_UNUSED void spec__run_afters(void*);
static inline AETHER_MAYBE_UNUSED void spec_it(void*, const char*, _AeClosure);
static inline AETHER_MAYBE_UNUSED _tuple_ptr_int_int64_t spec__it_begin(void*, const char*);
static AETHER_MAYBE_UNUSED void spec__it_end(void*, const char*, void*, int, int64_t, int64_t);
static inline AETHER_MAYBE_UNUSED void spec_fail(const char*);
static inline AETHER_MAYBE_UNUSED const char* spec__label(const char*);
static inline AETHER_MAYBE_UNUSED void spec_assert_eq(int, int, const char*);
static inline AETHER_MAYBE_UNUSED void spec_expect_list_size(void*, int, const char*);
static AETHER_MAYBE_UNUSED void spec__teardown(void*);
static inline AETHER_MAYBE_UNUSED int spec_run_summary(void*);
static inline AETHER_MAYBE_UNUSED void spec__emit_report(void*, int, int, int);
static AETHER_MAYBE_UNUSED const char* spec__format_tap(void*);
static inline AETHER_MAYBE_UNUSED const char* spec__tap_escape(const char*);
static inline AETHER_MAYBE_UNUSED const char* spec__tap_yaml_scalar(const char*);
static inline AETHER_MAYBE_UNUSED const char* spec__format_aeocha_v1(void*, int, int, int);
static AETHER_MAYBE_UNUSED const char* spec__build_rows(void*, int);
static inline AETHER_MAYBE_UNUSED int discount_clamp_percent(int);
static inline AETHER_MAYBE_UNUSED int discount_apply(int, int);
static inline AETHER_MAYBE_UNUSED _tuple_string_string map_get_string(void*, const char*);
static inline AETHER_MAYBE_UNUSED void* strbuilder_new(int);
static inline AETHER_MAYBE_UNUSED int strbuilder_append(void*, const char*);
static inline AETHER_MAYBE_UNUSED int strbuilder_append_byte(void*, int);
static inline AETHER_MAYBE_UNUSED int strbuilder_append_int(void*, int);
static inline AETHER_MAYBE_UNUSED const char* strbuilder_finish(void*);
static inline AETHER_MAYBE_UNUSED int64_t os_now_monotonic_ns(void);
static inline AETHER_MAYBE_UNUSED const char* file_write(const char*, const char*);
static inline AETHER_MAYBE_UNUSED int io_is_terminal(int);

// Extern C function: free (libc-provided, declaration skipped)
// Extern C function: aether_note_failure
void aether_note_failure(int);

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

// Extern C function: map_new
void* map_new(void);

// Extern C function: map_put_raw
int map_put_raw(void*, const char*, void*);

// Extern C function: map_put
const char* map_put(void*, const char*, void*);

// Extern C function: map_put_string_owned
int map_put_string_owned(void*, const char*, void*);

// Extern C function: map_get_raw
void* map_get_raw(void*, const char*);

// Extern C function: map_has
int map_has(void*, const char*);

// Extern C function: map_remove
void map_remove(void*, const char*);

// Extern C function: map_size
int map_size(void*);

// Extern C function: map_clear
void map_clear(void*);

// Extern C function: map_free
void map_free(void*);

// Extern C function: map_keys_raw
void* map_keys_raw(void*);

// Extern C function: map_keys_free
void map_keys_free(void*);

// Extern C function: map_keys_size_raw
int map_keys_size_raw(void*);

// Extern C function: map_keys_get_raw
const char* map_keys_get_raw(void*, int);

// Extern C function: aether_string_is_string
int aether_string_is_string(void*);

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

// Extern C function: file_delete_raw
int file_delete_raw(const char*);

// Extern C function: file_size_raw
int64_t file_size_raw(const char*);

// Extern C function: file_fd_raw
int file_fd_raw(void*);

// Extern C function: string_concat
const char* string_concat(const char*, const char*);

// Extern C function: aether_string_length_inline (@c_import, header owns the prototype)
// Extern C function: fs_error_message
const char* fs_error_message(const char*, const char*);

// Extern C function: io_print
void io_print(const char*);

// Extern C function: io_print_line
void io_print_line(const char*);

// Extern C function: io_print_int
void io_print_int(int);

// Extern C function: io_print_float
void io_print_float(double);

// Extern C function: io_read_file_raw
const char* io_read_file_raw(const char*);

// Extern C function: io_write_file_raw
int io_write_file_raw(const char*, const char*);

// Extern C function: io_append_file_raw
int io_append_file_raw(const char*, const char*);

// Extern C function: io_file_exists
int io_file_exists(const char*);

// Extern C function: io_delete_file_raw
int io_delete_file_raw(const char*);

// Extern C function: io_file_info_raw
void* io_file_info_raw(const char*);

// Extern C function: io_file_info_free
void io_file_info_free(void*);

// Extern C function: io_getenv
const char* io_getenv(const char*);

// Extern C function: io_setenv_raw
int io_setenv_raw(const char*, const char*);

// Extern C function: io_unsetenv_raw
int io_unsetenv_raw(const char*);

// Extern C function: io_stderr_write_raw
int io_stderr_write_raw(const char*, int);

// Extern C function: io_stdout_write_raw
int io_stdout_write_raw(const char*, int);

// Extern C function: io_is_terminal_raw
int io_is_terminal_raw(int);

// Extern C function: io_perror_raw
void io_perror_raw(const char*);

// Extern C function: io_errno_message_raw
const char* io_errno_message_raw(void);

// Extern C function: io_fd_open_read_tuple
_tuple_int_string io_fd_open_read_tuple(const char*);

// Extern C function: io_fd_open_write_tuple
_tuple_int_string io_fd_open_write_tuple(const char*);

// Extern C function: io_fd_close_raw
const char* io_fd_close_raw(int);

// Extern C function: io_fd_write_n
int io_fd_write_n(int, void*, int);

// Extern C function: io_fd_read_n_tuple
_tuple_string_int_string io_fd_read_n_tuple(int, int);

// Extern C function: io_fd_read_into_raw
int io_fd_read_into_raw(int, void*, int);

// Extern C function: io_fd_read_line_tuple
_tuple_string_string io_fd_read_line_tuple(int);

// Extern C function: io_fd_read_line_status_tuple
_tuple_string_int_string io_fd_read_line_status_tuple(int);

// Extern C function: string_concat
const char* string_concat(const char*, const char*);

// Extern C function: io_set_echo_raw
_tuple_int_string io_set_echo_raw(int, int);

// Extern C function: free (libc-provided, declaration skipped)
// Extern C function: aether_string_length_inline (@c_import, header owns the prototype)
// Extern C function: aether_string_char_at_inline (@c_import, header owns the prototype)
// Extern C function: string_seq_cons_adopt
StringSeq* string_seq_cons_adopt(const char*, StringSeq*);

// Extern C function: aether_strbuilder_append_format
int aether_strbuilder_append_format(void*, const char*, ...);

// Extern C function: aether_string_length_inline (@c_import, header owns the prototype)
// Extern C function: aether_string_length_inline (@c_import, header owns the prototype)

static void* spec_current_fw = NULL;
static int spec_g_color = (-(1));
// Closure declarations
typedef struct {
    _AE_ENV_HEAD_FIELDS
    int _dummy;
} _closure_env_0;

static void _closure_env_0_teardown(void* _ae_p);
static AETHER_MAYBE_UNUSED void _closure_env_0_free(void* _ae_p) {
    if (!_ae_p) return;
    _closure_env_0* _ae_ce = (_closure_env_0*)_ae_p;
    if (atomic_fetch_sub_explicit(&_ae_ce->_ae_refs, 1, memory_order_acq_rel) != 1) return;
    _ae_ce->_ae_dtor = _closure_env_0_teardown;
    aether_teardown(_ae_p);
}

static void _closure_env_0_teardown(void* _ae_p) {
    _closure_env_0* _ae_ce = (_closure_env_0*)_ae_p;
    (void)_ae_ce;
    free(_ae_p);
}

static void _closure_fn_0(void* _ae_env_p);
typedef struct {
    _AE_ENV_HEAD_FIELDS
    int _dummy;
} _closure_env_1;

static void _closure_env_1_teardown(void* _ae_p);
static AETHER_MAYBE_UNUSED void _closure_env_1_free(void* _ae_p) {
    if (!_ae_p) return;
    _closure_env_1* _ae_ce = (_closure_env_1*)_ae_p;
    if (atomic_fetch_sub_explicit(&_ae_ce->_ae_refs, 1, memory_order_acq_rel) != 1) return;
    _ae_ce->_ae_dtor = _closure_env_1_teardown;
    aether_teardown(_ae_p);
}

static void _closure_env_1_teardown(void* _ae_p) {
    _closure_env_1* _ae_ce = (_closure_env_1*)_ae_p;
    (void)_ae_ce;
    free(_ae_p);
}

static void _closure_fn_1(void* _ae_env_p);
typedef struct {
    _AE_ENV_HEAD_FIELDS
    int _dummy;
} _closure_env_2;

static void _closure_env_2_teardown(void* _ae_p);
static AETHER_MAYBE_UNUSED void _closure_env_2_free(void* _ae_p) {
    if (!_ae_p) return;
    _closure_env_2* _ae_ce = (_closure_env_2*)_ae_p;
    if (atomic_fetch_sub_explicit(&_ae_ce->_ae_refs, 1, memory_order_acq_rel) != 1) return;
    _ae_ce->_ae_dtor = _closure_env_2_teardown;
    aether_teardown(_ae_p);
}

static void _closure_env_2_teardown(void* _ae_p) {
    _closure_env_2* _ae_ce = (_closure_env_2*)_ae_p;
    (void)_ae_ce;
    free(_ae_p);
}

static void _closure_fn_2(void* _ae_env_p);
typedef struct {
    _AE_ENV_HEAD_FIELDS
    int _dummy;
} _closure_env_3;

static void _closure_env_3_teardown(void* _ae_p);
static AETHER_MAYBE_UNUSED void _closure_env_3_free(void* _ae_p) {
    if (!_ae_p) return;
    _closure_env_3* _ae_ce = (_closure_env_3*)_ae_p;
    if (atomic_fetch_sub_explicit(&_ae_ce->_ae_refs, 1, memory_order_acq_rel) != 1) return;
    _ae_ce->_ae_dtor = _closure_env_3_teardown;
    aether_teardown(_ae_p);
}

static void _closure_env_3_teardown(void* _ae_p) {
    _closure_env_3* _ae_ce = (_closure_env_3*)_ae_p;
    (void)_ae_ce;
    free(_ae_p);
}

static void _closure_fn_3(void* _ae_env_p);
typedef struct {
    _AE_ENV_HEAD_FIELDS
    int _dummy;
} _closure_env_4;

static void _closure_env_4_teardown(void* _ae_p);
static AETHER_MAYBE_UNUSED void _closure_env_4_free(void* _ae_p) {
    if (!_ae_p) return;
    _closure_env_4* _ae_ce = (_closure_env_4*)_ae_p;
    if (atomic_fetch_sub_explicit(&_ae_ce->_ae_refs, 1, memory_order_acq_rel) != 1) return;
    _ae_ce->_ae_dtor = _closure_env_4_teardown;
    aether_teardown(_ae_p);
}

static void _closure_env_4_teardown(void* _ae_p) {
    _closure_env_4* _ae_ce = (_closure_env_4*)_ae_p;
    (void)_ae_ce;
    free(_ae_p);
}

static void _closure_fn_4(void* _ae_env_p);
typedef struct {
    _AE_ENV_HEAD_FIELDS
    int _dummy;
} _closure_env_5;

static void _closure_env_5_teardown(void* _ae_p);
static AETHER_MAYBE_UNUSED void _closure_env_5_free(void* _ae_p) {
    if (!_ae_p) return;
    _closure_env_5* _ae_ce = (_closure_env_5*)_ae_p;
    if (atomic_fetch_sub_explicit(&_ae_ce->_ae_refs, 1, memory_order_acq_rel) != 1) return;
    _ae_ce->_ae_dtor = _closure_env_5_teardown;
    aether_teardown(_ae_p);
}

static void _closure_env_5_teardown(void* _ae_p) {
    _closure_env_5* _ae_ce = (_closure_env_5*)_ae_p;
    (void)_ae_ce;
    free(_ae_p);
}

static void _closure_fn_5(void* _ae_env_p);

// Import: std.spec
// Import: discount
// Import: std.list
// Import: std.map
// Import: std.string
// Import: std.strbuilder
// Import: std.os
// Import: std.file
// Import: std.io
#line 130 "std/spec/module.ae"
static inline AETHER_MAYBE_UNUSED int spec__color_on(void) {
char* _ae_ad_0; int _ae_ad_0_j; int _ae_ad_r0; char* _ae_ad_1; int _ae_ad_1_j; int _ae_ad_r1; 
#line 131 "std/spec/module.ae"
if (spec_g_color < 0) {
        {
#line 132 "std/spec/module.ae"
if ((_ae_ad_0 = (char*)(aether_string_adopt(os_getenv("NO_COLOR"))), _ae_ad_0_j = aether_unwind_track_str_place((const void*)&_ae_ad_0, NULL), _ae_ad_r0 = (!string_equals(_ae_ad_0, ((const char*)&_ae_slit_cbf29ce484222325))), aether_unwind_forget_tok(_ae_ad_0_j, (const void*)&_ae_ad_0), aether_heap_str_free(_ae_ad_0), _ae_ad_r0)) {
                {
#line 133 "std/spec/module.ae"
                    spec_g_color = 0;
                }
#line 134 "std/spec/module.ae"
            } else {
if ((_ae_ad_1 = (char*)(aether_string_adopt(os_getenv("FORCE_COLOR"))), _ae_ad_1_j = aether_unwind_track_str_place((const void*)&_ae_ad_1, NULL), _ae_ad_r1 = (!string_equals(_ae_ad_1, ((const char*)&_ae_slit_cbf29ce484222325))), aether_unwind_forget_tok(_ae_ad_1_j, (const void*)&_ae_ad_1), aether_heap_str_free(_ae_ad_1), _ae_ad_r1)) {
                    {
#line 135 "std/spec/module.ae"
                        spec_g_color = 1;
                    }
#line 136 "std/spec/module.ae"
                } else {
if (io_is_terminal(1)) {
                        {
#line 137 "std/spec/module.ae"
                            spec_g_color = 1;
                        }
#line 138 "std/spec/module.ae"
                    } else {
                        {
#line 139 "std/spec/module.ae"
                            spec_g_color = 0;
                        }
                    }
                }
            }
        }
    }
#line 142 "std/spec/module.ae"
    {
        int _ae_builder_ret = spec_g_color;
#line 142 "std/spec/module.ae"
#line 142 "std/spec/module.ae"
        return _ae_builder_ret;
    }
}

#line 147 "std/spec/module.ae"
static inline AETHER_MAYBE_UNUSED const char* spec__paint(const char* code, const char* text) {
#line 148 "std/spec/module.ae"
if (spec__color_on() == 1) {
        {
#line 149 "std/spec/module.ae"
            {
                const char* _ae_builder_ret = (const char*)(_aether_interp("\033[%sm%s\033[0m", (const void*)(code), (const void*)(text)));
#line 149 "std/spec/module.ae"
#line 149 "std/spec/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 151 "std/spec/module.ae"
    {
        const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(text), 0);
#line 151 "std/spec/module.ae"
#line 151 "std/spec/module.ae"
        return _ae_builder_ret;
    }
}

#line 169 "std/spec/module.ae"
static inline AETHER_MAYBE_UNUSED void* spec_init(void) {
#line 170 "std/spec/module.ae"
void* fw = map_new();
#line 171 "std/spec/module.ae"
map_put_raw(fw, ((const char*)&_ae_slit_0b355fde970b0df9), 
#if AETHER_GCC_COMPAT
({ intptr_t* _ae_r = (intptr_t*)_aether_alloc(sizeof(intptr_t), 0, "out of memory allocating a ref"); *_ae_r = (intptr_t)(0); (void*)_ae_r; })
#else
_aether_ref_new((intptr_t)(0))
#endif
);
#line 172 "std/spec/module.ae"
map_put_raw(fw, ((const char*)&_ae_slit_d7338946b42394f4), 
#if AETHER_GCC_COMPAT
({ intptr_t* _ae_r = (intptr_t*)_aether_alloc(sizeof(intptr_t), 0, "out of memory allocating a ref"); *_ae_r = (intptr_t)(0); (void*)_ae_r; })
#else
_aether_ref_new((intptr_t)(0))
#endif
);
#line 173 "std/spec/module.ae"
map_put_raw(fw, ((const char*)&_ae_slit_eee13c69133b70b7), 
#if AETHER_GCC_COMPAT
({ intptr_t* _ae_r = (intptr_t*)_aether_alloc(sizeof(intptr_t), 0, "out of memory allocating a ref"); *_ae_r = (intptr_t)(0); (void*)_ae_r; })
#else
_aether_ref_new((intptr_t)(0))
#endif
);
#line 183 "std/spec/module.ae"
map_put_raw(fw, ((const char*)&_ae_slit_2bb3ea192be54d99), list_new());
#line 187 "std/spec/module.ae"
map_put_raw(fw, ((const char*)&_ae_slit_25f434b3031abb04), list_new());
#line 188 "std/spec/module.ae"
map_put_raw(fw, ((const char*)&_ae_slit_9992aa51a4ec0d68), list_new());
#line 189 "std/spec/module.ae"
map_put_raw(fw, ((const char*)&_ae_slit_60ebf334cf4202a2), NULL);
void* _ae_cc2; const char* _ae_ck3; void* _ae_cv4; 
#line 190 "std/spec/module.ae"
(_ae_cc2 = (void*)(fw), _ae_ck3 = (const char*)(((const char*)&_ae_slit_ae41e6258bded6a2)), _ae_cv4 = (void*)(const char*)(_aether_interp("%lld", (long long)os_now_monotonic_ns())), _aether_map_put_take(_ae_cc2, _ae_ck3, _ae_cv4));
#line 192 "std/spec/module.ae"
    spec_current_fw = fw;
#line 193 "std/spec/module.ae"
    {
        void* _ae_builder_ret = fw;
#line 193 "std/spec/module.ae"
#line 193 "std/spec/module.ae"
        return _ae_builder_ret;
    }
}

#line 208 "std/spec/module.ae"
static inline AETHER_MAYBE_UNUSED void* spec__suite_new(const char* name, void* fw, void* parent) {
#line 209 "std/spec/module.ae"
void* s = map_new();
void* _ae_cc5; const char* _ae_ck6; void* _ae_cv7; 
#line 210 "std/spec/module.ae"
(_ae_cc5 = (void*)(s), _ae_ck6 = (const char*)(((const char*)&_ae_slit_c4bcadba8e631b86)), _ae_cv7 = (void*)aether_uniform_heap_str((const char*)(name), 0), _aether_map_put_take(_ae_cc5, _ae_ck6, _ae_cv7));
#line 211 "std/spec/module.ae"
map_put_raw(s, ((const char*)&_ae_slit_be7153fc698cd257), list_new());
#line 212 "std/spec/module.ae"
map_put_raw(s, ((const char*)&_ae_slit_dbd2673a5e91a3ae), list_new());
#line 213 "std/spec/module.ae"
map_put_raw(s, ((const char*)&_ae_slit_08985107b541c5aa), fw);
#line 214 "std/spec/module.ae"
map_put_raw(s, ((const char*)&_ae_slit_664c41d7f144ef5d), parent);
#line 215 "std/spec/module.ae"
void* sl = map_get_raw(fw, ((const char*)&_ae_slit_25f434b3031abb04));
#line 216 "std/spec/module.ae"
list_add(sl, s);
#line 217 "std/spec/module.ae"
    {
        void* _ae_builder_ret = s;
#line 217 "std/spec/module.ae"
#line 217 "std/spec/module.ae"
        return _ae_builder_ret;
    }
}

#line 228 "std/spec/module.ae"
static AETHER_MAYBE_UNUSED int spec__depth_of(void* ctx) {
#line 229 "std/spec/module.ae"
int d = 0;
#line 230 "std/spec/module.ae"
void* c = ctx;
while (c != NULL) {
        {
#line 232 "std/spec/module.ae"
if (map_has(c, ((const char*)&_ae_slit_08985107b541c5aa)) != 1) {
                {
#line 233 "std/spec/module.ae"
                    break;
                }
            }
#line 235 "std/spec/module.ae"
d = (d + 1);
#line 236 "std/spec/module.ae"
c = map_get_raw(c, ((const char*)&_ae_slit_664c41d7f144ef5d));
        }
    }
#line 238 "std/spec/module.ae"
    {
        int _ae_builder_ret = d;
#line 238 "std/spec/module.ae"
#line 238 "std/spec/module.ae"
        return _ae_builder_ret;
    }
}

#line 244 "std/spec/module.ae"
static inline AETHER_MAYBE_UNUSED void* spec__fw_of(void* ctx) {
#line 245 "std/spec/module.ae"
if (map_has(ctx, ((const char*)&_ae_slit_08985107b541c5aa)) == 1) {
        {
#line 246 "std/spec/module.ae"
void* f = map_get_raw(ctx, ((const char*)&_ae_slit_08985107b541c5aa));
#line 247 "std/spec/module.ae"
            {
                void* _ae_builder_ret = f;
#line 247 "std/spec/module.ae"
#line 247 "std/spec/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 249 "std/spec/module.ae"
    {
        void* _ae_builder_ret = ctx;
#line 249 "std/spec/module.ae"
#line 249 "std/spec/module.ae"
        return _ae_builder_ret;
    }
}

#line 258 "std/spec/module.ae"
static AETHER_MAYBE_UNUSED void* spec_describe(void* _ctx, const char* description) {
#line 259 "std/spec/module.ae"
void* fw = spec__fw_of(_ctx);
#line 260 "std/spec/module.ae"
int d = spec__depth_of(_ctx);
    {
#line 261 "std/spec/module.ae"
int i = 0;
        for (; (i < d); ((i)++)) {
            {
aether_write_bytes(stdout, "  ", 2, 0);
fflush(stdout);
            }
        }
    }
#line 262 "std/spec/module.ae"
_aether_println_str(description);
#line 264 "std/spec/module.ae"
void* parent = NULL;
#line 265 "std/spec/module.ae"
if (map_has(_ctx, ((const char*)&_ae_slit_08985107b541c5aa)) == 1) {
        {
#line 266 "std/spec/module.ae"
parent = _ctx;
        }
    }
#line 268 "std/spec/module.ae"
    {
        void* _ae_builder_ret = spec__suite_new(description, fw, parent);
#line 268 "std/spec/module.ae"
#line 268 "std/spec/module.ae"
        return _ae_builder_ret;
    }
}

#line 293 "std/spec/module.ae"
static AETHER_MAYBE_UNUSED void spec__run_befores(void* s) {
#line 294 "std/spec/module.ae"
void* p = map_get_raw(s, ((const char*)&_ae_slit_664c41d7f144ef5d));
#line 295 "std/spec/module.ae"
if (p != NULL) {
        {
#line 296 "std/spec/module.ae"
spec__run_befores(p);
        }
    }
#line 298 "std/spec/module.ae"
void* befores = map_get_raw(s, ((const char*)&_ae_slit_be7153fc698cd257));
#line 299 "std/spec/module.ae"
int n = list_size(befores);
_AeClosure _ae_ad_2; int _ae_ad_2_j;     {
#line 300 "std/spec/module.ae"
int i = 0;
        for (; (i < n); ((i)++)) {
            {
#line 301 "std/spec/module.ae"
void* bh = list_get_raw(befores, i);
#line 302 "std/spec/module.ae"
(_ae_ad_2 = _aether_unbox_closure_owned(bh), _ae_ad_2_j = aether_unwind_track((const void*)&_ae_ad_2, _aether_closure_drop_unwind), ((_ae_ad_2.fn == (void(*)(void))_closure_fn_0) ? (void)((void(*)(void*))_ae_ad_2.fn)(_ae_ad_2.env) : ((_ae_ad_2.fn == (void(*)(void))_closure_fn_1) ? (void)((void(*)(void*))_ae_ad_2.fn)(_ae_ad_2.env) : ((_ae_ad_2.fn == (void(*)(void))_closure_fn_2) ? (void)((void(*)(void*))_ae_ad_2.fn)(_ae_ad_2.env) : ((_ae_ad_2.fn == (void(*)(void))_closure_fn_3) ? (void)((void(*)(void*))_ae_ad_2.fn)(_ae_ad_2.env) : ((_ae_ad_2.fn == (void(*)(void))_closure_fn_4) ? (void)((void(*)(void*))_ae_ad_2.fn)(_ae_ad_2.env) : ((_ae_ad_2.fn == (void(*)(void))_closure_fn_5) ? (void)((void(*)(void*))_ae_ad_2.fn)(_ae_ad_2.env) : (void)((int(*)(void*))_aether_callee_fn(_ae_ad_2.fn, "empty_closure_call: call through an empty closure at " "std/spec/module.ae" ":302:9"))(_ae_ad_2.env))))))), aether_unwind_forget_tok(_ae_ad_2_j, (const void*)&_ae_ad_2), _aether_closure_env_release(_ae_ad_2.env));
            }
        }
    }
}

#line 308 "std/spec/module.ae"
static AETHER_MAYBE_UNUSED void spec__run_afters(void* s) {
#line 309 "std/spec/module.ae"
void* afters = map_get_raw(s, ((const char*)&_ae_slit_dbd2673a5e91a3ae));
#line 310 "std/spec/module.ae"
int n = list_size(afters);
_AeClosure _ae_ad_3; int _ae_ad_3_j;     {
#line 311 "std/spec/module.ae"
int i = 0;
        for (; (i < n); ((i)++)) {
            {
#line 312 "std/spec/module.ae"
void* ah = list_get_raw(afters, i);
#line 313 "std/spec/module.ae"
(_ae_ad_3 = _aether_unbox_closure_owned(ah), _ae_ad_3_j = aether_unwind_track((const void*)&_ae_ad_3, _aether_closure_drop_unwind), ((_ae_ad_3.fn == (void(*)(void))_closure_fn_0) ? (void)((void(*)(void*))_ae_ad_3.fn)(_ae_ad_3.env) : ((_ae_ad_3.fn == (void(*)(void))_closure_fn_1) ? (void)((void(*)(void*))_ae_ad_3.fn)(_ae_ad_3.env) : ((_ae_ad_3.fn == (void(*)(void))_closure_fn_2) ? (void)((void(*)(void*))_ae_ad_3.fn)(_ae_ad_3.env) : ((_ae_ad_3.fn == (void(*)(void))_closure_fn_3) ? (void)((void(*)(void*))_ae_ad_3.fn)(_ae_ad_3.env) : ((_ae_ad_3.fn == (void(*)(void))_closure_fn_4) ? (void)((void(*)(void*))_ae_ad_3.fn)(_ae_ad_3.env) : ((_ae_ad_3.fn == (void(*)(void))_closure_fn_5) ? (void)((void(*)(void*))_ae_ad_3.fn)(_ae_ad_3.env) : (void)((int(*)(void*))_aether_callee_fn(_ae_ad_3.fn, "empty_closure_call: call through an empty closure at " "std/spec/module.ae" ":313:9"))(_ae_ad_3.env))))))), aether_unwind_forget_tok(_ae_ad_3_j, (const void*)&_ae_ad_3), _aether_closure_env_release(_ae_ad_3.env));
            }
        }
    }
#line 315 "std/spec/module.ae"
void* p = map_get_raw(s, ((const char*)&_ae_slit_664c41d7f144ef5d));
#line 316 "std/spec/module.ae"
if (p != NULL) {
        {
#line 317 "std/spec/module.ae"
spec__run_afters(p);
        }
    }
}

#line 328 "std/spec/module.ae"
static inline AETHER_MAYBE_UNUSED void spec_it(void* _ctx, const char* description, _AeClosure test_fn) {
#line 334 "std/spec/module.ae"
    _tuple_ptr_int_int64_t _ae_tup0 = spec__it_begin(_ctx, description);
    void* rec = _ae_tup0._0;
    int old_failed = _ae_tup0._1;
    int64_t t0 = _ae_tup0._2;
#line 335 "std/spec/module.ae"
((test_fn.fn == (void(*)(void))_closure_fn_0) ? (void)((void(*)(void*))test_fn.fn)(test_fn.env) : ((test_fn.fn == (void(*)(void))_closure_fn_1) ? (void)((void(*)(void*))test_fn.fn)(test_fn.env) : ((test_fn.fn == (void(*)(void))_closure_fn_2) ? (void)((void(*)(void*))test_fn.fn)(test_fn.env) : ((test_fn.fn == (void(*)(void))_closure_fn_3) ? (void)((void(*)(void*))test_fn.fn)(test_fn.env) : ((test_fn.fn == (void(*)(void))_closure_fn_4) ? (void)((void(*)(void*))test_fn.fn)(test_fn.env) : ((test_fn.fn == (void(*)(void))_closure_fn_5) ? (void)((void(*)(void*))test_fn.fn)(test_fn.env) : (void)((int(*)(void*))_aether_callee_fn(test_fn.fn, "empty_closure_call: call through an empty closure at " "std/spec/module.ae" ":335:5"))(test_fn.env)))))));
#line 336 "std/spec/module.ae"
spec__it_end(_ctx, description, rec, old_failed, t0, 0);
}

#line 461 "std/spec/module.ae"
static inline AETHER_MAYBE_UNUSED _tuple_ptr_int_int64_t spec__it_begin(void* _ctx, const char* description) {
#line 462 "std/spec/module.ae"
void* fw = spec__fw_of(_ctx);
#line 463 "std/spec/module.ae"
void* failed_ref = map_get_raw(fw, ((const char*)&_ae_slit_d7338946b42394f4));
#line 466 "std/spec/module.ae"
spec__run_befores(_ctx);
#line 475 "std/spec/module.ae"
void* it_rec = map_new();
void* _ae_cc8; const char* _ae_ck9; void* _ae_cv10; 
#line 476 "std/spec/module.ae"
(_ae_cc8 = (void*)(it_rec), _ae_ck9 = (const char*)(((const char*)&_ae_slit_c4bcadba8e631b86)), _ae_cv10 = (void*)aether_uniform_heap_str((const char*)(description), 0), _aether_map_put_take(_ae_cc8, _ae_ck9, _ae_cv10));
#line 477 "std/spec/module.ae"
map_put_raw(fw, ((const char*)&_ae_slit_60ebf334cf4202a2), it_rec);
#line 481 "std/spec/module.ae"
int64_t t_start_ns = os_now_monotonic_ns();
#line 482 "std/spec/module.ae"
int64_t old_failed = (*(intptr_t*)failed_ref);
#line 483 "std/spec/module.ae"
    {
        _tuple_ptr_int_int64_t _ae_builder_ret = (_tuple_ptr_int_int64_t){it_rec, old_failed, t_start_ns};
#line 483 "std/spec/module.ae"
#line 483 "std/spec/module.ae"
        return _ae_builder_ret;
    }
}

#line 487 "std/spec/module.ae"
static AETHER_MAYBE_UNUSED void spec__it_end(void* _ctx, const char* description, void* it_rec, int old_failed, int64_t t_start_ns, int64_t budget_ns) {
    const char* mark = NULL;
    aether_unwind_track_str_place((const void*)&mark, NULL);
#line 488 "std/spec/module.ae"
void* fw = spec__fw_of(_ctx);
#line 489 "std/spec/module.ae"
void* passed_ref = map_get_raw(fw, ((const char*)&_ae_slit_0b355fde970b0df9));
#line 490 "std/spec/module.ae"
void* failed_ref = map_get_raw(fw, ((const char*)&_ae_slit_d7338946b42394f4));
#line 491 "std/spec/module.ae"
void* its_list = map_get_raw(fw, ((const char*)&_ae_slit_2bb3ea192be54d99));
#line 492 "std/spec/module.ae"
int64_t t_end_ns = os_now_monotonic_ns();
#line 493 "std/spec/module.ae"
int64_t elapsed_ns = (t_end_ns - t_start_ns);
char* _ae_ad_4; int _ae_ad_4_j; 
#line 499 "std/spec/module.ae"
if (budget_ns > 0) {
        {
#line 500 "std/spec/module.ae"
if (elapsed_ns >= budget_ns) {
                {
#line 501 "std/spec/module.ae"
int64_t elapsed_ms = (elapsed_ns / (int64_t)1000000);
#line 502 "std/spec/module.ae"
int64_t budget_ms = (budget_ns / (int64_t)1000000);
#line 503 "std/spec/module.ae"
(_ae_ad_4 = (char*)(_aether_interp("%s: exceeded time budget: %lldms >= %lldms", (const void*)(description), (long long)elapsed_ms, (long long)budget_ms)), _ae_ad_4_j = aether_unwind_track_str_place((const void*)&_ae_ad_4, NULL), spec_fail(_ae_ad_4), aether_unwind_forget_tok(_ae_ad_4_j, (const void*)&_ae_ad_4), aether_heap_str_free(_ae_ad_4));
                }
            }
        }
    }
#line 509 "std/spec/module.ae"
map_put_raw(fw, ((const char*)&_ae_slit_60ebf334cf4202a2), NULL);
#line 512 "std/spec/module.ae"
int d = spec__depth_of(_ctx);
    {
#line 513 "std/spec/module.ae"
int i = 0;
        for (; (i < d); ((i)++)) {
            {
aether_write_bytes(stdout, "  ", 2, 0);
fflush(stdout);
            }
        }
    }
#line 514 "std/spec/module.ae"
int is_fail = 0;
#line 515 "std/spec/module.ae"
if ((*(intptr_t*)failed_ref) == old_failed) {
        {
#line 516 "std/spec/module.ae"
{ const char* _ae_new = (const char*)(spec__paint(((const char*)&_ae_slit_07ff7c07b4c001f0), ((const char*)&_ae_slit_73fa047f599376c0))); const char* _ae_tmp_old = mark; mark = _ae_new; aether_heap_str_free(_ae_tmp_old); }
_aether_interp_print("%s %s\n", (const void*)(mark), (const void*)(description));
fflush(stdout);
#line 518 "std/spec/module.ae"
(*(intptr_t*)passed_ref = (intptr_t)(((*(intptr_t*)passed_ref) + (int64_t)1)));
        }
#line 519 "std/spec/module.ae"
    } else {
        {
#line 520 "std/spec/module.ae"
{ const char* _ae_new = (const char*)(spec__paint(((const char*)&_ae_slit_07ff7f07b4c00709), ((const char*)&_ae_slit_73fa087f59937d8c))); const char* _ae_tmp_old = mark; mark = _ae_new; aether_heap_str_free(_ae_tmp_old); }
_aether_interp_print("%s %s\n", (const void*)(mark), (const void*)(description));
fflush(stdout);
#line 522 "std/spec/module.ae"
is_fail = 1;
        }
    }
void* _ae_cc11; const char* _ae_ck12; void* _ae_cv13; void* _ae_cc14; const char* _ae_ck15; void* _ae_cv16; 
#line 526 "std/spec/module.ae"
if (is_fail == 1) {
        {
#line 527 "std/spec/module.ae"
(_ae_cc11 = (void*)(it_rec), _ae_ck12 = (const char*)(((const char*)&_ae_slit_c4d5696d6cc12c2f)), _ae_cv13 = (void*)((const char*)&_ae_slit_2c9f6785b31cebed), _aether_map_put_take(_ae_cc11, _ae_ck12, _ae_cv13));
        }
#line 528 "std/spec/module.ae"
    } else {
        {
#line 529 "std/spec/module.ae"
(_ae_cc14 = (void*)(it_rec), _ae_ck15 = (const char*)(((const char*)&_ae_slit_c4d5696d6cc12c2f)), _ae_cv16 = (void*)((const char*)&_ae_slit_17cc25194f234ff8), _aether_map_put_take(_ae_cc14, _ae_ck15, _ae_cv16));
        }
    }
void* _ae_cc17; const char* _ae_ck18; void* _ae_cv19; 
#line 535 "std/spec/module.ae"
(_ae_cc17 = (void*)(it_rec), _ae_ck18 = (const char*)(((const char*)&_ae_slit_21ae19449c5e4aed)), _ae_cv19 = (void*)(const char*)(_aether_interp("%lld", (long long)elapsed_ns)), _aether_map_put_take(_ae_cc17, _ae_ck18, _ae_cv19));
#line 536 "std/spec/module.ae"
list_add(its_list, it_rec);
#line 539 "std/spec/module.ae"
spec__run_afters(_ctx);
    /* deferred */ aether_unwind_forget((const void*)&mark); aether_heap_str_free(mark); mark = NULL;
}

#line 555 "std/spec/module.ae"
static inline AETHER_MAYBE_UNUSED void spec_fail(const char* msg) {
#line 556 "std/spec/module.ae"
void* failed_ref = map_get_raw(spec_current_fw, ((const char*)&_ae_slit_d7338946b42394f4));
char* _ae_ad_5; char* _ae_ad_6; int _ae_ad_6_j; const char* _ae_ad_r20; int _ae_ad_5_j; 
#line 557 "std/spec/module.ae"
(_ae_ad_5 = (char*)((_ae_ad_6 = (char*)(_aether_interp("      FAIL: %s", (const void*)(msg))), _ae_ad_6_j = aether_unwind_track_str_place((const void*)&_ae_ad_6, NULL), _ae_ad_r20 = spec__paint(((const char*)&_ae_slit_07ff7f07b4c00709), _ae_ad_6), aether_unwind_forget_tok(_ae_ad_6_j, (const void*)&_ae_ad_6), aether_heap_str_free(_ae_ad_6), _ae_ad_r20)), _ae_ad_5_j = aether_unwind_track_str_place((const void*)&_ae_ad_5, NULL), _aether_println_str(_ae_ad_5), aether_unwind_forget_tok(_ae_ad_5_j, (const void*)&_ae_ad_5), aether_heap_str_free(_ae_ad_5));
#line 558 "std/spec/module.ae"
(*(intptr_t*)failed_ref = (intptr_t)(((*(intptr_t*)failed_ref) + (int64_t)1)));
#line 567 "std/spec/module.ae"
void* cur = map_get_raw(spec_current_fw, ((const char*)&_ae_slit_60ebf334cf4202a2));
void* _ae_cc21; const char* _ae_ck22; void* _ae_cv23; 
#line 568 "std/spec/module.ae"
if (cur != NULL) {
        {
#line 569 "std/spec/module.ae"
if (map_has(cur, ((const char*)&_ae_slit_1f2798d2286de6d1)) == 0) {
                {
#line 570 "std/spec/module.ae"
(_ae_cc21 = (void*)(cur), _ae_ck22 = (const char*)(((const char*)&_ae_slit_1f2798d2286de6d1)), _ae_cv23 = (void*)aether_uniform_heap_str((const char*)(msg), 0), _aether_map_put_take(_ae_cc21, _ae_ck22, _ae_cv23));
                }
            }
        }
    }
}

#line 582 "std/spec/module.ae"
static inline AETHER_MAYBE_UNUSED const char* spec__label(const char* msg) {
#line 583 "std/spec/module.ae"
if (string_equals(msg, ((const char*)&_ae_slit_cbf29ce484222325)) == 0) {
        {
            {
                const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(msg), 0);
#line 583 "std/spec/module.ae"
#line 583 "std/spec/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 584 "std/spec/module.ae"
if (spec_current_fw != NULL) {
        {
#line 585 "std/spec/module.ae"
void* cur = map_get_raw(spec_current_fw, ((const char*)&_ae_slit_60ebf334cf4202a2));
#line 586 "std/spec/module.ae"
if (cur != NULL) {
                {
#line 587 "std/spec/module.ae"
void* name = map_get_raw(cur, ((const char*)&_ae_slit_c4bcadba8e631b86));
#line 588 "std/spec/module.ae"
if (name != NULL) {
                        {
                            {
                                const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(name), 0);
#line 588 "std/spec/module.ae"
#line 588 "std/spec/module.ae"
                                return _ae_builder_ret;
                            }
                        }
                    }
                }
            }
        }
    }
#line 591 "std/spec/module.ae"
    {
        const char* _ae_builder_ret = ((const char*)&_ae_slit_98c504696fdea82f);
#line 591 "std/spec/module.ae"
#line 591 "std/spec/module.ae"
        return _ae_builder_ret;
    }
}

#line 606 "std/spec/module.ae"
static inline AETHER_MAYBE_UNUSED void spec_assert_eq(int actual, int expected, const char* msg) {
char* _ae_ad_7; const char* _ae_ad_8; int _ae_ad_9; int _ae_ad_10; const char* _ae_it_r24; int _ae_ad_7_j; 
#line 607 "std/spec/module.ae"
if (actual != expected) {
        {
#line 608 "std/spec/module.ae"
(_ae_ad_7 = (char*)((_ae_ad_8 = (const char*)(spec__label(msg)), _ae_ad_9 = (int)(expected), _ae_ad_10 = (int)(actual), _ae_it_r24 = _aether_interp("%s: expected %d, got %d", (const void*)(_ae_ad_8), (int)_ae_ad_9, (int)_ae_ad_10), aether_heap_str_free(_ae_ad_8), _ae_it_r24)), _ae_ad_7_j = aether_unwind_track_str_place((const void*)&_ae_ad_7, NULL), spec_fail(_ae_ad_7), aether_unwind_forget_tok(_ae_ad_7_j, (const void*)&_ae_ad_7), aether_heap_str_free(_ae_ad_7));
        }
    }
}

#line 1025 "std/spec/module.ae"
static inline AETHER_MAYBE_UNUSED void spec_expect_list_size(void* xs, int want, const char* msg) {
#line 1026 "std/spec/module.ae"
int n = list_size(xs);
char* _ae_ad_11; int _ae_ad_11_j; 
#line 1027 "std/spec/module.ae"
if (n != want) {
        {
#line 1028 "std/spec/module.ae"
(_ae_ad_11 = (char*)(_aether_interp("%s: expected %d items, got %d", (const void*)(msg), (int)want, (int)n)), _ae_ad_11_j = aether_unwind_track_str_place((const void*)&_ae_ad_11, NULL), spec_fail(_ae_ad_11), aether_unwind_forget_tok(_ae_ad_11_j, (const void*)&_ae_ad_11), aether_heap_str_free(_ae_ad_11));
        }
    }
}

#line 1115 "std/spec/module.ae"
static AETHER_MAYBE_UNUSED void spec__teardown(void* fw) {
#line 1116 "std/spec/module.ae"
void* suites = map_get_raw(fw, ((const char*)&_ae_slit_25f434b3031abb04));
#line 1117 "std/spec/module.ae"
int ns = list_size(suites);
#line 1118 "std/spec/module.ae"
int i = 0;
    void* s = NULL;
while (i < ns) {
        {
#line 1120 "std/spec/module.ae"
s = list_get_raw(suites, i);
#line 1126 "std/spec/module.ae"
list_free(map_get_raw(s, ((const char*)&_ae_slit_be7153fc698cd257)));
#line 1127 "std/spec/module.ae"
list_free(map_get_raw(s, ((const char*)&_ae_slit_dbd2673a5e91a3ae)));
#line 1128 "std/spec/module.ae"
map_free(s);
#line 1129 "std/spec/module.ae"
list_set(suites, i, NULL);
#line 1130 "std/spec/module.ae"
i = (i + 1);
        }
    }
#line 1132 "std/spec/module.ae"
list_free(suites);
#line 1134 "std/spec/module.ae"
void* its = map_get_raw(fw, ((const char*)&_ae_slit_2bb3ea192be54d99));
#line 1135 "std/spec/module.ae"
int ni = list_size(its);
#line 1136 "std/spec/module.ae"
i = 0;
while (i < ni) {
        {
#line 1138 "std/spec/module.ae"
map_free(list_get_raw(its, i));
#line 1139 "std/spec/module.ae"
list_set(its, i, NULL);
#line 1140 "std/spec/module.ae"
i = (i + 1);
        }
    }
#line 1142 "std/spec/module.ae"
list_free(its);
#line 1146 "std/spec/module.ae"
list_free(map_get_raw(fw, ((const char*)&_ae_slit_9992aa51a4ec0d68)));
#line 1148 "std/spec/module.ae"
map_free(fw);
#line 1149 "std/spec/module.ae"
    spec_current_fw = NULL;
}

#line 1152 "std/spec/module.ae"
static inline AETHER_MAYBE_UNUSED int spec_run_summary(void* fw) {
#line 1153 "std/spec/module.ae"
void* passed_ref = map_get_raw(fw, ((const char*)&_ae_slit_0b355fde970b0df9));
#line 1154 "std/spec/module.ae"
void* failed_ref = map_get_raw(fw, ((const char*)&_ae_slit_d7338946b42394f4));
#line 1155 "std/spec/module.ae"
void* skipped_ref = map_get_raw(fw, ((const char*)&_ae_slit_eee13c69133b70b7));
#line 1156 "std/spec/module.ae"
int64_t passed = (*(intptr_t*)passed_ref);
#line 1157 "std/spec/module.ae"
int64_t failed = (*(intptr_t*)failed_ref);
#line 1158 "std/spec/module.ae"
int64_t skipped = (*(intptr_t*)skipped_ref);
#line 1160 "std/spec/module.ae"
puts("");
char* _ae_ad_12; char* _ae_ad_13; int _ae_ad_13_j; const char* _ae_ad_r25; int _ae_ad_12_j; char* _ae_ad_14; char* _ae_ad_15; int _ae_ad_15_j; const char* _ae_ad_r26; int _ae_ad_14_j; char* _ae_ad_16; char* _ae_ad_17; int _ae_ad_17_j; const char* _ae_ad_r27; int _ae_ad_16_j; 
#line 1161 "std/spec/module.ae"
if (failed == 0) {
        {
#line 1162 "std/spec/module.ae"
(_ae_ad_12 = (char*)((_ae_ad_13 = (char*)(_aether_interp("  %lld passing", (long long)passed)), _ae_ad_13_j = aether_unwind_track_str_place((const void*)&_ae_ad_13, NULL), _ae_ad_r25 = spec__paint(((const char*)&_ae_slit_07ff7c07b4c001f0), _ae_ad_13), aether_unwind_forget_tok(_ae_ad_13_j, (const void*)&_ae_ad_13), aether_heap_str_free(_ae_ad_13), _ae_ad_r25)), _ae_ad_12_j = aether_unwind_track_str_place((const void*)&_ae_ad_12, NULL), _aether_println_str(_ae_ad_12), aether_unwind_forget_tok(_ae_ad_12_j, (const void*)&_ae_ad_12), aether_heap_str_free(_ae_ad_12));
        }
#line 1163 "std/spec/module.ae"
    } else {
        {
#line 1164 "std/spec/module.ae"
(_ae_ad_14 = (char*)((_ae_ad_15 = (char*)(_aether_interp("  %lld passing", (long long)passed)), _ae_ad_15_j = aether_unwind_track_str_place((const void*)&_ae_ad_15, NULL), _ae_ad_r26 = spec__paint(((const char*)&_ae_slit_07ff7c07b4c001f0), _ae_ad_15), aether_unwind_forget_tok(_ae_ad_15_j, (const void*)&_ae_ad_15), aether_heap_str_free(_ae_ad_15), _ae_ad_r26)), _ae_ad_14_j = aether_unwind_track_str_place((const void*)&_ae_ad_14, NULL), _aether_println_str(_ae_ad_14), aether_unwind_forget_tok(_ae_ad_14_j, (const void*)&_ae_ad_14), aether_heap_str_free(_ae_ad_14));
#line 1165 "std/spec/module.ae"
(_ae_ad_16 = (char*)((_ae_ad_17 = (char*)(_aether_interp("  %lld failing", (long long)failed)), _ae_ad_17_j = aether_unwind_track_str_place((const void*)&_ae_ad_17, NULL), _ae_ad_r27 = spec__paint(((const char*)&_ae_slit_07ff7f07b4c00709), _ae_ad_17), aether_unwind_forget_tok(_ae_ad_17_j, (const void*)&_ae_ad_17), aether_heap_str_free(_ae_ad_17), _ae_ad_r27)), _ae_ad_16_j = aether_unwind_track_str_place((const void*)&_ae_ad_16, NULL), _aether_println_str(_ae_ad_16), aether_unwind_forget_tok(_ae_ad_16_j, (const void*)&_ae_ad_16), aether_heap_str_free(_ae_ad_16));
        }
    }
char* _ae_ad_18; char* _ae_ad_19; int _ae_ad_19_j; const char* _ae_ad_r28; int _ae_ad_18_j; 
#line 1171 "std/spec/module.ae"
if (skipped > 0) {
        {
#line 1172 "std/spec/module.ae"
(_ae_ad_18 = (char*)((_ae_ad_19 = (char*)(_aether_interp("  %lld skipped", (long long)skipped)), _ae_ad_19_j = aether_unwind_track_str_place((const void*)&_ae_ad_19, NULL), _ae_ad_r28 = spec__paint(((const char*)&_ae_slit_07ff7d07b4c003a3), _ae_ad_19), aether_unwind_forget_tok(_ae_ad_19_j, (const void*)&_ae_ad_19), aether_heap_str_free(_ae_ad_19), _ae_ad_r28)), _ae_ad_18_j = aether_unwind_track_str_place((const void*)&_ae_ad_18, NULL), _aether_println_str(_ae_ad_18), aether_unwind_forget_tok(_ae_ad_18_j, (const void*)&_ae_ad_18), aether_heap_str_free(_ae_ad_18));
        }
    }
#line 1174 "std/spec/module.ae"
puts("");
#line 1181 "std/spec/module.ae"
spec__emit_report(fw, passed, failed, skipped);
#line 1183 "std/spec/module.ae"
free(passed_ref);
#line 1184 "std/spec/module.ae"
free(failed_ref);
#line 1185 "std/spec/module.ae"
free(skipped_ref);
#line 1186 "std/spec/module.ae"
spec__teardown(fw);
#line 1200 "std/spec/module.ae"
if (failed > 0) {
        {
#line 1207 "std/spec/module.ae"
aether_note_failure(1);
#line 1208 "std/spec/module.ae"
            {
                int _ae_builder_ret = 1;
#line 1208 "std/spec/module.ae"
#line 1208 "std/spec/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1231 "std/spec/module.ae"
    {
        int _ae_builder_ret = 0;
#line 1231 "std/spec/module.ae"
#line 1231 "std/spec/module.ae"
        return _ae_builder_ret;
    }
}

#line 1242 "std/spec/module.ae"
static inline AETHER_MAYBE_UNUSED void spec__emit_report(void* fw, int passed, int failed, int skipped) {
    const char* fmt = NULL;
    const char* path = NULL;
    const char* report = NULL;
    aether_unwind_track_str_place((const void*)&fmt, NULL);
    aether_unwind_track_str_place((const void*)&path, NULL);
    aether_unwind_track_str_place((const void*)&report, NULL);
#line 1246 "std/spec/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(os_getenv("AE_SPEC_FORMAT"))); const char* _ae_tmp_old = fmt; fmt = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 1247 "std/spec/module.ae"
if (fmt == 0) {
        {
            /* deferred */ aether_unwind_forget((const void*)&report); aether_heap_str_free(report); report = NULL;
            /* deferred */ aether_unwind_forget((const void*)&path); aether_heap_str_free(path); path = NULL;
            /* deferred */ aether_unwind_forget((const void*)&fmt); aether_heap_str_free(fmt); fmt = NULL;
            return;
        }
    }
#line 1248 "std/spec/module.ae"
if (string_equals(fmt, ((const char*)&_ae_slit_cbf29ce484222325)) == 1) {
        {
            /* deferred */ aether_unwind_forget((const void*)&report); aether_heap_str_free(report); report = NULL;
            /* deferred */ aether_unwind_forget((const void*)&path); aether_heap_str_free(path); path = NULL;
            /* deferred */ aether_unwind_forget((const void*)&fmt); aether_heap_str_free(fmt); fmt = NULL;
            return;
        }
    }
#line 1249 "std/spec/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(os_getenv("AE_SPEC_REPORT"))); const char* _ae_tmp_old = path; path = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 1250 "std/spec/module.ae"
if (path == 0) {
        {
            /* deferred */ aether_unwind_forget((const void*)&report); aether_heap_str_free(report); report = NULL;
            /* deferred */ aether_unwind_forget((const void*)&path); aether_heap_str_free(path); path = NULL;
            /* deferred */ aether_unwind_forget((const void*)&fmt); aether_heap_str_free(fmt); fmt = NULL;
            return;
        }
    }
#line 1251 "std/spec/module.ae"
if (string_equals(path, ((const char*)&_ae_slit_cbf29ce484222325)) == 1) {
        {
            /* deferred */ aether_unwind_forget((const void*)&report); aether_heap_str_free(report); report = NULL;
            /* deferred */ aether_unwind_forget((const void*)&path); aether_heap_str_free(path); path = NULL;
            /* deferred */ aether_unwind_forget((const void*)&fmt); aether_heap_str_free(fmt); fmt = NULL;
            return;
        }
    }
#line 1253 "std/spec/module.ae"
{ const char* _ae_new = ((const char*)&_ae_slit_cbf29ce484222325); const char* _ae_tmp_old = report; report = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 1254 "std/spec/module.ae"
if (string_equals(fmt, ((const char*)&_ae_slit_56d7c0194448c8a2)) == 1) {
        {
#line 1255 "std/spec/module.ae"
{ const char* _ae_new = (const char*)(spec__format_tap(fw)); const char* _ae_tmp_old = report; report = _ae_new; aether_heap_str_free(_ae_tmp_old); }
        }
#line 1256 "std/spec/module.ae"
    } else {
        {
#line 1257 "std/spec/module.ae"
if (string_equals(fmt, ((const char*)&_ae_slit_d00dee394164836a)) == 1) {
                {
#line 1258 "std/spec/module.ae"
{ const char* _ae_new = (const char*)(spec__format_aeocha_v1(fw, passed, failed, skipped)); const char* _ae_tmp_old = report; report = _ae_new; aether_heap_str_free(_ae_tmp_old); }
                }
#line 1259 "std/spec/module.ae"
            } else {
                {
#line 1260 "std/spec/module.ae"
if (string_equals(fmt, ((const char*)&_ae_slit_d3e922dff9fa43a8)) == 1) {
                        {
#line 1261 "std/spec/module.ae"
{ const char* _ae_new = (const char*)(spec__format_aeocha_v1(fw, passed, failed, skipped)); const char* _ae_tmp_old = report; report = _ae_new; aether_heap_str_free(_ae_tmp_old); }
                        }
#line 1262 "std/spec/module.ae"
                    } else {
                        {
#line 1264 "std/spec/module.ae"
                            /* deferred */ aether_unwind_forget((const void*)&report); aether_heap_str_free(report); report = NULL;
                            /* deferred */ aether_unwind_forget((const void*)&path); aether_heap_str_free(path); path = NULL;
                            /* deferred */ aether_unwind_forget((const void*)&fmt); aether_heap_str_free(fmt); fmt = NULL;
                            return;
                        }
                    }
                }
            }
        }
    }
#line 1268 "std/spec/module.ae"
aether_heap_str_free((void*)(file_write(path, report)));
    /* deferred */ aether_unwind_forget((const void*)&report); aether_heap_str_free(report); report = NULL;
    /* deferred */ aether_unwind_forget((const void*)&path); aether_heap_str_free(path); path = NULL;
    /* deferred */ aether_unwind_forget((const void*)&fmt); aether_heap_str_free(fmt); fmt = NULL;
}

#line 1284 "std/spec/module.ae"
static AETHER_MAYBE_UNUSED const char* spec__format_tap(void* fw) {
    const char* status = NULL;
    const char* name = NULL;
    const char* msg = NULL;
    aether_unwind_track_str_place((const void*)&status, NULL);
    aether_unwind_track_str_place((const void*)&name, NULL);
    aether_unwind_track_str_place((const void*)&msg, NULL);
#line 1285 "std/spec/module.ae"
void* its = map_get_raw(fw, ((const char*)&_ae_slit_2bb3ea192be54d99));
#line 1286 "std/spec/module.ae"
int n = list_size(its);
#line 1287 "std/spec/module.ae"
void* b = strbuilder_new(1024);
#line 1288 "std/spec/module.ae"
strbuilder_append(b, ((const char*)&_ae_slit_5747476de67e1f80));
#line 1289 "std/spec/module.ae"
int i = 0;
char* _ae_ad_20; int _ae_ad_20_j; int _ae_ad_r29; char* _ae_ad_21; int _ae_ad_21_j; int _ae_ad_r30;     void* it_rec = NULL;
    int idx = 0;
while (i < n) {
        {
#line 1291 "std/spec/module.ae"
it_rec = list_get_raw(its, i);
#line 1292 "std/spec/module.ae"
            _tuple_string_string _ae_tup1 = map_get_string(it_rec, ((const char*)&_ae_slit_c4d5696d6cc12c2f));
            { const char* _ae_tmp_old = status; status = _ae_tup1._0; aether_heap_str_free(_ae_tmp_old); }
            if (_ae_tup1._1) aether_heap_str_free(_ae_tup1._1);
#line 1293 "std/spec/module.ae"
            _tuple_string_string _ae_tup2 = map_get_string(it_rec, ((const char*)&_ae_slit_c4bcadba8e631b86));
            { const char* _ae_tmp_old = name; name = _ae_tup2._0; aether_heap_str_free(_ae_tmp_old); }
            if (_ae_tup2._1) aether_heap_str_free(_ae_tup2._1);
#line 1294 "std/spec/module.ae"
idx = (i + 1);
#line 1295 "std/spec/module.ae"
if (string_equals(status, ((const char*)&_ae_slit_17cc25194f234ff8)) == 1) {
                {
#line 1296 "std/spec/module.ae"
strbuilder_append(b, ((const char*)&_ae_slit_1a19e31921d930bd));
                }
#line 1297 "std/spec/module.ae"
            } else {
                {
#line 1298 "std/spec/module.ae"
strbuilder_append(b, ((const char*)&_ae_slit_b2de9e3938271d48));
                }
            }
#line 1300 "std/spec/module.ae"
strbuilder_append_int(b, idx);
#line 1301 "std/spec/module.ae"
strbuilder_append(b, ((const char*)&_ae_slit_c384e417ce8da282));
#line 1302 "std/spec/module.ae"
(_ae_ad_20 = (char*)(spec__tap_escape(name)), _ae_ad_20_j = aether_unwind_track_str_place((const void*)&_ae_ad_20, NULL), _ae_ad_r29 = strbuilder_append(b, _ae_ad_20), aether_unwind_forget_tok(_ae_ad_20_j, (const void*)&_ae_ad_20), aether_heap_str_free(_ae_ad_20), (void)_ae_ad_r29);
#line 1303 "std/spec/module.ae"
strbuilder_append_byte(b, 10);
#line 1305 "std/spec/module.ae"
if (string_equals(status, ((const char*)&_ae_slit_17cc25194f234ff8)) == 0) {
                {
#line 1306 "std/spec/module.ae"
if (map_has(it_rec, ((const char*)&_ae_slit_1f2798d2286de6d1)) == 1) {
                        {
#line 1307 "std/spec/module.ae"
                            _tuple_string_string _ae_tup3 = map_get_string(it_rec, ((const char*)&_ae_slit_1f2798d2286de6d1));
                            { const char* _ae_tmp_old = msg; msg = _ae_tup3._0; aether_heap_str_free(_ae_tmp_old); }
                            if (_ae_tup3._1) aether_heap_str_free(_ae_tup3._1);
#line 1308 "std/spec/module.ae"
strbuilder_append(b, ((const char*)&_ae_slit_d9a4d94a06eaa679));
#line 1309 "std/spec/module.ae"
(_ae_ad_21 = (char*)(spec__tap_yaml_scalar(msg)), _ae_ad_21_j = aether_unwind_track_str_place((const void*)&_ae_ad_21, NULL), _ae_ad_r30 = strbuilder_append(b, _ae_ad_21), aether_unwind_forget_tok(_ae_ad_21_j, (const void*)&_ae_ad_21), aether_heap_str_free(_ae_ad_21), (void)_ae_ad_r30);
#line 1310 "std/spec/module.ae"
strbuilder_append(b, ((const char*)&_ae_slit_4dc52db0e2dac449));
                        }
                    }
                }
            }
#line 1313 "std/spec/module.ae"
i = (i + 1);
        }
    }
#line 1315 "std/spec/module.ae"
strbuilder_append(b, ((const char*)&_ae_slit_457d4d18182e3b68));
#line 1316 "std/spec/module.ae"
strbuilder_append_int(b, n);
#line 1317 "std/spec/module.ae"
strbuilder_append_byte(b, 10);
#line 1318 "std/spec/module.ae"
    {
        const char* _ae_builder_ret = (const char*)(strbuilder_finish(b));
#line 1318 "std/spec/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&msg); aether_heap_str_free(msg); msg = NULL;
        /* deferred */ aether_unwind_forget((const void*)&name); aether_heap_str_free(name); name = NULL;
        /* deferred */ aether_unwind_forget((const void*)&status); aether_heap_str_free(status); status = NULL;
#line 1318 "std/spec/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&msg); aether_heap_str_free(msg); msg = NULL;
    /* deferred */ aether_unwind_forget((const void*)&name); aether_heap_str_free(name); name = NULL;
    /* deferred */ aether_unwind_forget((const void*)&status); aether_heap_str_free(status); status = NULL;
}

#line 1324 "std/spec/module.ae"
static inline AETHER_MAYBE_UNUSED const char* spec__tap_escape(const char* s) {
    const char* out = NULL;
    aether_unwind_track_str_place((const void*)&out, NULL);
#line 1325 "std/spec/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(string_replace_all(s, ((const char*)&_ae_slit_af63c74c8601c8dd), ((const char*)&_ae_slit_af639d4c8601817f)))); const char* _ae_tmp_old = out; out = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 1326 "std/spec/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(string_replace_all(out, ((const char*)&_ae_slit_af63c04c8601bcf8), ((const char*)&_ae_slit_af639d4c8601817f)))); const char* _ae_tmp_old = out; out = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 1327 "std/spec/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(string_replace_all(out, ((const char*)&_ae_slit_af639e4c86018332), ((const char*)&_ae_slit_6f6ff01b9659cf9f)))); const char* _ae_tmp_old = out; out = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 1328 "std/spec/module.ae"
    {
        const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(out), 0);
#line 1328 "std/spec/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&out); aether_heap_str_free(out); out = NULL;
#line 1328 "std/spec/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&out); aether_heap_str_free(out); out = NULL;
}

#line 1335 "std/spec/module.ae"
static inline AETHER_MAYBE_UNUSED const char* spec__tap_yaml_scalar(const char* s) {
    const char* flat = NULL;
    aether_unwind_track_str_place((const void*)&flat, NULL);
#line 1336 "std/spec/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(string_replace_all(s, ((const char*)&_ae_slit_af64114c8602469b), ((const char*)&_ae_slit_09502c07b5de4425)))); const char* _ae_tmp_old = flat; flat = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 1337 "std/spec/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(string_replace_all(flat, ((const char*)&_ae_slit_af63c74c8601c8dd), ((const char*)&_ae_slit_af639d4c8601817f)))); const char* _ae_tmp_old = flat; flat = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 1338 "std/spec/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(string_replace_all(flat, ((const char*)&_ae_slit_af63c04c8601bcf8), ((const char*)&_ae_slit_af639d4c8601817f)))); const char* _ae_tmp_old = flat; flat = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 1339 "std/spec/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(string_replace_all(flat, ((const char*)&_ae_slit_af639f4c860184e5), ((const char*)&_ae_slit_09501e07b5de2c5b)))); const char* _ae_tmp_old = flat; flat = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 1340 "std/spec/module.ae"
    {
        const char* _ae_builder_ret = (const char*)(_aether_interp("\"%s\"", (const void*)(flat)));
#line 1340 "std/spec/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&flat); aether_heap_str_free(flat); flat = NULL;
#line 1340 "std/spec/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&flat); aether_heap_str_free(flat); flat = NULL;
}

#line 1368 "std/spec/module.ae"
static inline AETHER_MAYBE_UNUSED const char* spec__format_aeocha_v1(void* fw, int passed, int failed, int skipped) {
    const char* header = NULL;
    const char* rows = NULL;
    aether_unwind_track_str_place((const void*)&header, NULL);
    aether_unwind_track_str_place((const void*)&rows, NULL);
#line 1369 "std/spec/module.ae"
void* its = map_get_raw(fw, ((const char*)&_ae_slit_2bb3ea192be54d99));
#line 1370 "std/spec/module.ae"
int n = list_size(its);
#line 1371 "std/spec/module.ae"
void* t_start_str = map_get_raw(fw, ((const char*)&_ae_slit_ae41e6258bded6a2));
#line 1372 "std/spec/module.ae"
int64_t t_start_ns = string_get_long(t_start_str);
#line 1375 "std/spec/module.ae"
int64_t total_duration_ns = (os_now_monotonic_ns() - t_start_ns);
#line 1376 "std/spec/module.ae"
int64_t total_duration_ms = (total_duration_ns / (int64_t)1000000);
#line 1383 "std/spec/module.ae"
int total = (passed + failed);
#line 1384 "std/spec/module.ae"
{ const char* _ae_new = (const char*)(_aether_interp("version=1\ntotal=%d\npassed=%d\nfailed=%d\nskipped=%d\nerrored=0\nduration_ms=%lld\nduration_ns=%lld\n---\n", (int)total, (int)passed, (int)failed, (int)skipped, (long long)total_duration_ms, (long long)total_duration_ns)); const char* _ae_tmp_old = header; header = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 1386 "std/spec/module.ae"
{ const char* _ae_new = (const char*)(spec__build_rows(its, n)); const char* _ae_tmp_old = rows; rows = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 1387 "std/spec/module.ae"
    {
        const char* _ae_builder_ret = (const char*)(aether_string_adopt(string_concat(header, rows)));
#line 1387 "std/spec/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&rows); aether_heap_str_free(rows); rows = NULL;
        /* deferred */ aether_unwind_forget((const void*)&header); aether_heap_str_free(header); header = NULL;
#line 1387 "std/spec/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&rows); aether_heap_str_free(rows); rows = NULL;
    /* deferred */ aether_unwind_forget((const void*)&header); aether_heap_str_free(header); header = NULL;
}

#line 1394 "std/spec/module.ae"
static AETHER_MAYBE_UNUSED const char* spec__build_rows(void* its, int n) {
    const char* status = NULL;
    const char* name = NULL;
    const char* dur_str = NULL;
    const char* msg = NULL;
    aether_unwind_track_str_place((const void*)&status, NULL);
    aether_unwind_track_str_place((const void*)&name, NULL);
    aether_unwind_track_str_place((const void*)&dur_str, NULL);
    aether_unwind_track_str_place((const void*)&msg, NULL);
#line 1395 "std/spec/module.ae"
void* b = strbuilder_new(1024);
#line 1396 "std/spec/module.ae"
int i = 0;
char* _ae_ad_22; int _ae_ad_22_j; int _ae_ad_r31;     void* it_rec = NULL;
    int idx = 0;
while (i < n) {
        {
#line 1398 "std/spec/module.ae"
it_rec = list_get_raw(its, i);
#line 1399 "std/spec/module.ae"
            _tuple_string_string _ae_tup4 = map_get_string(it_rec, ((const char*)&_ae_slit_c4d5696d6cc12c2f));
            { const char* _ae_tmp_old = status; status = _ae_tup4._0; aether_heap_str_free(_ae_tmp_old); }
            if (_ae_tup4._1) aether_heap_str_free(_ae_tup4._1);
#line 1400 "std/spec/module.ae"
            _tuple_string_string _ae_tup5 = map_get_string(it_rec, ((const char*)&_ae_slit_c4bcadba8e631b86));
            { const char* _ae_tmp_old = name; name = _ae_tup5._0; aether_heap_str_free(_ae_tmp_old); }
            if (_ae_tup5._1) aether_heap_str_free(_ae_tup5._1);
#line 1401 "std/spec/module.ae"
idx = (i + 1);
#line 1404 "std/spec/module.ae"
strbuilder_append(b, status);
#line 1405 "std/spec/module.ae"
strbuilder_append_byte(b, 9);
#line 1406 "std/spec/module.ae"
strbuilder_append_int(b, idx);
#line 1407 "std/spec/module.ae"
strbuilder_append_byte(b, 9);
#line 1408 "std/spec/module.ae"
strbuilder_append_byte(b, 34);
#line 1409 "std/spec/module.ae"
strbuilder_append(b, name);
#line 1410 "std/spec/module.ae"
strbuilder_append_byte(b, 34);
#line 1414 "std/spec/module.ae"
            _tuple_string_string _ae_tup6 = map_get_string(it_rec, ((const char*)&_ae_slit_21ae19449c5e4aed));
            { const char* _ae_tmp_old = dur_str; dur_str = _ae_tup6._0; aether_heap_str_free(_ae_tmp_old); }
            if (_ae_tup6._1) aether_heap_str_free(_ae_tup6._1);
#line 1415 "std/spec/module.ae"
strbuilder_append_byte(b, 9);
#line 1416 "std/spec/module.ae"
strbuilder_append(b, dur_str);
#line 1418 "std/spec/module.ae"
if (map_has(it_rec, ((const char*)&_ae_slit_1f2798d2286de6d1)) == 1) {
                {
#line 1419 "std/spec/module.ae"
                    _tuple_string_string _ae_tup7 = map_get_string(it_rec, ((const char*)&_ae_slit_1f2798d2286de6d1));
                    { const char* _ae_tmp_old = msg; msg = _ae_tup7._0; aether_heap_str_free(_ae_tmp_old); }
                    if (_ae_tup7._1) aether_heap_str_free(_ae_tup7._1);
#line 1420 "std/spec/module.ae"
strbuilder_append_byte(b, 9);
#line 1421 "std/spec/module.ae"
if (aether_string_length_inline(msg) > 256) {
                        {
#line 1422 "std/spec/module.ae"
(_ae_ad_22 = (char*)(aether_string_adopt(string_substring(msg, 0, 256))), _ae_ad_22_j = aether_unwind_track_str_place((const void*)&_ae_ad_22, NULL), _ae_ad_r31 = strbuilder_append(b, _ae_ad_22), aether_unwind_forget_tok(_ae_ad_22_j, (const void*)&_ae_ad_22), aether_heap_str_free(_ae_ad_22), (void)_ae_ad_r31);
                        }
#line 1423 "std/spec/module.ae"
                    } else {
                        {
#line 1424 "std/spec/module.ae"
strbuilder_append(b, msg);
                        }
                    }
                }
            }
#line 1428 "std/spec/module.ae"
strbuilder_append_byte(b, 10);
#line 1429 "std/spec/module.ae"
i = (i + 1);
        }
    }
#line 1431 "std/spec/module.ae"
    {
        const char* _ae_builder_ret = (const char*)(strbuilder_finish(b));
#line 1431 "std/spec/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&msg); aether_heap_str_free(msg); msg = NULL;
        /* deferred */ aether_unwind_forget((const void*)&dur_str); aether_heap_str_free(dur_str); dur_str = NULL;
        /* deferred */ aether_unwind_forget((const void*)&name); aether_heap_str_free(name); name = NULL;
        /* deferred */ aether_unwind_forget((const void*)&status); aether_heap_str_free(status); status = NULL;
#line 1431 "std/spec/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&msg); aether_heap_str_free(msg); msg = NULL;
    /* deferred */ aether_unwind_forget((const void*)&dur_str); aether_heap_str_free(dur_str); dur_str = NULL;
    /* deferred */ aether_unwind_forget((const void*)&name); aether_heap_str_free(name); name = NULL;
    /* deferred */ aether_unwind_forget((const void*)&status); aether_heap_str_free(status); status = NULL;
}

#line 10 "examples/06-tooling/01-testing/discount.ae"
static inline AETHER_MAYBE_UNUSED int discount_clamp_percent(int p) {
#line 11 "examples/06-tooling/01-testing/discount.ae"
if (p < 0) {
        {
#line 12 "examples/06-tooling/01-testing/discount.ae"
            {
                int _ae_builder_ret = 0;
#line 12 "examples/06-tooling/01-testing/discount.ae"
#line 12 "examples/06-tooling/01-testing/discount.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 14 "examples/06-tooling/01-testing/discount.ae"
if (p > 100) {
        {
#line 15 "examples/06-tooling/01-testing/discount.ae"
            {
                int _ae_builder_ret = 100;
#line 15 "examples/06-tooling/01-testing/discount.ae"
#line 15 "examples/06-tooling/01-testing/discount.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 17 "examples/06-tooling/01-testing/discount.ae"
    {
        int _ae_builder_ret = p;
#line 17 "examples/06-tooling/01-testing/discount.ae"
#line 17 "examples/06-tooling/01-testing/discount.ae"
        return _ae_builder_ret;
    }
}

#line 21 "examples/06-tooling/01-testing/discount.ae"
static inline AETHER_MAYBE_UNUSED int discount_apply(int cents, int percent) {
#line 22 "examples/06-tooling/01-testing/discount.ae"
int p = discount_clamp_percent(percent);
#line 23 "examples/06-tooling/01-testing/discount.ae"
    {
        int _ae_builder_ret = (cents - (cents * p / 100));
#line 23 "examples/06-tooling/01-testing/discount.ae"
#line 23 "examples/06-tooling/01-testing/discount.ae"
        return _ae_builder_ret;
    }
}

#line 77 "std/map/module.ae"
static inline AETHER_MAYBE_UNUSED _tuple_string_string map_get_string(void* map, const char* key) {
#line 78 "std/map/module.ae"
if (map == NULL) {
        {
#line 79 "std/map/module.ae"
            {
                _tuple_string_string _ae_builder_ret = (_tuple_string_string){aether_uniform_heap_str((const char*)(NULL), 0), ((const char*)&_ae_slit_0b26e6e9c6c16f32)};
#line 79 "std/map/module.ae"
#line 79 "std/map/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 81 "std/map/module.ae"
void* v = map_get_raw(map, key);
#line 82 "std/map/module.ae"
if (v == NULL) {
        {
#line 83 "std/map/module.ae"
            {
                _tuple_string_string _ae_builder_ret = (_tuple_string_string){aether_uniform_heap_str((const char*)(NULL), 0), ((const char*)&_ae_slit_cbf29ce484222325)};
#line 83 "std/map/module.ae"
#line 83 "std/map/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 85 "std/map/module.ae"
if (aether_string_is_string(v) == 0) {
        {
#line 86 "std/map/module.ae"
            {
                _tuple_string_string _ae_builder_ret = (_tuple_string_string){aether_uniform_heap_str((const char*)(NULL), 0), ((const char*)&_ae_slit_07605f1c8d2c9d62)};
#line 86 "std/map/module.ae"
#line 86 "std/map/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 88 "std/map/module.ae"
    {
        _tuple_string_string _ae_builder_ret = (_tuple_string_string){aether_uniform_heap_str((const char*)(v), 0), ((const char*)&_ae_slit_cbf29ce484222325)};
#line 88 "std/map/module.ae"
#line 88 "std/map/module.ae"
        return _ae_builder_ret;
    }
}

#line 70 "std/strbuilder/module.ae"
static inline AETHER_MAYBE_UNUSED void* strbuilder_new(int cap_hint) {
#line 71 "std/strbuilder/module.ae"
    {
        void* _ae_builder_ret = aether_strbuilder_new(cap_hint);
#line 71 "std/strbuilder/module.ae"
#line 71 "std/strbuilder/module.ae"
        return _ae_builder_ret;
    }
}

#line 80 "std/strbuilder/module.ae"
static inline AETHER_MAYBE_UNUSED int strbuilder_append(void* b, const char* s) {
#line 81 "std/strbuilder/module.ae"
    {
        int _ae_builder_ret = aether_strbuilder_append(b, s);
#line 81 "std/strbuilder/module.ae"
#line 81 "std/strbuilder/module.ae"
        return _ae_builder_ret;
    }
}

#line 105 "std/strbuilder/module.ae"
static inline AETHER_MAYBE_UNUSED int strbuilder_append_byte(void* b, int c) {
#line 106 "std/strbuilder/module.ae"
    {
        int _ae_builder_ret = aether_strbuilder_append_byte(b, c);
#line 106 "std/strbuilder/module.ae"
#line 106 "std/strbuilder/module.ae"
        return _ae_builder_ret;
    }
}

#line 112 "std/strbuilder/module.ae"
static inline AETHER_MAYBE_UNUSED int strbuilder_append_int(void* b, int v) {
#line 113 "std/strbuilder/module.ae"
    {
        int _ae_builder_ret = aether_strbuilder_append_int(b, v);
#line 113 "std/strbuilder/module.ae"
#line 113 "std/strbuilder/module.ae"
        return _ae_builder_ret;
    }
}

#line 193 "std/strbuilder/module.ae"
static inline AETHER_MAYBE_UNUSED const char* strbuilder_finish(void* b) {
#line 194 "std/strbuilder/module.ae"
    {
        const char* _ae_builder_ret = (const char*)(aether_string_adopt(aether_strbuilder_finish(b)));
#line 194 "std/strbuilder/module.ae"
#line 194 "std/strbuilder/module.ae"
        return _ae_builder_ret;
    }
}

#line 1150 "std/os/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t os_now_monotonic_ns(void) {
#line 1151 "std/os/module.ae"
    {
        int64_t _ae_builder_ret = os_now_monotonic_ns_raw();
#line 1151 "std/os/module.ae"
#line 1151 "std/os/module.ae"
        return _ae_builder_ret;
    }
}

#line 91 "std/file/module.ae"
static inline AETHER_MAYBE_UNUSED const char* file_write(const char* path, const char* content) {
    const char* err = NULL;
    aether_unwind_track_str_place((const void*)&err, NULL);
#line 92 "std/file/module.ae"
void* handle = file_open_raw(aether_string_data(path), "w");
#line 93 "std/file/module.ae"
if ((intptr_t)handle == 0) {
        {
#line 94 "std/file/module.ae"
            {
                const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(fs_error_message(aether_string_data(path), "cannot open file for writing")), 0);
#line 94 "std/file/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 94 "std/file/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 96 "std/file/module.ae"
int length = aether_string_length_inline(content);
#line 97 "std/file/module.ae"
int ok = file_write_raw(handle, aether_string_data(content), length);
const char* _ae_mv32; 
#line 98 "std/file/module.ae"
if (ok == 0) {
        {
#line 99 "std/file/module.ae"
{ const char* _ae_new = aether_uniform_heap_str((const char*)(fs_error_message(aether_string_data(path), "write failed")), 0); const char* _ae_tmp_old = err; err = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 100 "std/file/module.ae"
file_close_raw(handle);
#line 101 "std/file/module.ae"
            {
                const char* _ae_builder_ret = (_ae_mv32 = err, err = NULL, _ae_mv32);
#line 101 "std/file/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 101 "std/file/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 103 "std/file/module.ae"
int closed = file_close_raw(handle);
#line 104 "std/file/module.ae"
if (closed < 0) {
        {
#line 105 "std/file/module.ae"
            {
                const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(fs_error_message(aether_string_data(path), "close failed: buffered data was not written")), 0);
#line 105 "std/file/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 105 "std/file/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 107 "std/file/module.ae"
    {
        const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 107 "std/file/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 107 "std/file/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
}

#line 200 "std/io/module.ae"
static inline AETHER_MAYBE_UNUSED int io_is_terminal(int fd) {
#line 201 "std/io/module.ae"
    {
        int _ae_builder_ret = (io_is_terminal_raw(fd) == 1);
#line 201 "std/io/module.ae"
#line 201 "std/io/module.ae"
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
    int main_exit_ret = 0;
    
_AeClosure _ae_ad_23; int _ae_ad_23_j; _AeClosure _ae_ad_24; int _ae_ad_24_j; _AeClosure _ae_ad_25; int _ae_ad_25_j; _AeClosure _ae_ad_26; int _ae_ad_26_j; _AeClosure _ae_ad_27; int _ae_ad_27_j; _AeClosure _ae_ad_28; int _ae_ad_28_j;     {
#line 24 "examples/06-tooling/01-testing/discount_test.ae"
void* fw = spec_init();
#line 26 "examples/06-tooling/01-testing/discount_test.ae"
        _aether_ctx_push((void*)(intptr_t)spec_describe(fw, ((const char*)&_ae_slit_4efe33b5d6391ee6)));
        {
            int _ae_ctxd0 = _aether_ctx_depth - 1; aether_unwind_track((const void*)&_ae_ctxd0, _aether_ctx_unwind_at);
#line 27 "examples/06-tooling/01-testing/discount_test.ae"
(_ae_ad_23 = (_AeClosure){ .fn = (void(*)(void))_closure_fn_0, .env = NULL }, _ae_ad_23_j = aether_unwind_track((const void*)&_ae_ad_23, _aether_closure_drop_unwind), spec_it(_aether_ctx_get(), ((const char*)&_ae_slit_bc433211f14afc4b), _ae_ad_23), aether_unwind_forget_tok(_ae_ad_23_j, (const void*)&_ae_ad_23), _aether_closure_env_release(_ae_ad_23.env));
#line 30 "examples/06-tooling/01-testing/discount_test.ae"
(_ae_ad_24 = (_AeClosure){ .fn = (void(*)(void))_closure_fn_1, .env = NULL }, _ae_ad_24_j = aether_unwind_track((const void*)&_ae_ad_24, _aether_closure_drop_unwind), spec_it(_aether_ctx_get(), ((const char*)&_ae_slit_3dd4f360875e39c3), _ae_ad_24), aether_unwind_forget_tok(_ae_ad_24_j, (const void*)&_ae_ad_24), _aether_closure_env_release(_ae_ad_24.env));
#line 33 "examples/06-tooling/01-testing/discount_test.ae"
(_ae_ad_25 = (_AeClosure){ .fn = (void(*)(void))_closure_fn_2, .env = NULL }, _ae_ad_25_j = aether_unwind_track((const void*)&_ae_ad_25, _aether_closure_drop_unwind), spec_it(_aether_ctx_get(), ((const char*)&_ae_slit_735ef08e10b21e96), _ae_ad_25), aether_unwind_forget_tok(_ae_ad_25_j, (const void*)&_ae_ad_25), _aether_closure_env_release(_ae_ad_25.env));
            aether_unwind_forget((const void*)&_ae_ctxd0); _aether_ctx_pop();
        }
#line 38 "examples/06-tooling/01-testing/discount_test.ae"
        _aether_ctx_push((void*)(intptr_t)spec_describe(fw, ((const char*)&_ae_slit_f74a76a458bf1fbb)));
        {
            int _ae_ctxd1 = _aether_ctx_depth - 1; aether_unwind_track((const void*)&_ae_ctxd1, _aether_ctx_unwind_at);
#line 39 "examples/06-tooling/01-testing/discount_test.ae"
(_ae_ad_26 = (_AeClosure){ .fn = (void(*)(void))_closure_fn_3, .env = NULL }, _ae_ad_26_j = aether_unwind_track((const void*)&_ae_ad_26, _aether_closure_drop_unwind), spec_it(_aether_ctx_get(), ((const char*)&_ae_slit_f4f1020538ee4a3c), _ae_ad_26), aether_unwind_forget_tok(_ae_ad_26_j, (const void*)&_ae_ad_26), _aether_closure_env_release(_ae_ad_26.env));
#line 42 "examples/06-tooling/01-testing/discount_test.ae"
(_ae_ad_27 = (_AeClosure){ .fn = (void(*)(void))_closure_fn_4, .env = NULL }, _ae_ad_27_j = aether_unwind_track((const void*)&_ae_ad_27, _aether_closure_drop_unwind), spec_it(_aether_ctx_get(), ((const char*)&_ae_slit_123bb68e949fc211), _ae_ad_27), aether_unwind_forget_tok(_ae_ad_27_j, (const void*)&_ae_ad_27), _aether_closure_env_release(_ae_ad_27.env));
#line 45 "examples/06-tooling/01-testing/discount_test.ae"
(_ae_ad_28 = (_AeClosure){ .fn = (void(*)(void))_closure_fn_5, .env = NULL }, _ae_ad_28_j = aether_unwind_track((const void*)&_ae_ad_28, _aether_closure_drop_unwind), spec_it(_aether_ctx_get(), ((const char*)&_ae_slit_351db4ac557b6d3e), _ae_ad_28), aether_unwind_forget_tok(_ae_ad_28_j, (const void*)&_ae_ad_28), _aether_closure_env_release(_ae_ad_28.env));
            aether_unwind_forget((const void*)&_ae_ctxd1); _aether_ctx_pop();
        }
#line 50 "examples/06-tooling/01-testing/discount_test.ae"
        main_exit_ret = spec_run_summary(fw);
        goto main_exit;
    }
    main_exit:
    return aether_main_status(main_exit_ret);
}
// Closure definitions
static void _closure_fn_0(void* _ae_env_p) {
    _closure_env_0* _ae_env = (_closure_env_0*)_ae_env_p;
    (void)_ae_env;
#line 28 "examples/06-tooling/01-testing/discount_test.ae"
spec_assert_eq(discount_clamp_percent(40), 40, ((const char*)&_ae_slit_07ee8007b4b19589));
}

static void _closure_fn_1(void* _ae_env_p) {
    _closure_env_1* _ae_env = (_closure_env_1*)_ae_env_p;
    (void)_ae_env;
#line 31 "examples/06-tooling/01-testing/discount_test.ae"
spec_assert_eq(discount_clamp_percent((-(5))), 0, ((const char*)&_ae_slit_07d00f07b497d7f7));
}

static void _closure_fn_2(void* _ae_env_p) {
    _closure_env_2* _ae_env = (_closure_env_2*)_ae_env_p;
    (void)_ae_env;
#line 34 "examples/06-tooling/01-testing/discount_test.ae"
spec_assert_eq(discount_clamp_percent(150), 100, ((const char*)&_ae_slit_455ec518181456c1));
}

static void _closure_fn_3(void* _ae_env_p) {
    _closure_env_3* _ae_env = (_closure_env_3*)_ae_env_p;
    (void)_ae_env;
#line 40 "examples/06-tooling/01-testing/discount_test.ae"
spec_assert_eq(discount_apply(1000, 25), 750, ((const char*)&_ae_slit_052d1ac7fd3a26d1));
}

static void _closure_fn_4(void* _ae_env_p) {
    _closure_env_4* _ae_env = (_closure_env_4*)_ae_env_p;
    (void)_ae_env;
#line 43 "examples/06-tooling/01-testing/discount_test.ae"
spec_assert_eq(discount_apply(999, 10), 900, ((const char*)&_ae_slit_9c8847d54a5faf09));
}

static void _closure_fn_5(void* _ae_env_p) {
    _closure_env_5* _ae_env = (_closure_env_5*)_ae_env_p;
    (void)_ae_env;
#line 46 "examples/06-tooling/01-testing/discount_test.ae"
spec_assert_eq(discount_apply(500, 120), 0, ((const char*)&_ae_slit_2455176fb50dd48d));
}

