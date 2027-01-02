// aether-include: std/string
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
static const char _ae_slit_0f40ea29637fe28a_bytes[] = "greet";
static const _AeStaticStr _ae_slit_0f40ea29637fe28a = { 0xAE57C0DEu, 0x7FFFFFFF, 5, 6, (char*)_ae_slit_0f40ea29637fe28a_bytes };
static const char _ae_slit_cbf29ce484222325_bytes[] = "";
static const _AeStaticStr _ae_slit_cbf29ce484222325 = { 0xAE57C0DEu, 0x7FFFFFFF, 0, 1, (char*)_ae_slit_cbf29ce484222325_bytes };
static const char _ae_slit_ef0166791679f92d_bytes[] = "fail";
static const _AeStaticStr _ae_slit_ef0166791679f92d = { 0xAE57C0DEu, 0x7FFFFFFF, 4, 5, (char*)_ae_slit_ef0166791679f92d_bytes };
static const char _ae_slit_f6a25348f7903d22_bytes[] = "shout";
static const _AeStaticStr _ae_slit_f6a25348f7903d22 = { 0xAE57C0DEu, 0x7FFFFFFF, 5, 6, (char*)_ae_slit_f6a25348f7903d22_bytes };
static const char _ae_slit_f867e3ec7640e35c_bytes[] = "shouting\n";
static const _AeStaticStr _ae_slit_f867e3ec7640e35c = { 0xAE57C0DEu, 0x7FFFFFFF, 9, 10, (char*)_ae_slit_f867e3ec7640e35c_bytes };
static const char _ae_slit_c2f01118f05367d4_bytes[] = "env";
static const _AeStaticStr _ae_slit_c2f01118f05367d4 = { 0xAE57C0DEu, 0x7FFFFFFF, 3, 4, (char*)_ae_slit_c2f01118f05367d4_bytes };
static const char _ae_slit_d7c433cf2cf14e5e_bytes[] = "Ada Lovelace";
static const _AeStaticStr _ae_slit_d7c433cf2cf14e5e = { 0xAE57C0DEu, 0x7FFFFFFF, 12, 13, (char*)_ae_slit_d7c433cf2cf14e5e_bytes };
static const char _ae_slit_f7b2e17b495e28bb_bytes[] = "quiet please\n";
static const _AeStaticStr _ae_slit_f7b2e17b495e28bb = { 0xAE57C0DEu, 0x7FFFFFFF, 13, 14, (char*)_ae_slit_f7b2e17b495e28bb_bytes };
static const char _ae_slit_c6a6fde5fb960865_bytes[] = "TASK_ID=42";
static const _AeStaticStr _ae_slit_c6a6fde5fb960865 = { 0xAE57C0DEu, 0x7FFFFFFF, 10, 11, (char*)_ae_slit_c6a6fde5fb960865_bytes };
typedef struct os_LocalTime os_LocalTime;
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

typedef struct { int _0; const char* _1; } _tuple_int_string;
typedef struct { const char* _0; int _1; const char* _2; } _tuple_string_int_string;
typedef struct { const char* _0; const char* _1; } _tuple_string_string;
typedef struct { int _0; int _1; const char* _2; } _tuple_int_int_string;
typedef struct { int _0; int _1; int _2; const char* _3; } _tuple_int_int_int_string;
typedef struct { void* _0; const char* _1; } _tuple_ptr_string;
typedef struct { const char* _0; const char* _1; int _2; const char* _3; } _tuple_string_string_int_string;

/* Ownership of composite values (#2921): retain and drop every part. */
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_string_string(_tuple_string_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_string_string(_tuple_string_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_string_string(_tuple_string_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_string_int_string(_tuple_string_int_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_string_int_string(_tuple_string_int_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_string_int_string(_tuple_string_int_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_string_string_int_string(_tuple_string_string_int_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_string_string_int_string(_tuple_string_string_int_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_string_string_int_string(_tuple_string_string_int_string* p);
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
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_string_int_string(_tuple_string_int_string* p) {
    p->_0 = aether_uniform_heap_str(p->_0, 0);
    p->_2 = aether_uniform_heap_str(p->_2, 0);
}
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_string_int_string(_tuple_string_int_string* p) {
    aether_heap_str_free(p->_0); p->_0 = (const char*)0;
    aether_heap_str_free(p->_2); p->_2 = (const char*)0;
}
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_string_int_string(_tuple_string_int_string* p) {
    aether_string_publish(p->_0);
    aether_string_publish(p->_2);
}
static AETHER_MAYBE_UNUSED void _ae_drop_unwind__tuple_string_int_string(const void* p) {
    _ae_drop__tuple_string_int_string((_tuple_string_int_string*)(void*)p);
}
static AETHER_MAYBE_UNUSED void _ae_cell_release__tuple_string_int_string(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _ae_drop__tuple_string_int_string((_tuple_string_int_string*)(void*)cell); free(h); }
}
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
// Forward declarations
void child(const char*);
static inline AETHER_MAYBE_UNUSED int io_stderr_write(const char*);
static inline AETHER_MAYBE_UNUSED _tuple_string_string io_fd_read_line(int);
static inline AETHER_MAYBE_UNUSED int os_args_count(void);
static inline AETHER_MAYBE_UNUSED const char* os_args_get(int);
static inline AETHER_MAYBE_UNUSED _tuple_string_int_string os_run_capture(const char*, void*, void*);
static inline AETHER_MAYBE_UNUSED _tuple_string_string_int_string os_run_full(const char*, void*, void*, const char*);
static inline AETHER_MAYBE_UNUSED const char* os_argv0(void);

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

// Extern C function: aether_string_length_inline (@c_import, header owns the prototype)
// Extern C function: aether_string_length_inline (@c_import, header owns the prototype)
// Extern C function: aether_string_char_at_inline (@c_import, header owns the prototype)
// Extern C function: string_seq_cons_adopt
StringSeq* string_seq_cons_adopt(const char*, StringSeq*);


typedef struct { void* to; const void* from; size_t size; } _AeBack;
static void _ae_write_back(const void* _ae_p) {
    for (const _AeBack* b = (const _AeBack*)_ae_p; b->to; b++) memcpy(b->to, b->from, b->size);
}
static void _ae_defer_0(const void* _ae_p);
static void _ae_defer_1(const void* _ae_p);
// Import: std.io
// Import: std.list
// Import: std.os
// Import: std.string
#line 23 "examples/03-std/03-processes.ae"
void child(const char* mode) {
    const char* line = NULL;
    aether_unwind_track_str_place((const void*)&line, NULL);
char* _ae_ad_1; int _ae_ad_1_j; 
#line 24 "examples/03-std/03-processes.ae"
if (string_equals(mode, ((const char*)&_ae_slit_0f40ea29637fe28a))) {
        {
#line 25 "examples/03-std/03-processes.ae"
{ const char* _ae_ad_0 = (const char*)(os_args_get(2)); _aether_interp_print("hello, %s\n", (const void*)(_ae_ad_0)); aether_heap_str_free(_ae_ad_0); };
        }
#line 26 "examples/03-std/03-processes.ae"
    } else {
if (string_equals(mode, ((const char*)&_ae_slit_ef0166791679f92d))) {
            {
#line 27 "examples/03-std/03-processes.ae"
puts("about to fail");
#line 28 "examples/03-std/03-processes.ae"
{ int _ae_exit_code = (int)(3);
                /* deferred */ aether_unwind_forget((const void*)&line); aether_heap_str_free(line); line = NULL;
                exit(_ae_exit_code); }
            }
#line 29 "examples/03-std/03-processes.ae"
        } else {
if (string_equals(mode, ((const char*)&_ae_slit_f6a25348f7903d22))) {
                {
#line 30 "examples/03-std/03-processes.ae"
                    _tuple_string_string _ae_tup0 = io_fd_read_line(0);
                    { const char* _ae_tmp_old = line; line = _ae_tup0._0; aether_heap_str_free(_ae_tmp_old); }
                    if (_ae_tup0._1) aether_heap_str_free(_ae_tup0._1);
#line 31 "examples/03-std/03-processes.ae"
int _e = io_stderr_write(((const char*)&_ae_slit_f867e3ec7640e35c));
                    (void)_e;
#line 32 "examples/03-std/03-processes.ae"
(_ae_ad_1 = (char*)(aether_string_adopt(string_to_upper(line))), _ae_ad_1_j = aether_unwind_track_str_place((const void*)&_ae_ad_1, NULL), _aether_println_str(_ae_ad_1), aether_unwind_forget_tok(_ae_ad_1_j, (const void*)&_ae_ad_1), aether_heap_str_free(_ae_ad_1));
                }
#line 33 "examples/03-std/03-processes.ae"
            } else {
if (string_equals(mode, ((const char*)&_ae_slit_c2f01118f05367d4))) {
                    {
#line 34 "examples/03-std/03-processes.ae"
{ const char* _ae_ad_2 = (const char*)(aether_string_adopt(os_getenv("TASK_ID"))); _aether_interp_print("TASK_ID=%s\n", (const void*)(_ae_ad_2)); aether_heap_str_free(_ae_ad_2); };
                    }
                }
            }
        }
    }
    /* deferred */ aether_unwind_forget((const void*)&line); aether_heap_str_free(line); line = NULL;
}

#line 183 "std/io/module.ae"
static inline AETHER_MAYBE_UNUSED int io_stderr_write(const char* data) {
#line 184 "std/io/module.ae"
    {
        int _ae_builder_ret = io_stderr_write_raw(aether_string_data(data), aether_string_length_inline(data));
#line 184 "std/io/module.ae"
#line 184 "std/io/module.ae"
        return _ae_builder_ret;
    }
}

#line 356 "std/io/module.ae"
static inline AETHER_MAYBE_UNUSED _tuple_string_string io_fd_read_line(int fd) {
_tuple_string_string _ae_ct0; 
#line 357 "std/io/module.ae"
    {
        _tuple_string_string _ae_builder_ret = (_ae_ct0 = io_fd_read_line_tuple(fd), _ae_ct0._1 = aether_uniform_heap_str(_ae_ct0._1, 0), _ae_ct0);
#line 357 "std/io/module.ae"
#line 357 "std/io/module.ae"
        return _ae_builder_ret;
    }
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

#line 381 "std/os/module.ae"
static inline AETHER_MAYBE_UNUSED _tuple_string_int_string os_run_capture(const char* prog, void* argv, void* env) {
_tuple_string_int_string _ae_ct1; 
#line 382 "std/os/module.ae"
    {
        _tuple_string_int_string _ae_builder_ret = (_ae_ct1 = os_run_capture_status_raw(aether_string_data(prog), argv, env), _ae_ct1._2 = aether_uniform_heap_str(_ae_ct1._2, 0), _ae_ct1);
#line 382 "std/os/module.ae"
#line 382 "std/os/module.ae"
        return _ae_builder_ret;
    }
}

#line 761 "std/os/module.ae"
static inline AETHER_MAYBE_UNUSED _tuple_string_string_int_string os_run_full(const char* prog, void* argv, void* env, const char* stdin_data) {
_tuple_string_string_int_string _ae_ct2; 
#line 762 "std/os/module.ae"
    {
        _tuple_string_string_int_string _ae_builder_ret = (_ae_ct2 = os_run_full_raw(aether_string_data(prog), argv, env, aether_string_data(stdin_data), aether_string_length_inline(stdin_data)), _ae_ct2._3 = aether_uniform_heap_str(_ae_ct2._3, 0), _ae_ct2);
#line 762 "std/os/module.ae"
#line 762 "std/os/module.ae"
        return _ae_builder_ret;
    }
}

#line 853 "std/os/module.ae"
static inline AETHER_MAYBE_UNUSED const char* os_argv0(void) {
    const char* raw = NULL;
    aether_unwind_track_str_place((const void*)&raw, NULL);
#line 854 "std/os/module.ae"
{ const char* _ae_new = aether_uniform_heap_str((const char*)(aether_argv0()), 0); const char* _ae_tmp_old = raw; raw = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 855 "std/os/module.ae"
if (raw == NULL) {
        {
#line 856 "std/os/module.ae"
            {
                const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 856 "std/os/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&raw); aether_heap_str_free(raw); raw = NULL;
#line 856 "std/os/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 858 "std/os/module.ae"
    {
        const char* _ae_builder_ret = (const char*)(aether_string_adopt(string_concat(raw, ((const char*)&_ae_slit_cbf29ce484222325))));
#line 858 "std/os/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&raw); aether_heap_str_free(raw); raw = NULL;
#line 858 "std/os/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&raw); aether_heap_str_free(raw); raw = NULL;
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
    
    const char* me = NULL;
    const char* out = NULL;
    const char* err = NULL;
    const char* out2 = NULL;
    const char* sout = NULL;
    const char* serr = NULL;
    const char* out4 = NULL;
    aether_unwind_track_str_place((const void*)&me, NULL);
    aether_unwind_track_str_place((const void*)&out, NULL);
    aether_unwind_track_str_place((const void*)&err, NULL);
    aether_unwind_track_str_place((const void*)&out2, NULL);
    aether_unwind_track_str_place((const void*)&sout, NULL);
    aether_unwind_track_str_place((const void*)&serr, NULL);
    aether_unwind_track_str_place((const void*)&out4, NULL);
char* _ae_ad_3; int _ae_ad_3_j; char* _ae_ad_12; int _ae_ad_12_j;     {
#line 39 "examples/03-std/03-processes.ae"
if (os_args_count() > 1) {
            {
#line 40 "examples/03-std/03-processes.ae"
(_ae_ad_3 = (char*)(os_args_get(1)), _ae_ad_3_j = aether_unwind_track_str_place((const void*)&_ae_ad_3, NULL), child(_ae_ad_3), aether_unwind_forget_tok(_ae_ad_3_j, (const void*)&_ae_ad_3), aether_heap_str_free(_ae_ad_3));
#line 41 "examples/03-std/03-processes.ae"
                /* deferred */ aether_unwind_forget((const void*)&out4); aether_heap_str_free(out4); out4 = NULL;
                /* deferred */ aether_unwind_forget((const void*)&serr); aether_heap_str_free(serr); serr = NULL;
                /* deferred */ aether_unwind_forget((const void*)&sout); aether_heap_str_free(sout); sout = NULL;
                /* deferred */ aether_unwind_forget((const void*)&out2); aether_heap_str_free(out2); out2 = NULL;
                /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
                /* deferred */ aether_unwind_forget((const void*)&out); aether_heap_str_free(out); out = NULL;
                /* deferred */ aether_unwind_forget((const void*)&me); aether_heap_str_free(me); me = NULL;
                                goto main_exit;
            }
        }
#line 43 "examples/03-std/03-processes.ae"
{ const char* _ae_new = (const char*)(os_argv0()); const char* _ae_tmp_old = me; me = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 44 "examples/03-std/03-processes.ae"
void* args = list_new();
#line 45 "examples/03-std/03-processes.ae"
        void* _ae_dfc0[1] = { (void*)&args }; int _ae_dt0 = aether_unwind_track((const void*)_ae_dfc0, _ae_defer_0);
        (void)_ae_dt0;
#line 47 "examples/03-std/03-processes.ae"
list_add((void*)(args), (void*)((const char*)&_ae_slit_0f40ea29637fe28a));
#line 48 "examples/03-std/03-processes.ae"
list_add((void*)(args), (void*)((const char*)&_ae_slit_d7c433cf2cf14e5e));
#line 49 "examples/03-std/03-processes.ae"
        _tuple_string_int_string _ae_tup1 = os_run_capture(me, args, NULL);
        { const char* _ae_tmp_old = out; out = _ae_tup1._0; aether_heap_str_free(_ae_tmp_old); }
        int status = _ae_tup1._1;
        { const char* _ae_tmp_old = err; err = _ae_tup1._2; aether_heap_str_free(_ae_tmp_old); }
#line 50 "examples/03-std/03-processes.ae"
{ const char* _ae_ad_4 = (const char*)(aether_string_adopt(string_trim(out))); int _ae_ad_5 = (int)(status); const char* _ae_ad_6 = (const char*)(err); _aether_interp_print("[%s] status %d err [%s]\n", (const void*)(_ae_ad_4), (int)_ae_ad_5, (const void*)(_ae_ad_6)); aether_heap_str_free(_ae_ad_4); };
#line 52 "examples/03-std/03-processes.ae"
list_clear(args);
#line 53 "examples/03-std/03-processes.ae"
list_add((void*)(args), (void*)((const char*)&_ae_slit_ef0166791679f92d));
#line 54 "examples/03-std/03-processes.ae"
        _tuple_string_int_string _ae_tup2 = os_run_capture(me, args, NULL);
        { const char* _ae_tmp_old = out2; out2 = _ae_tup2._0; aether_heap_str_free(_ae_tmp_old); }
        int status2 = _ae_tup2._1;
        if (_ae_tup2._2) aether_heap_str_free(_ae_tup2._2);
#line 55 "examples/03-std/03-processes.ae"
{ const char* _ae_ad_7 = (const char*)(aether_string_adopt(string_trim(out2))); int _ae_ad_8 = (int)(status2); _aether_interp_print("[%s] status %d\n", (const void*)(_ae_ad_7), (int)_ae_ad_8); aether_heap_str_free(_ae_ad_7); };
#line 57 "examples/03-std/03-processes.ae"
list_clear(args);
#line 58 "examples/03-std/03-processes.ae"
list_add((void*)(args), (void*)((const char*)&_ae_slit_f6a25348f7903d22));
#line 59 "examples/03-std/03-processes.ae"
        _tuple_string_string_int_string _ae_tup3 = os_run_full(me, args, NULL, ((const char*)&_ae_slit_f7b2e17b495e28bb));
        { const char* _ae_tmp_old = sout; sout = _ae_tup3._0; aether_heap_str_free(_ae_tmp_old); }
        { const char* _ae_tmp_old = serr; serr = _ae_tup3._1; aether_heap_str_free(_ae_tmp_old); }
        int code = _ae_tup3._2;
        if (_ae_tup3._3) aether_heap_str_free(_ae_tup3._3);
#line 60 "examples/03-std/03-processes.ae"
{ const char* _ae_ad_9 = (const char*)(aether_string_adopt(string_trim(sout))); const char* _ae_ad_10 = (const char*)(aether_string_adopt(string_trim(serr))); int _ae_ad_11 = (int)(code); _aether_interp_print("stdout [%s] stderr [%s] status %d\n", (const void*)(_ae_ad_9), (const void*)(_ae_ad_10), (int)_ae_ad_11); aether_heap_str_free(_ae_ad_9); aether_heap_str_free(_ae_ad_10); };
#line 62 "examples/03-std/03-processes.ae"
list_clear(args);
#line 63 "examples/03-std/03-processes.ae"
list_add((void*)(args), (void*)((const char*)&_ae_slit_c2f01118f05367d4));
#line 64 "examples/03-std/03-processes.ae"
void* env = list_new();
#line 65 "examples/03-std/03-processes.ae"
        void* _ae_dfc1[1] = { (void*)&env }; int _ae_dt1 = aether_unwind_track((const void*)_ae_dfc1, _ae_defer_1);
        (void)_ae_dt1;
#line 66 "examples/03-std/03-processes.ae"
list_add((void*)(env), (void*)((const char*)&_ae_slit_c6a6fde5fb960865));
#line 67 "examples/03-std/03-processes.ae"
        _tuple_string_int_string _ae_tup4 = os_run_capture(me, args, env);
        { const char* _ae_tmp_old = out4; out4 = _ae_tup4._0; aether_heap_str_free(_ae_tmp_old); }
        if (_ae_tup4._2) aether_heap_str_free(_ae_tup4._2);
#line 68 "examples/03-std/03-processes.ae"
(_ae_ad_12 = (char*)(aether_string_adopt(string_trim(out4))), _ae_ad_12_j = aether_unwind_track_str_place((const void*)&_ae_ad_12, NULL), _aether_println_str(_ae_ad_12), aether_unwind_forget_tok(_ae_ad_12_j, (const void*)&_ae_ad_12), aether_heap_str_free(_ae_ad_12));
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt1, (const void*)_ae_dfc1);
#line 65 "examples/03-std/03-processes.ae"
list_free(env);
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt0, (const void*)_ae_dfc0);
#line 45 "examples/03-std/03-processes.ae"
list_free(args);
        }
    }
    main_exit:
    /* deferred */ aether_unwind_forget((const void*)&out4); aether_heap_str_free(out4); out4 = NULL;
    /* deferred */ aether_unwind_forget((const void*)&serr); aether_heap_str_free(serr); serr = NULL;
    /* deferred */ aether_unwind_forget((const void*)&sout); aether_heap_str_free(sout); sout = NULL;
    /* deferred */ aether_unwind_forget((const void*)&out2); aether_heap_str_free(out2); out2 = NULL;
    /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
    /* deferred */ aether_unwind_forget((const void*)&out); aether_heap_str_free(out); out = NULL;
    /* deferred */ aether_unwind_forget((const void*)&me); aether_heap_str_free(me); me = NULL;
    return aether_main_status(main_exit_ret);
}

// Deferred statements a panic runs (#2923)
static void _ae_defer_0(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* args; memcpy(&args, _ae_c[0], sizeof(args));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&args, sizeof(args) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 45 "examples/03-std/03-processes.ae"
list_free(args);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
static void _ae_defer_1(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* env; memcpy(&env, _ae_c[0], sizeof(env));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&env, sizeof(env) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 65 "examples/03-std/03-processes.ae"
list_free(env);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
