// aether-link: -lssl -lcrypto -lnghttp2
// aether-include: std/string
// aether-include: std/collections
// aether-include: std/intarr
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
#include "aether_arr_inline.h"
#include "aether_arr_inline.h"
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
static const char _ae_slit_af63dc4c8601ec8c_bytes[] = "a";
static const _AeStaticStr _ae_slit_af63dc4c8601ec8c = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63dc4c8601ec8c_bytes };
static const char _ae_slit_af63df4c8601f1a5_bytes[] = "b";
static const _AeStaticStr _ae_slit_af63df4c8601f1a5 = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63df4c8601f1a5_bytes };
static const char _ae_slit_af63de4c8601eff2_bytes[] = "c";
static const _AeStaticStr _ae_slit_af63de4c8601eff2 = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63de4c8601eff2_bytes };
static const char _ae_slit_aabafe7104d914be_bytes[] = "127.0.0.1";
static const _AeStaticStr _ae_slit_aabafe7104d914be = { 0xAE57C0DEu, 0x7FFFFFFF, 9, 10, (char*)_ae_slit_aabafe7104d914be_bytes };
static const char _ae_slit_cbf29ce484222325_bytes[] = "";
static const _AeStaticStr _ae_slit_cbf29ce484222325 = { 0xAE57C0DEu, 0x7FFFFFFF, 0, 1, (char*)_ae_slit_cbf29ce484222325_bytes };
static const char _ae_slit_74e217b21ed87663_bytes[] = "out of memory";
static const _AeStaticStr _ae_slit_74e217b21ed87663 = { 0xAE57C0DEu, 0x7FFFFFFF, 13, 14, (char*)_ae_slit_74e217b21ed87663_bytes };
static const char _ae_slit_e184fa6061dd9f7b_bytes[] = "bind failed";
static const _AeStaticStr _ae_slit_e184fa6061dd9f7b = { 0xAE57C0DEu, 0x7FFFFFFF, 11, 12, (char*)_ae_slit_e184fa6061dd9f7b_bytes };
static const char _ae_slit_6e92e3c858788fe7_bytes[] = "server background start failed";
static const _AeStaticStr _ae_slit_6e92e3c858788fe7 = { 0xAE57C0DEu, 0x7FFFFFFF, 30, 31, (char*)_ae_slit_6e92e3c858788fe7_bytes };
static const char _ae_slit_0b26e6e9c6c16f32_bytes[] = "null map";
static const _AeStaticStr _ae_slit_0b26e6e9c6c16f32 = { 0xAE57C0DEu, 0x7FFFFFFF, 8, 9, (char*)_ae_slit_0b26e6e9c6c16f32_bytes };
static const char _ae_slit_07605f1c8d2c9d62_bytes[] = "not a string";
static const _AeStaticStr _ae_slit_07605f1c8d2c9d62 = { 0xAE57C0DEu, 0x7FFFFFFF, 12, 13, (char*)_ae_slit_07605f1c8d2c9d62_bytes };
static const char _ae_slit_f21faed053603bdd_bytes[] = "weighted_rr";
static const _AeStaticStr _ae_slit_f21faed053603bdd = { 0xAE57C0DEu, 0x7FFFFFFF, 11, 12, (char*)_ae_slit_f21faed053603bdd_bytes };
static const char _ae_slit_3774339cb496f5ea_bytes[] = "/api";
static const _AeStaticStr _ae_slit_3774339cb496f5ea = { 0xAE57C0DEu, 0x7FFFFFFF, 4, 5, (char*)_ae_slit_3774339cb496f5ea_bytes };
typedef struct url_Url url_Url;
typedef struct url_RefParts url_RefParts;
typedef struct url_Url {
    const char* scheme;
    int has_authority;
    int has_userinfo;
    const char* userinfo;
    const char* host;
    int port;
    int has_port;
    const char* path;
    int has_query;
    const char* query;
    int has_fragment;
    const char* fragment;
} url_Url;
static inline AETHER_MAYBE_UNUSED void _aether_drop_url_Url(url_Url* s) {
    if (!s) return;
    aether_heap_str_free(s->scheme); s->scheme = (const char*)0;
    aether_heap_str_free(s->userinfo); s->userinfo = (const char*)0;
    aether_heap_str_free(s->host); s->host = (const char*)0;
    aether_heap_str_free(s->path); s->path = (const char*)0;
    aether_heap_str_free(s->query); s->query = (const char*)0;
    aether_heap_str_free(s->fragment); s->fragment = (const char*)0;
}
static inline AETHER_MAYBE_UNUSED void url_Url_publish(url_Url* s) {
    aether_string_publish(s->scheme);
    aether_string_publish(s->userinfo);
    aether_string_publish(s->host);
    aether_string_publish(s->path);
    aether_string_publish(s->query);
    aether_string_publish(s->fragment);
}
static inline AETHER_MAYBE_UNUSED void _aether_heap_free_url_Url(url_Url* s) {
    if (!s) return;
    _aether_drop_url_Url(s);
    free(s);
}
static inline AETHER_MAYBE_UNUSED void _aether_store_url_Url(url_Url* dst, url_Url src) {
    url_Url old = *dst;
    *dst = src;
    _aether_drop_url_Url(&old);
}
static inline AETHER_MAYBE_UNUSED void _aether_vdrop_url_Url(url_Url volatile* s) {
    url_Url _ae_v = *s; _aether_drop_url_Url(&_ae_v); *s = _ae_v;
}
static inline AETHER_MAYBE_UNUSED void _aether_udrop_url_Url(const void* p) {
    _aether_vdrop_url_Url((url_Url volatile*)p);
}
static inline AETHER_MAYBE_UNUSED void _aether_vstore_url_Url(url_Url volatile* dst, url_Url src) {
    url_Url _ae_v = *dst; _aether_store_url_Url(&_ae_v, src); *dst = _ae_v;
}
static inline AETHER_MAYBE_UNUSED url_Url _aether_copy_url_Url(url_Url src) {
    src.scheme = aether_uniform_heap_str(src.scheme, 0);
    src.userinfo = aether_uniform_heap_str(src.userinfo, 0);
    src.host = aether_uniform_heap_str(src.host, 0);
    src.path = aether_uniform_heap_str(src.path, 0);
    src.query = aether_uniform_heap_str(src.query, 0);
    src.fragment = aether_uniform_heap_str(src.fragment, 0);
    return src;
}
static inline AETHER_MAYBE_UNUSED void _aether_dup_each_url_Url(url_Url* into, url_Url const volatile* src, int n) {
    for (int _ae_g_k = 0; _ae_g_k < n; _ae_g_k++) into[_ae_g_k] = _aether_copy_url_Url(src[_ae_g_k]);
}
static inline AETHER_MAYBE_UNUSED url_Url _aether_move_url_Url(url_Url* s) {
    url_Url v = *s;
    s->scheme = (const char*)0;
    s->userinfo = (const char*)0;
    s->host = (const char*)0;
    s->path = (const char*)0;
    s->query = (const char*)0;
    s->fragment = (const char*)0;
    return v;
}
static inline AETHER_MAYBE_UNUSED url_Url _aether_volatile_move_url_Url(url_Url volatile* s) {
    url_Url v = *s; url_Url w = v; (void)_aether_move_url_Url(&w); *s = w; return v;
}
static inline AETHER_MAYBE_UNUSED void _aether_cell_drop_url_Url(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _aether_drop_url_Url((url_Url*)(void*)cell); free(h); }
}

typedef struct url_RefParts {
    const char* scheme;
    int has_authority;
    const char* authority;
    const char* path;
    int has_query;
    const char* query;
    int has_fragment;
    const char* fragment;
} url_RefParts;
static inline AETHER_MAYBE_UNUSED void _aether_drop_url_RefParts(url_RefParts* s) {
    if (!s) return;
    aether_heap_str_free(s->scheme); s->scheme = (const char*)0;
    aether_heap_str_free(s->authority); s->authority = (const char*)0;
    aether_heap_str_free(s->path); s->path = (const char*)0;
    aether_heap_str_free(s->query); s->query = (const char*)0;
    aether_heap_str_free(s->fragment); s->fragment = (const char*)0;
}
static inline AETHER_MAYBE_UNUSED void url_RefParts_publish(url_RefParts* s) {
    aether_string_publish(s->scheme);
    aether_string_publish(s->authority);
    aether_string_publish(s->path);
    aether_string_publish(s->query);
    aether_string_publish(s->fragment);
}
static inline AETHER_MAYBE_UNUSED void _aether_heap_free_url_RefParts(url_RefParts* s) {
    if (!s) return;
    _aether_drop_url_RefParts(s);
    free(s);
}
static inline AETHER_MAYBE_UNUSED void _aether_store_url_RefParts(url_RefParts* dst, url_RefParts src) {
    url_RefParts old = *dst;
    *dst = src;
    _aether_drop_url_RefParts(&old);
}
static inline AETHER_MAYBE_UNUSED void _aether_vdrop_url_RefParts(url_RefParts volatile* s) {
    url_RefParts _ae_v = *s; _aether_drop_url_RefParts(&_ae_v); *s = _ae_v;
}
static inline AETHER_MAYBE_UNUSED void _aether_udrop_url_RefParts(const void* p) {
    _aether_vdrop_url_RefParts((url_RefParts volatile*)p);
}
static inline AETHER_MAYBE_UNUSED void _aether_vstore_url_RefParts(url_RefParts volatile* dst, url_RefParts src) {
    url_RefParts _ae_v = *dst; _aether_store_url_RefParts(&_ae_v, src); *dst = _ae_v;
}
static inline AETHER_MAYBE_UNUSED url_RefParts _aether_copy_url_RefParts(url_RefParts src) {
    src.scheme = aether_uniform_heap_str(src.scheme, 0);
    src.authority = aether_uniform_heap_str(src.authority, 0);
    src.path = aether_uniform_heap_str(src.path, 0);
    src.query = aether_uniform_heap_str(src.query, 0);
    src.fragment = aether_uniform_heap_str(src.fragment, 0);
    return src;
}
static inline AETHER_MAYBE_UNUSED void _aether_dup_each_url_RefParts(url_RefParts* into, url_RefParts const volatile* src, int n) {
    for (int _ae_g_k = 0; _ae_g_k < n; _ae_g_k++) into[_ae_g_k] = _aether_copy_url_RefParts(src[_ae_g_k]);
}
static inline AETHER_MAYBE_UNUSED url_RefParts _aether_move_url_RefParts(url_RefParts* s) {
    url_RefParts v = *s;
    s->scheme = (const char*)0;
    s->authority = (const char*)0;
    s->path = (const char*)0;
    s->query = (const char*)0;
    s->fragment = (const char*)0;
    return v;
}
static inline AETHER_MAYBE_UNUSED url_RefParts _aether_volatile_move_url_RefParts(url_RefParts volatile* s) {
    url_RefParts v = *s; url_RefParts w = v; (void)_aether_move_url_RefParts(&w); *s = w; return v;
}
static inline AETHER_MAYBE_UNUSED void _aether_cell_drop_url_RefParts(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _aether_drop_url_RefParts((url_RefParts*)(void*)cell); free(h); }
}

typedef struct { const char* _0; const char* _1; } _tuple_string_string;

/* Ownership of composite values (#2921): retain and drop every part. */
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_string_string(_tuple_string_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_string_string(_tuple_string_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_string_string(_tuple_string_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_retain_arr3_str(const char** p);
static inline AETHER_MAYBE_UNUSED void _ae_drop_arr3_str(const char** p);
static inline AETHER_MAYBE_UNUSED void _ae_publish_arr3_str(const char** p);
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
static inline AETHER_MAYBE_UNUSED void _ae_retain_arr3_str(const char** p) {
  for (int _i = 0; _i < 3; _i++) {
    p[_i] = aether_uniform_heap_str(p[_i], 0);
  }
}
static inline AETHER_MAYBE_UNUSED void _ae_drop_arr3_str(const char** p) {
  for (int _i = 0; _i < 3; _i++) {
    aether_heap_str_free(p[_i]); p[_i] = (const char*)0;
  }
}
static inline AETHER_MAYBE_UNUSED void _ae_publish_arr3_str(const char** p) {
  for (int _i = 0; _i < 3; _i++) {
    aether_string_publish(p[_i]);
  }
}
static AETHER_MAYBE_UNUSED void _ae_drop_unwind_arr3_str(const void* p) {
    _ae_drop_arr3_str((const char**)(void*)p);
}
static AETHER_MAYBE_UNUSED void _ae_cell_release_arr3_str(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _ae_drop_arr3_str((const char**)(void*)cell); free(h); }
}
// Forward declarations
void answer_a(void*, void*, void*);
void answer_b(void*, void*, void*);
void answer_c(void*, void*, void*);
void* ae_listen(void);
const char* url_of(void*);
static inline AETHER_MAYBE_UNUSED const char* ae_http_status_text(int);
static inline AETHER_MAYBE_UNUSED _tuple_string_string http_response_result(void*);
static inline AETHER_MAYBE_UNUSED _tuple_string_string http_get(const char*);
static inline AETHER_MAYBE_UNUSED const char* http_server_bind(void*, const char*, int);
static inline AETHER_MAYBE_UNUSED const char* http_server_error_or(void*, const char*);
static inline AETHER_MAYBE_UNUSED const char* http_server_start_background(void*);
static inline AETHER_MAYBE_UNUSED void* proxy_upstream_pool_new(const char*, int, int, int);
static inline AETHER_MAYBE_UNUSED void proxy_upstream_pool_free(void*);
static inline AETHER_MAYBE_UNUSED const char* proxy_upstream_add(void*, const char*, int);
static inline AETHER_MAYBE_UNUSED const char* proxy_breaker_configure(void*, int, int, int);
static inline AETHER_MAYBE_UNUSED void* proxy_opts_new(void);
static inline AETHER_MAYBE_UNUSED void proxy_opts_free(void*);
static inline AETHER_MAYBE_UNUSED const char* proxy_opts_set_xforwarded(void*, int, int, int);
static inline AETHER_MAYBE_UNUSED const char* proxy_mount(void*, const char*, void*, void*);
static inline AETHER_MAYBE_UNUSED void* proxy_pool(const char*, int, int, int);
static inline AETHER_MAYBE_UNUSED void proxy_upstream(const char*, int);
static inline AETHER_MAYBE_UNUSED void proxy_breaker(int, int, int);
static inline AETHER_MAYBE_UNUSED _tuple_string_string map_get_string(void*, const char*);

// Extern C function: http_get_raw
void* http_get_raw(const char*);

// Extern C function: http_get_with_timeout_raw
void* http_get_with_timeout_raw(const char*, int);

// Extern C function: http_get_with_timeout_ns_raw
void* http_get_with_timeout_ns_raw(const char*, int64_t);

// Extern C function: http_post_raw
void* http_post_raw(const char*, const char*, const char*);

// Extern C function: http_put_raw
void* http_put_raw(const char*, const char*, const char*);

// Extern C function: http_delete_raw
void* http_delete_raw(const char*);

// Extern C function: http_response_free
void http_response_free(void*);

// Extern C function: http_response_status_code
int http_response_status_code(void*);

// Extern C function: http_response_body_str
const char* http_response_body_str(void*);

// Extern C function: http_response_headers_str
const char* http_response_headers_str(void*);

// Extern C function: http_response_status
int http_response_status(void*);

// Extern C function: http_response_body
const char* http_response_body(void*);

// Extern C function: http_response_headers
const char* http_response_headers(void*);

// Extern C function: http_response_error
const char* http_response_error(void*);

// Extern C function: http_response_ok
int http_response_ok(void*);

// Extern C function: http_status_text
const char* http_status_text(int);

// Extern C function: string_concat
const char* string_concat(const char*, const char*);

// Extern C function: http_server_create
void* http_server_create(int);

// Extern C function: http_server_bind_raw
int http_server_bind_raw(void*, const char*, int);

// Extern C function: http_server_error
const char* http_server_error(void*);

// Extern C function: http_server_port
int http_server_port(void*);

// Extern C function: http_server_set_host
void http_server_set_host(void*, const char*);

// Extern C function: http_server_start_raw
int http_server_start_raw(void*);

// Extern C function: http_server_start_background_raw
int http_server_start_background_raw(void*);

// Extern C function: http_server_stop
void http_server_stop(void*);

// Extern C function: http_server_free
void http_server_free(void*);

// Extern C function: http_server_set_tls_raw
const char* http_server_set_tls_raw(void*, const char*, const char*);

// Extern C function: http_server_set_tls_pem_raw
const char* http_server_set_tls_pem_raw(void*, const char*, const char*);

// Extern C function: http_server_set_tls_backend_raw
const char* http_server_set_tls_backend_raw(void*, const char*);

// Extern C function: aether_tls_kx_policy_set
int aether_tls_kx_policy_set(int, int);

// Extern C function: http_server_set_h2_raw
const char* http_server_set_h2_raw(void*, int);

// Extern C function: http_server_allow_h2_older_nghttp2_raw
const char* http_server_allow_h2_older_nghttp2_raw(void*);

// Extern C function: http_server_set_h2_concurrent_dispatch_raw
const char* http_server_set_h2_concurrent_dispatch_raw(void*, int);

// Extern C function: http_server_set_multi_accept_raw
const char* http_server_set_multi_accept_raw(void*, int);

// Extern C function: http_server_set_keepalive_raw
const char* http_server_set_keepalive_raw(void*, int, int, int64_t);

// Extern C function: http_server_set_max_body_raw
const char* http_server_set_max_body_raw(void*, int64_t);

// Extern C function: http_server_set_head_timeout_raw
const char* http_server_set_head_timeout_raw(void*, int64_t);

// Extern C function: http_server_set_body_timeout_raw
const char* http_server_set_body_timeout_raw(void*, int64_t, int64_t);

// Extern C function: http_server_set_body_rate_window_raw
const char* http_server_set_body_rate_window_raw(void*, int64_t);

// Extern C function: http_server_set_tls_handshake_timeout_raw
const char* http_server_set_tls_handshake_timeout_raw(void*, int64_t);

// Extern C function: http_server_set_h2_max_age_raw
const char* http_server_set_h2_max_age_raw(void*, int64_t);

// Extern C function: http_server_set_loop_max_connections_raw
const char* http_server_set_loop_max_connections_raw(void*, int);

// Extern C function: http_server_set_park_max_connections_raw
const char* http_server_set_park_max_connections_raw(void*, int);

// Extern C function: http_server_set_max_connections_per_ip_raw
const char* http_server_set_max_connections_per_ip_raw(void*, int, int);

// Extern C function: http_server_shutdown_graceful_raw
const char* http_server_shutdown_graceful_raw(void*, int64_t);

// Extern C function: http_server_monitor_listening_raw
void http_server_monitor_listening_raw(void*, _AeClosure);

// Extern C function: http_server_monitor_stopped_raw
void http_server_monitor_stopped_raw(void*, _AeClosure);

// Extern C function: http_server_monitor_null_raw
void http_server_monitor_null_raw(void*);

// Extern C function: http_server_has_monitor
int http_server_has_monitor(void*);

// Extern C function: http_server_monitor_tls
int http_server_monitor_tls(void);

// Extern C function: string_contains
int string_contains(const char*, const char*);

// Extern C function: http_server_set_health_probes_raw
const char* http_server_set_health_probes_raw(void*, const char*, const char*, void*, void*);

// Extern C function: http_server_set_access_log_raw
const char* http_server_set_access_log_raw(void*, const char*, const char*);

// Extern C function: http_server_set_metrics_raw
const char* http_server_set_metrics_raw(void*, const char*);

// Extern C function: http_server_sse
void http_server_sse(void*, const char*, void*, void*);

// Extern C function: http_sse_send_event
int http_sse_send_event(void*, const char*, const char*);

// Extern C function: http_sse_send_event_id
int http_sse_send_event_id(void*, const char*, const char*, const char*);

// Extern C function: http_sse_send_event_full
int http_sse_send_event_full(void*, const char*, const char*, const char*, int);

// Extern C function: http_response_sse_upgrade_raw
void* http_response_sse_upgrade_raw(void*);

// Extern C function: http_sse_close
void http_sse_close(void*);

// Extern C function: http_sse_send_comment
int http_sse_send_comment(void*, const char*);

// Extern C function: http_response_begin_chunked_raw
void* http_response_begin_chunked_raw(void*);

// Extern C function: http_chunked_write
int http_chunked_write(void*, void*, int);

// Extern C function: http_chunked_end
int http_chunked_end(void*);

// Extern C function: http_server_websocket
void http_server_websocket(void*, const char*, void*, void*);

// Extern C function: http_ws_send_text
int http_ws_send_text(void*, const char*);

// Extern C function: http_ws_send_binary
int http_ws_send_binary(void*, void*, int);

// Extern C function: http_ws_recv
int http_ws_recv(void*);

// Extern C function: http_ws_recv_timeout
int http_ws_recv_timeout(void*, int);

// Extern C function: http_ws_poll
int http_ws_poll(void*, int);

// Extern C function: http_ws_fd
int http_ws_fd(void*);

// Extern C function: http_ws_message_data
const char* http_ws_message_data(void*);

// Extern C function: http_ws_message_length
int http_ws_message_length(void*);

// Extern C function: http_ws_close
const char* http_ws_close(void*, int, const char*);

// Extern C function: http_ws_connect
void* http_ws_connect(const char*);

// Extern C function: http_ws_client_free
void http_ws_client_free(void*);

// Extern C function: http_ws_set_max_message_raw
const char* http_ws_set_max_message_raw(void*, int64_t);

// Extern C function: http_server_set_ws_max_message_raw
const char* http_server_set_ws_max_message_raw(void*, int64_t);

// Extern C function: aether_string_raw_ptr
void* aether_string_raw_ptr(void*);

// Extern C function: http_server_drain_connection
void http_server_drain_connection(void*, int);

// Extern C function: http_server_add_route
void http_server_add_route(void*, const char*, const char*, void*, void*);

// Extern C function: http_server_get
void http_server_get(void*, const char*, void*, void*);

// Extern C function: http_server_post
void http_server_post(void*, const char*, void*, void*);

// Extern C function: http_server_put
void http_server_put(void*, const char*, void*, void*);

// Extern C function: http_server_delete
void http_server_delete(void*, const char*, void*, void*);

// Extern C function: http_server_use_middleware
void http_server_use_middleware(void*, void*, void*);

// Extern C function: http_server_use_middleware_loop_safe
void http_server_use_middleware_loop_safe(void*, void*, void*, void*);

// Extern C function: http_get_header
const char* http_get_header(void*, const char*);

// Extern C function: http_get_query_param
const char* http_get_query_param(void*, const char*);

// Extern C function: http_get_path_param
const char* http_get_path_param(void*, const char*);

// Extern C function: http_request_free
void http_request_free(void*);

// Extern C function: http_response_create
void* http_response_create(void);

// Extern C function: http_response_set_status
void http_response_set_status(void*, int);

// Extern C function: http_response_get_status
int http_response_get_status(void*);

// Extern C function: http_response_set_header
void http_response_set_header(void*, const char*, const char*);

// Extern C function: http_response_add_header
void http_response_add_header(void*, const char*, const char*);

// Extern C function: http_response_clear_headers
void http_response_clear_headers(void*);

// Extern C function: http_response_set_body
void http_response_set_body(void*, const char*);

// Extern C function: http_response_set_body_n
void http_response_set_body_n(void*, void*, int);

// Extern C function: http_response_accept_tunnel
void* http_response_accept_tunnel(void*);

// Extern C function: http_response_json
void http_response_json(void*, const char*);

// Extern C function: http_server_response_free
void http_server_response_free(void*);

// Extern C function: http_server_set_actor_handler
void http_server_set_actor_handler(void*, void*, void*, void*, void*);

// Extern C function: http_request_method
const char* http_request_method(void*);

// Extern C function: http_request_path
const char* http_request_path(void*);

// Extern C function: http_request_body
const char* http_request_body(void*);

// Extern C function: http_request_body_length
int64_t http_request_body_length(void*);

// Extern C function: http_request_body_read_raw
int http_request_body_read_raw(void*, int64_t, int);

// Extern C function: http_request_body_complete
int http_request_body_complete(void*);

// Extern C function: http_get_request_body_read
void* http_get_request_body_read(void);

// Extern C function: http_get_request_body_read_length
int http_get_request_body_read_length(void);

// Extern C function: http_release_request_body_read
void http_release_request_body_read(void);

// Extern C function: string_new_with_length
const char* string_new_with_length(void*, size_t);

// Extern C function: http_request_query
const char* http_request_query(void*);

// Extern C function: http_request_remote_addr
const char* http_request_remote_addr(void*);

// Extern C function: http_request_remote_port
int http_request_remote_port(void*);

// Extern C function: http_request_conn_id
int64_t http_request_conn_id(void*);

// Extern C function: http_server_on_conn_close
void http_server_on_conn_close(void*, void*, void*);

// Extern C function: http_request_local_addr
const char* http_request_local_addr(void*);

// Extern C function: http_request_local_port
int http_request_local_port(void*);

// Extern C function: http_request_scheme
const char* http_request_scheme(void*);

// Extern C function: http_request_is_tls
int http_request_is_tls(void*);

// Extern C function: http_request_http_version
const char* http_request_http_version(void*);

// Extern C function: http_request_header_count
int http_request_header_count(void*);

// Extern C function: http_request_header_name
const char* http_request_header_name(void*, int);

// Extern C function: http_request_header_value
const char* http_request_header_value(void*, int);

// Extern C function: http_serve_static
void http_serve_static(void*, void*, const char*);

// Extern C function: http_serve_file
void http_serve_file(void*, const char*);

// Extern C function: http_mime_type
const char* http_mime_type(const char*);

// Extern C function: ae_io_await
int ae_io_await(int);

// Extern C function: ae_io_cancel
void ae_io_cancel(int);

// Extern C function: aether_proxy_lb_algo_from_string
int aether_proxy_lb_algo_from_string(const char*);

// Extern C function: aether_proxy_pool_new
void* aether_proxy_pool_new(int, int, int, int);

// Extern C function: aether_proxy_pool_free
void aether_proxy_pool_free(void*);

// Extern C function: aether_proxy_upstream_add
const char* aether_proxy_upstream_add(void*, const char*, int);

// Extern C function: aether_proxy_upstream_remove
const char* aether_proxy_upstream_remove(void*, const char*);

// Extern C function: aether_proxy_upstream_drain
const char* aether_proxy_upstream_drain(void*, const char*);

// Extern C function: aether_proxy_upstream_undrain
const char* aether_proxy_upstream_undrain(void*, const char*);

// Extern C function: aether_proxy_rate_limit_set
const char* aether_proxy_rate_limit_set(void*, int, int);

// Extern C function: aether_proxy_pool_set_cookie_name
const char* aether_proxy_pool_set_cookie_name(void*, const char*);

// Extern C function: aether_proxy_pool_metrics_text
const char* aether_proxy_pool_metrics_text(void*);

// Extern C function: aether_proxy_pool_conns
void* aether_proxy_pool_conns(void*);

// Extern C function: aether_proxy_health_checks_enable
const char* aether_proxy_health_checks_enable(void*, const char*, int, int, int, int, int);

// Extern C function: aether_proxy_breaker_configure
const char* aether_proxy_breaker_configure(void*, int, int, int);

// Extern C function: aether_proxy_cache_key_strategy_from_string
int aether_proxy_cache_key_strategy_from_string(const char*);

// Extern C function: aether_proxy_cache_new
void* aether_proxy_cache_new(int, int, int, int);

// Extern C function: aether_proxy_cache_free
void aether_proxy_cache_free(void*);

// Extern C function: aether_proxy_opts_new
void* aether_proxy_opts_new(void);

// Extern C function: aether_proxy_opts_free
void aether_proxy_opts_free(void*);

// Extern C function: aether_proxy_opts_set_strip_prefix
const char* aether_proxy_opts_set_strip_prefix(void*, const char*);

// Extern C function: aether_proxy_opts_set_preserve_host
const char* aether_proxy_opts_set_preserve_host(void*, int);

// Extern C function: aether_proxy_opts_set_xforwarded
const char* aether_proxy_opts_set_xforwarded(void*, int, int, int);

// Extern C function: aether_proxy_opts_bind_cache
const char* aether_proxy_opts_bind_cache(void*, void*);

// Extern C function: aether_proxy_opts_set_body_cap
const char* aether_proxy_opts_set_body_cap(void*, int);

// Extern C function: aether_proxy_opts_set_retry_policy
const char* aether_proxy_opts_set_retry_policy(void*, int, int);

// Extern C function: aether_proxy_opts_set_trace_inject
const char* aether_proxy_opts_set_trace_inject(void*, int);

// Extern C function: aether_proxy_use_reverse_proxy
const char* aether_proxy_use_reverse_proxy(void*, const char*, void*, void*);

// Extern C function: aether_proxy_use_reverse_proxy_methods
const char* aether_proxy_use_reverse_proxy_methods(void*, const char*, void*, void*, const char*);

// Extern C function: aether_proxy_use_reverse_proxy_match
const char* aether_proxy_use_reverse_proxy_match(void*, const char*, void*, void*, const char*);

// Extern C function: aether_proxy_use_simple_proxy
const char* aether_proxy_use_simple_proxy(void*, const char*, const char*, int);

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

// Extern C function: aether_string_length_inline (@c_import, header owns the prototype)
// Extern C function: aether_string_char_at_inline (@c_import, header owns the prototype)
// Extern C function: string_seq_cons_adopt
StringSeq* string_seq_cons_adopt(const char*, StringSeq*);

// Extern C function: aether_bytes_new
void* aether_bytes_new(int);

// Extern C function: aether_bytes_from_ptr
void* aether_bytes_from_ptr(void*, int);

// Extern C function: aether_bytes_string_from_ptr
const char* aether_bytes_string_from_ptr(void*, int);

// Extern C function: aether_bytes_length
int aether_bytes_length(void*);

// Extern C function: aether_bytes_capacity
int aether_bytes_capacity(void*);

// Extern C function: aether_bytes_set_length
int aether_bytes_set_length(void*, int);

// Extern C function: aether_bytes_data
void* aether_bytes_data(void*);

// Extern C function: aether_bytes_set
int aether_bytes_set(void*, int, int);

// Extern C function: aether_bytes_get
int aether_bytes_get(void*, int);

// Extern C function: aether_bytes_set_le16
int aether_bytes_set_le16(void*, int, int);

// Extern C function: aether_bytes_get_le16
int aether_bytes_get_le16(void*, int);

// Extern C function: aether_bytes_set_le32
int aether_bytes_set_le32(void*, int, int);

// Extern C function: aether_bytes_get_le32
int aether_bytes_get_le32(void*, int);

// Extern C function: aether_bytes_set_le64
int aether_bytes_set_le64(void*, int, int64_t);

// Extern C function: aether_bytes_get_le64
int64_t aether_bytes_get_le64(void*, int);

// Extern C function: aether_bytes_set_be16
int aether_bytes_set_be16(void*, int, int);

// Extern C function: aether_bytes_get_be16
int aether_bytes_get_be16(void*, int);

// Extern C function: aether_bytes_set_be32
int aether_bytes_set_be32(void*, int, int);

// Extern C function: aether_bytes_get_be32
int aether_bytes_get_be32(void*, int);

// Extern C function: aether_bytes_set_be64
int aether_bytes_set_be64(void*, int, int64_t);

// Extern C function: aether_bytes_get_be64
int64_t aether_bytes_get_be64(void*, int);

// Extern C function: aether_bytes_copy_from_string
int aether_bytes_copy_from_string(void*, int, const char*, int);

// Extern C function: aether_bytes_copy_from_bytes
int aether_bytes_copy_from_bytes(void*, int, void*, int, int);

// Extern C function: aether_bytes_copy_within
int aether_bytes_copy_within(void*, int, int, int);

// Extern C function: aether_bytes_copy_from_ptr
int aether_bytes_copy_from_ptr(void*, int, void*, int);

// Extern C function: aether_bytes_finish
const char* aether_bytes_finish(void*, int);

// Extern C function: aether_bytes_to_string
const char* aether_bytes_to_string(void*, int);

// Extern C function: aether_bytes_free
void aether_bytes_free(void*);

// Extern C function: aether_bytes_wipe
void aether_bytes_wipe(void*);

// Extern C function: aether_bytes_wipe_free
void aether_bytes_wipe_free(void*);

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

// Extern C function: intarr_new_raw
void* intarr_new_raw(int);

// Extern C function: intarr_new_filled_raw
void* intarr_new_filled_raw(int, int);

// Extern C function: intarr_size
int intarr_size(void*);

// Extern C function: intarr_get_raw
int intarr_get_raw(void*, int);

// Extern C function: intarr_set_raw
void intarr_set_raw(void*, int, int);

// Extern C function: intarr_get_unchecked (@c_import, header owns the prototype)
// Extern C function: intarr_set_unchecked (@c_import, header owns the prototype)
// Extern C function: intarr_fill
void intarr_fill(void*, int);

// Extern C function: intarr_free
void intarr_free(void*);

// Extern C function: string_list_new
void* string_list_new(void);

// Extern C function: string_list_add
int string_list_add(void*, const char*);

// Extern C function: string_list_get
const char* string_list_get(void*, int);

// Extern C function: string_list_set
void string_list_set(void*, int, const char*);

// Extern C function: string_list_size
int string_list_size(void*);

// Extern C function: string_list_remove
void string_list_remove(void*, int);

// Extern C function: string_list_clear
void string_list_clear(void*);

// Extern C function: string_list_free
void string_list_free(void*);

// Extern C function: string_list_sort
void string_list_sort(void*, void*);

// Extern C function: string_list_sort_lex
void string_list_sort_lex(void*);

// Extern C function: intarr_new_raw
void* intarr_new_raw(int);

// Extern C function: intarr_new_filled_raw
void* intarr_new_filled_raw(int, int);

// Extern C function: intarr_size
int intarr_size(void*);

// Extern C function: intarr_get_raw
int intarr_get_raw(void*, int);

// Extern C function: intarr_set_raw
void intarr_set_raw(void*, int, int);

// Extern C function: intarr_data (@c_import, header owns the prototype)
// Extern C function: intarr_get_unchecked (@c_import, header owns the prototype)
// Extern C function: intarr_set_unchecked (@c_import, header owns the prototype)
// Extern C function: intarr_fill
void intarr_fill(void*, int);

// Extern C function: intarr_free
void intarr_free(void*);


typedef struct { void* to; const void* from; size_t size; } _AeBack;
static void _ae_write_back(const void* _ae_p) {
    for (const _AeBack* b = (const _AeBack*)_ae_p; b->to; b++) memcpy(b->to, b->from, b->size);
}
static void _ae_defer_0(const void* _ae_p);
static void _ae_defer_1(const void* _ae_p);
static void _ae_defer_2(const void* _ae_p);
static void _ae_defer_3(const void* _ae_p);
static void _ae_defer_4(const void* _ae_p);
static void _ae_defer_5(const void* _ae_p);
static void _ae_defer_6(const void* _ae_p);
// Import: std.http
// Import: std.http.proxy
// Import: std.map
// Import: std.string
#line 22 "examples/03-std/08-proxy-pool.ae"
void answer_a(void* req, void* res, void* ud) {
#line 23 "examples/03-std/08-proxy-pool.ae"
http_response_set_status(res, 200);
#line 24 "examples/03-std/08-proxy-pool.ae"
http_response_set_body(res, "a");
}

#line 27 "examples/03-std/08-proxy-pool.ae"
void answer_b(void* req, void* res, void* ud) {
#line 28 "examples/03-std/08-proxy-pool.ae"
http_response_set_status(res, 200);
#line 29 "examples/03-std/08-proxy-pool.ae"
http_response_set_body(res, "b");
}

#line 32 "examples/03-std/08-proxy-pool.ae"
void answer_c(void* req, void* res, void* ud) {
#line 33 "examples/03-std/08-proxy-pool.ae"
http_response_set_status(res, 200);
#line 34 "examples/03-std/08-proxy-pool.ae"
http_response_set_body(res, "c");
}

#line 39 "examples/03-std/08-proxy-pool.ae"
void* ae_listen(void) {
#line 40 "examples/03-std/08-proxy-pool.ae"
void* s = http_server_create(0);
char* _ae_ad_0; int _ae_ad_0_j; int _ae_ad_r0; 
#line 41 "examples/03-std/08-proxy-pool.ae"
if ((_ae_ad_0 = (char*)(http_server_bind(s, ((const char*)&_ae_slit_aabafe7104d914be), 0)), _ae_ad_0_j = aether_unwind_track_str_place((const void*)&_ae_ad_0, NULL), _ae_ad_r0 = (!string_equals(_ae_ad_0, ((const char*)&_ae_slit_cbf29ce484222325))), aether_unwind_forget_tok(_ae_ad_0_j, (const void*)&_ae_ad_0), aether_heap_str_free(_ae_ad_0), _ae_ad_r0)) {
        {
#line 42 "examples/03-std/08-proxy-pool.ae"
http_server_free(s);
#line 43 "examples/03-std/08-proxy-pool.ae"
            {
                void* _ae_builder_ret = NULL;
#line 43 "examples/03-std/08-proxy-pool.ae"
#line 43 "examples/03-std/08-proxy-pool.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 45 "examples/03-std/08-proxy-pool.ae"
    {
        void* _ae_builder_ret = s;
#line 45 "examples/03-std/08-proxy-pool.ae"
#line 45 "examples/03-std/08-proxy-pool.ae"
        return _ae_builder_ret;
    }
}

#line 48 "examples/03-std/08-proxy-pool.ae"
const char* url_of(void* s) {
#line 49 "examples/03-std/08-proxy-pool.ae"
    {
        const char* _ae_builder_ret = (const char*)(_aether_interp("http://127.0.0.1:%d", (int)http_server_port(s)));
#line 49 "examples/03-std/08-proxy-pool.ae"
#line 49 "examples/03-std/08-proxy-pool.ae"
        return _ae_builder_ret;
    }
}

// Import: std.url
#line 161 "std/http/module.ae"
static inline AETHER_MAYBE_UNUSED const char* ae_http_status_text(int code) {
#line 162 "std/http/module.ae"
    {
        const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(http_status_text(code)), 0);
#line 162 "std/http/module.ae"
#line 162 "std/http/module.ae"
        return _ae_builder_ret;
    }
}

#line 170 "std/http/module.ae"
static inline AETHER_MAYBE_UNUSED _tuple_string_string http_response_result(void* response) {
    const char* err = NULL;
    const char* err_copy = NULL;
    const char* reason = NULL;
    const char* body = NULL;
    const char* body_copy = NULL;
    aether_unwind_track_str_place((const void*)&err, NULL);
    aether_unwind_track_str_place((const void*)&err_copy, NULL);
    aether_unwind_track_str_place((const void*)&reason, NULL);
    aether_unwind_track_str_place((const void*)&body, NULL);
    aether_unwind_track_str_place((const void*)&body_copy, NULL);
#line 171 "std/http/module.ae"
if (response == NULL) {
        {
#line 172 "std/http/module.ae"
            {
                _tuple_string_string _ae_builder_ret = (_tuple_string_string){((const char*)&_ae_slit_cbf29ce484222325), ((const char*)&_ae_slit_74e217b21ed87663)};
#line 172 "std/http/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&body_copy); aether_heap_str_free(body_copy); body_copy = NULL;
                /* deferred */ aether_unwind_forget((const void*)&body); aether_heap_str_free(body); body = NULL;
                /* deferred */ aether_unwind_forget((const void*)&reason); aether_heap_str_free(reason); reason = NULL;
                /* deferred */ aether_unwind_forget((const void*)&err_copy); aether_heap_str_free(err_copy); err_copy = NULL;
                /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 172 "std/http/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 174 "std/http/module.ae"
{ const char* _ae_new = aether_uniform_heap_str((const char*)(http_response_error(response)), 0); const char* _ae_tmp_old = err; err = _ae_new; aether_heap_str_free(_ae_tmp_old); }
const char* _ae_mv1; 
#line 175 "std/http/module.ae"
if (!string_equals(err, ((const char*)&_ae_slit_cbf29ce484222325))) {
        {
#line 176 "std/http/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(string_concat(err, ((const char*)&_ae_slit_cbf29ce484222325)))); const char* _ae_tmp_old = err_copy; err_copy = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 177 "std/http/module.ae"
http_response_free(response);
#line 178 "std/http/module.ae"
            {
                _tuple_string_string _ae_builder_ret = (_tuple_string_string){((const char*)&_ae_slit_cbf29ce484222325), (_ae_mv1 = err_copy, err_copy = NULL, _ae_mv1)};
#line 178 "std/http/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&body_copy); aether_heap_str_free(body_copy); body_copy = NULL;
                /* deferred */ aether_unwind_forget((const void*)&body); aether_heap_str_free(body); body = NULL;
                /* deferred */ aether_unwind_forget((const void*)&reason); aether_heap_str_free(reason); reason = NULL;
                /* deferred */ aether_unwind_forget((const void*)&err_copy); aether_heap_str_free(err_copy); err_copy = NULL;
                /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 178 "std/http/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 180 "std/http/module.ae"
int status = http_response_status(response);
#line 181 "std/http/module.ae"
if ((status < 200) || (status >= 300)) {
        {
#line 182 "std/http/module.ae"
http_response_free(response);
#line 183 "std/http/module.ae"
{ const char* _ae_new = aether_uniform_heap_str((const char*)(http_status_text(status)), 0); const char* _ae_tmp_old = reason; reason = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 184 "std/http/module.ae"
if (string_equals(reason, ((const char*)&_ae_slit_cbf29ce484222325))) {
                {
#line 185 "std/http/module.ae"
                    {
                        _tuple_string_string _ae_builder_ret = (_tuple_string_string){((const char*)&_ae_slit_cbf29ce484222325), (const char*)(_aether_interp("HTTP %d", (int)status))};
#line 185 "std/http/module.ae"
                        /* deferred */ aether_unwind_forget((const void*)&body_copy); aether_heap_str_free(body_copy); body_copy = NULL;
                        /* deferred */ aether_unwind_forget((const void*)&body); aether_heap_str_free(body); body = NULL;
                        /* deferred */ aether_unwind_forget((const void*)&reason); aether_heap_str_free(reason); reason = NULL;
                        /* deferred */ aether_unwind_forget((const void*)&err_copy); aether_heap_str_free(err_copy); err_copy = NULL;
                        /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 185 "std/http/module.ae"
                        return _ae_builder_ret;
                    }
                }
            }
#line 187 "std/http/module.ae"
            {
                _tuple_string_string _ae_builder_ret = (_tuple_string_string){((const char*)&_ae_slit_cbf29ce484222325), (const char*)(_aether_interp("HTTP %d %s", (int)status, (const void*)(reason)))};
#line 187 "std/http/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&body_copy); aether_heap_str_free(body_copy); body_copy = NULL;
                /* deferred */ aether_unwind_forget((const void*)&body); aether_heap_str_free(body); body = NULL;
                /* deferred */ aether_unwind_forget((const void*)&reason); aether_heap_str_free(reason); reason = NULL;
                /* deferred */ aether_unwind_forget((const void*)&err_copy); aether_heap_str_free(err_copy); err_copy = NULL;
                /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 187 "std/http/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 189 "std/http/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(http_response_body(response))); const char* _ae_tmp_old = body; body = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 190 "std/http/module.ae"
{ const char* _ae_new = (const char*)(aether_string_adopt(string_concat(body, ((const char*)&_ae_slit_cbf29ce484222325)))); const char* _ae_tmp_old = body_copy; body_copy = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 191 "std/http/module.ae"
http_response_free(response);
const char* _ae_mv2; 
#line 192 "std/http/module.ae"
    {
        _tuple_string_string _ae_builder_ret = (_tuple_string_string){(_ae_mv2 = body_copy, body_copy = NULL, _ae_mv2), ((const char*)&_ae_slit_cbf29ce484222325)};
#line 192 "std/http/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&body_copy); aether_heap_str_free(body_copy); body_copy = NULL;
        /* deferred */ aether_unwind_forget((const void*)&body); aether_heap_str_free(body); body = NULL;
        /* deferred */ aether_unwind_forget((const void*)&reason); aether_heap_str_free(reason); reason = NULL;
        /* deferred */ aether_unwind_forget((const void*)&err_copy); aether_heap_str_free(err_copy); err_copy = NULL;
        /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 192 "std/http/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&body_copy); aether_heap_str_free(body_copy); body_copy = NULL;
    /* deferred */ aether_unwind_forget((const void*)&body); aether_heap_str_free(body); body = NULL;
    /* deferred */ aether_unwind_forget((const void*)&reason); aether_heap_str_free(reason); reason = NULL;
    /* deferred */ aether_unwind_forget((const void*)&err_copy); aether_heap_str_free(err_copy); err_copy = NULL;
    /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
}

#line 196 "std/http/module.ae"
static inline AETHER_MAYBE_UNUSED _tuple_string_string http_get(const char* url) {
_tuple_string_string _ae_ct3; 
#line 197 "std/http/module.ae"
    {
        _tuple_string_string _ae_builder_ret = (_ae_ct3 = http_response_result(http_get_raw(aether_string_data(url))), _ae_ct3);
#line 197 "std/http/module.ae"
#line 197 "std/http/module.ae"
        return _ae_builder_ret;
    }
}

#line 1003 "std/http/module.ae"
static inline AETHER_MAYBE_UNUSED const char* http_server_bind(void* server, const char* host, int port) {
#line 1004 "std/http/module.ae"
int rc = http_server_bind_raw(server, aether_string_data(host), port);
#line 1005 "std/http/module.ae"
if (rc < 0) {
        {
#line 1006 "std/http/module.ae"
            {
                const char* _ae_builder_ret = (const char*)(http_server_error_or(server, ((const char*)&_ae_slit_e184fa6061dd9f7b)));
#line 1006 "std/http/module.ae"
#line 1006 "std/http/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1008 "std/http/module.ae"
    {
        const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 1008 "std/http/module.ae"
#line 1008 "std/http/module.ae"
        return _ae_builder_ret;
    }
}

#line 1012 "std/http/module.ae"
static inline AETHER_MAYBE_UNUSED const char* http_server_error_or(void* server, const char* fallback) {
    const char* why = NULL;
    aether_unwind_track_str_place((const void*)&why, NULL);
#line 1013 "std/http/module.ae"
{ const char* _ae_new = aether_uniform_heap_str((const char*)(http_server_error(server)), 0); const char* _ae_tmp_old = why; why = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 1014 "std/http/module.ae"
if (string_equals(why, ((const char*)&_ae_slit_cbf29ce484222325))) {
        {
#line 1015 "std/http/module.ae"
            {
                const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(fallback), 0);
#line 1015 "std/http/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&why); aether_heap_str_free(why); why = NULL;
#line 1015 "std/http/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1017 "std/http/module.ae"
    {
        const char* _ae_builder_ret = (const char*)(aether_string_adopt(string_concat(why, ((const char*)&_ae_slit_cbf29ce484222325))));
#line 1017 "std/http/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&why); aether_heap_str_free(why); why = NULL;
#line 1017 "std/http/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&why); aether_heap_str_free(why); why = NULL;
}

#line 1042 "std/http/module.ae"
static inline AETHER_MAYBE_UNUSED const char* http_server_start_background(void* server) {
#line 1043 "std/http/module.ae"
int rc = http_server_start_background_raw(server);
#line 1044 "std/http/module.ae"
if (rc < 0) {
        {
#line 1045 "std/http/module.ae"
            {
                const char* _ae_builder_ret = (const char*)(http_server_error_or(server, ((const char*)&_ae_slit_6e92e3c858788fe7)));
#line 1045 "std/http/module.ae"
#line 1045 "std/http/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1047 "std/http/module.ae"
    {
        const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 1047 "std/http/module.ae"
#line 1047 "std/http/module.ae"
        return _ae_builder_ret;
    }
}

#line 144 "std/http/proxy/module.ae"
static inline AETHER_MAYBE_UNUSED void* proxy_upstream_pool_new(const char* lb_algo, int request_timeout_sec, int dial_timeout_ms, int max_inflight_per_up) {
#line 148 "std/http/proxy/module.ae"
int algo = aether_proxy_lb_algo_from_string(aether_string_data(lb_algo));
#line 149 "std/http/proxy/module.ae"
if (algo < 0) {
        {
#line 150 "std/http/proxy/module.ae"
            {
                void* _ae_builder_ret = (void*)(intptr_t)(0);
#line 150 "std/http/proxy/module.ae"
#line 150 "std/http/proxy/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 152 "std/http/proxy/module.ae"
    {
        void* _ae_builder_ret = aether_proxy_pool_new(algo, request_timeout_sec, dial_timeout_ms, max_inflight_per_up);
#line 152 "std/http/proxy/module.ae"
#line 152 "std/http/proxy/module.ae"
        return _ae_builder_ret;
    }
}

#line 158 "std/http/proxy/module.ae"
static inline AETHER_MAYBE_UNUSED void proxy_upstream_pool_free(void* pool) {
#line 159 "std/http/proxy/module.ae"
aether_proxy_pool_free(pool);
}

#line 164 "std/http/proxy/module.ae"
static inline AETHER_MAYBE_UNUSED const char* proxy_upstream_add(void* pool, const char* base_url, int weight) {
#line 165 "std/http/proxy/module.ae"
    {
        const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(aether_proxy_upstream_add(pool, aether_string_data(base_url), weight)), 0);
#line 165 "std/http/proxy/module.ae"
#line 165 "std/http/proxy/module.ae"
        return _ae_builder_ret;
    }
}

#line 264 "std/http/proxy/module.ae"
static inline AETHER_MAYBE_UNUSED const char* proxy_breaker_configure(void* pool, int failure_threshold, int open_duration_ms, int half_open_max) {
#line 268 "std/http/proxy/module.ae"
    {
        const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(aether_proxy_breaker_configure(pool, failure_threshold, open_duration_ms, half_open_max)), 0);
#line 268 "std/http/proxy/module.ae"
#line 268 "std/http/proxy/module.ae"
        return _ae_builder_ret;
    }
}

#line 298 "std/http/proxy/module.ae"
static inline AETHER_MAYBE_UNUSED void* proxy_opts_new(void) {
#line 299 "std/http/proxy/module.ae"
    {
        void* _ae_builder_ret = aether_proxy_opts_new();
#line 299 "std/http/proxy/module.ae"
#line 299 "std/http/proxy/module.ae"
        return _ae_builder_ret;
    }
}

#line 302 "std/http/proxy/module.ae"
static inline AETHER_MAYBE_UNUSED void proxy_opts_free(void* opts) {
#line 303 "std/http/proxy/module.ae"
aether_proxy_opts_free(opts);
}

#line 322 "std/http/proxy/module.ae"
static inline AETHER_MAYBE_UNUSED const char* proxy_opts_set_xforwarded(void* opts, int xff, int xfp, int xfh) {
#line 323 "std/http/proxy/module.ae"
    {
        const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(aether_proxy_opts_set_xforwarded(opts, xff, xfp, xfh)), 0);
#line 323 "std/http/proxy/module.ae"
#line 323 "std/http/proxy/module.ae"
        return _ae_builder_ret;
    }
}

#line 369 "std/http/proxy/module.ae"
static inline AETHER_MAYBE_UNUSED const char* proxy_mount(void* server, const char* path_prefix, void* pool, void* opts) {
#line 373 "std/http/proxy/module.ae"
    {
        const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(aether_proxy_use_reverse_proxy(server, aether_string_data(path_prefix), pool, opts)), 0);
#line 373 "std/http/proxy/module.ae"
#line 373 "std/http/proxy/module.ae"
        return _ae_builder_ret;
    }
}

#line 440 "std/http/proxy/module.ae"
static inline AETHER_MAYBE_UNUSED void* proxy_pool(const char* lb_algo, int request_timeout_sec, int dial_timeout_ms, int max_inflight_per_up) {
#line 444 "std/http/proxy/module.ae"
    {
        void* _ae_builder_ret = proxy_upstream_pool_new(lb_algo, request_timeout_sec, dial_timeout_ms, max_inflight_per_up);
#line 444 "std/http/proxy/module.ae"
#line 444 "std/http/proxy/module.ae"
        return _ae_builder_ret;
    }
}

#line 449 "std/http/proxy/module.ae"
static inline AETHER_MAYBE_UNUSED void proxy_upstream(const char* base_url, int weight) {
#line 450 "std/http/proxy/module.ae"
void* p = _aether_ctx_get();
#line 451 "std/http/proxy/module.ae"
if (p != NULL) {
        {
#line 452 "std/http/proxy/module.ae"
            aether_heap_str_free((void*)(proxy_upstream_add(p, base_url, weight)));
        }
    }
}

#line 474 "std/http/proxy/module.ae"
static inline AETHER_MAYBE_UNUSED void proxy_breaker(int failure_threshold, int open_duration_ms, int half_open_max) {
#line 475 "std/http/proxy/module.ae"
void* p = _aether_ctx_get();
#line 476 "std/http/proxy/module.ae"
if (p != NULL) {
        {
#line 477 "std/http/proxy/module.ae"
            aether_heap_str_free((void*)(proxy_breaker_configure(p, failure_threshold, open_duration_ms, half_open_max)));
        }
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

// Import: std.bytes
// Import: std.collections
// Import: std.intarr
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
    
    const char* err = NULL;
    const char* who = NULL;
    const char* gerr = NULL;
    const char* seen = NULL;
    const char* tally = NULL;
    aether_unwind_track_str_place((const void*)&err, NULL);
    aether_unwind_track_str_place((const void*)&who, NULL);
    aether_unwind_track_str_place((const void*)&gerr, NULL);
    aether_unwind_track_str_place((const void*)&seen, NULL);
    aether_unwind_track_str_place((const void*)&tally, NULL);
char* _ae_ad_1; int _ae_ad_1_j; char* _ae_ad_2; int _ae_ad_2_j; char* _ae_ad_3; int _ae_ad_3_j; char* _ae_ad_4; const char* _ae_ad_5; const char* _ae_it_r4; int _ae_ad_4_j; _tuple_string_string _ae_ad_r5; void* _ae_cc6; const char* _ae_ck7; void* _ae_cv8; char* _ae_ad_6; int _ae_ad_6_j; _tuple_string_string _ae_ad_r9;     {
#line 53 "examples/03-std/08-proxy-pool.ae"
void* a = ae_listen();
#line 54 "examples/03-std/08-proxy-pool.ae"
void* b = ae_listen();
#line 55 "examples/03-std/08-proxy-pool.ae"
void* c = ae_listen();
#line 56 "examples/03-std/08-proxy-pool.ae"
if ((a == NULL) || (b == NULL) || (c == NULL)) {
            {
#line 57 "examples/03-std/08-proxy-pool.ae"
puts("cannot listen");
#line 58 "examples/03-std/08-proxy-pool.ae"
{ int _ae_exit_code = (int)(1);
                /* deferred */ aether_unwind_forget((const void*)&tally); aether_heap_str_free(tally); tally = NULL;
                /* deferred */ aether_unwind_forget((const void*)&seen); aether_heap_str_free(seen); seen = NULL;
                /* deferred */ aether_unwind_forget((const void*)&gerr); aether_heap_str_free(gerr); gerr = NULL;
                /* deferred */ aether_unwind_forget((const void*)&who); aether_heap_str_free(who); who = NULL;
                /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
                exit(_ae_exit_code); }
            }
        }
#line 60 "examples/03-std/08-proxy-pool.ae"
        void* _ae_dfc0[1] = { (void*)&a }; int _ae_dt0 = aether_unwind_track((const void*)_ae_dfc0, _ae_defer_0);
        (void)_ae_dt0;
#line 61 "examples/03-std/08-proxy-pool.ae"
        void* _ae_dfc1[1] = { (void*)&b }; int _ae_dt1 = aether_unwind_track((const void*)_ae_dfc1, _ae_defer_1);
        (void)_ae_dt1;
#line 62 "examples/03-std/08-proxy-pool.ae"
        void* _ae_dfc2[1] = { (void*)&c }; int _ae_dt2 = aether_unwind_track((const void*)_ae_dfc2, _ae_defer_2);
        (void)_ae_dt2;
#line 63 "examples/03-std/08-proxy-pool.ae"
http_server_get(a, "/api/who", answer_a, NULL);
#line 64 "examples/03-std/08-proxy-pool.ae"
http_server_get(b, "/api/who", answer_b, NULL);
#line 65 "examples/03-std/08-proxy-pool.ae"
http_server_get(c, "/api/who", answer_c, NULL);
#line 70 "examples/03-std/08-proxy-pool.ae"
void* pool = proxy_pool(((const char*)&_ae_slit_f21faed053603bdd), 5, 0, 0);
        _aether_ctx_push((void*)(intptr_t)pool);
        {
            int _ae_ctxd0 = _aether_ctx_depth - 1; aether_unwind_track((const void*)&_ae_ctxd0, _aether_ctx_unwind_at);
#line 71 "examples/03-std/08-proxy-pool.ae"
(_ae_ad_1 = (char*)(url_of(a)), _ae_ad_1_j = aether_unwind_track_str_place((const void*)&_ae_ad_1, NULL), proxy_upstream(_ae_ad_1, 3), aether_unwind_forget_tok(_ae_ad_1_j, (const void*)&_ae_ad_1), aether_heap_str_free(_ae_ad_1));
#line 72 "examples/03-std/08-proxy-pool.ae"
(_ae_ad_2 = (char*)(url_of(b)), _ae_ad_2_j = aether_unwind_track_str_place((const void*)&_ae_ad_2, NULL), proxy_upstream(_ae_ad_2, 2), aether_unwind_forget_tok(_ae_ad_2_j, (const void*)&_ae_ad_2), aether_heap_str_free(_ae_ad_2));
#line 73 "examples/03-std/08-proxy-pool.ae"
(_ae_ad_3 = (char*)(url_of(c)), _ae_ad_3_j = aether_unwind_track_str_place((const void*)&_ae_ad_3, NULL), proxy_upstream(_ae_ad_3, 1), aether_unwind_forget_tok(_ae_ad_3_j, (const void*)&_ae_ad_3), aether_heap_str_free(_ae_ad_3));
#line 74 "examples/03-std/08-proxy-pool.ae"
proxy_breaker(5, 30000, 1);
            aether_unwind_forget((const void*)&_ae_ctxd0); _aether_ctx_pop();
        }
#line 76 "examples/03-std/08-proxy-pool.ae"
        void* _ae_dfc3[1] = { (void*)&pool }; int _ae_dt3 = aether_unwind_track((const void*)_ae_dfc3, _ae_defer_3);
        (void)_ae_dt3;
#line 77 "examples/03-std/08-proxy-pool.ae"
void* opts = proxy_opts_new();
#line 78 "examples/03-std/08-proxy-pool.ae"
        void* _ae_dfc4[1] = { (void*)&opts }; int _ae_dt4 = aether_unwind_track((const void*)_ae_dfc4, _ae_defer_4);
        (void)_ae_dt4;
#line 79 "examples/03-std/08-proxy-pool.ae"
aether_heap_str_free((void*)(proxy_opts_set_xforwarded(opts, 1, 1, 1)));
#line 81 "examples/03-std/08-proxy-pool.ae"
void* gateway = ae_listen();
#line 82 "examples/03-std/08-proxy-pool.ae"
if (gateway == NULL) {
            {
#line 83 "examples/03-std/08-proxy-pool.ae"
puts("cannot listen");
#line 84 "examples/03-std/08-proxy-pool.ae"
{ int _ae_exit_code = (int)(1);
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt4, (const void*)_ae_dfc4);
#line 78 "examples/03-std/08-proxy-pool.ae"
proxy_opts_free(opts);
                }
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt3, (const void*)_ae_dfc3);
#line 76 "examples/03-std/08-proxy-pool.ae"
proxy_upstream_pool_free(pool);
                }
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt2, (const void*)_ae_dfc2);
#line 62 "examples/03-std/08-proxy-pool.ae"
http_server_free(c);
                }
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt1, (const void*)_ae_dfc1);
#line 61 "examples/03-std/08-proxy-pool.ae"
http_server_free(b);
                }
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt0, (const void*)_ae_dfc0);
#line 60 "examples/03-std/08-proxy-pool.ae"
http_server_free(a);
                }
                /* deferred */ aether_unwind_forget((const void*)&tally); aether_heap_str_free(tally); tally = NULL;
                /* deferred */ aether_unwind_forget((const void*)&seen); aether_heap_str_free(seen); seen = NULL;
                /* deferred */ aether_unwind_forget((const void*)&gerr); aether_heap_str_free(gerr); gerr = NULL;
                /* deferred */ aether_unwind_forget((const void*)&who); aether_heap_str_free(who); who = NULL;
                /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
                exit(_ae_exit_code); }
            }
        }
#line 86 "examples/03-std/08-proxy-pool.ae"
        void* _ae_dfc5[1] = { (void*)&gateway }; int _ae_dt5 = aether_unwind_track((const void*)_ae_dfc5, _ae_defer_5);
        (void)_ae_dt5;
#line 87 "examples/03-std/08-proxy-pool.ae"
{ const char* _ae_new = (const char*)(proxy_mount(gateway, ((const char*)&_ae_slit_3774339cb496f5ea), pool, opts)); const char* _ae_tmp_old = err; err = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 88 "examples/03-std/08-proxy-pool.ae"
if (!string_equals(err, ((const char*)&_ae_slit_cbf29ce484222325))) {
            {
#line 89 "examples/03-std/08-proxy-pool.ae"
_aether_interp_print("mount: %s\n", (const void*)(err));
#line 90 "examples/03-std/08-proxy-pool.ae"
{ int _ae_exit_code = (int)(1);
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt5, (const void*)_ae_dfc5);
#line 86 "examples/03-std/08-proxy-pool.ae"
http_server_free(gateway);
                }
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt4, (const void*)_ae_dfc4);
#line 78 "examples/03-std/08-proxy-pool.ae"
proxy_opts_free(opts);
                }
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt3, (const void*)_ae_dfc3);
#line 76 "examples/03-std/08-proxy-pool.ae"
proxy_upstream_pool_free(pool);
                }
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt2, (const void*)_ae_dfc2);
#line 62 "examples/03-std/08-proxy-pool.ae"
http_server_free(c);
                }
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt1, (const void*)_ae_dfc1);
#line 61 "examples/03-std/08-proxy-pool.ae"
http_server_free(b);
                }
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt0, (const void*)_ae_dfc0);
#line 60 "examples/03-std/08-proxy-pool.ae"
http_server_free(a);
                }
                /* deferred */ aether_unwind_forget((const void*)&tally); aether_heap_str_free(tally); tally = NULL;
                /* deferred */ aether_unwind_forget((const void*)&seen); aether_heap_str_free(seen); seen = NULL;
                /* deferred */ aether_unwind_forget((const void*)&gerr); aether_heap_str_free(gerr); gerr = NULL;
                /* deferred */ aether_unwind_forget((const void*)&who); aether_heap_str_free(who); who = NULL;
                /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
                exit(_ae_exit_code); }
            }
        }
#line 92 "examples/03-std/08-proxy-pool.ae"
aether_heap_str_free((void*)(http_server_start_background(a)));
#line 93 "examples/03-std/08-proxy-pool.ae"
aether_heap_str_free((void*)(http_server_start_background(b)));
#line 94 "examples/03-std/08-proxy-pool.ae"
aether_heap_str_free((void*)(http_server_start_background(c)));
#line 95 "examples/03-std/08-proxy-pool.ae"
aether_heap_str_free((void*)(http_server_start_background(gateway)));
#line 97 "examples/03-std/08-proxy-pool.ae"
void* counts = map_new();
#line 98 "examples/03-std/08-proxy-pool.ae"
        void* _ae_dfc6[1] = { (void*)&counts }; int _ae_dt6 = aether_unwind_track((const void*)_ae_dfc6, _ae_defer_6);
        (void)_ae_dt6;
#line 99 "examples/03-std/08-proxy-pool.ae"
        {
#line 99 "examples/03-std/08-proxy-pool.ae"
int i = 0;
#line 99 "examples/03-std/08-proxy-pool.ae"
            for (; (i < 6); (++(i))) {
                {
#line 100 "examples/03-std/08-proxy-pool.ae"
                    _tuple_string_string _ae_tup0 = (_ae_ad_4 = (char*)((_ae_ad_5 = (const char*)(url_of(gateway)), _ae_it_r4 = _aether_interp("%s/api/who", (const void*)(_ae_ad_5)), aether_heap_str_free(_ae_ad_5), _ae_it_r4)), _ae_ad_4_j = aether_unwind_track_str_place((const void*)&_ae_ad_4, NULL), _ae_ad_r5 = http_get(_ae_ad_4), aether_unwind_forget_tok(_ae_ad_4_j, (const void*)&_ae_ad_4), aether_heap_str_free(_ae_ad_4), _ae_ad_r5);
                    { const char* _ae_tmp_old = who; who = _ae_tup0._0; aether_heap_str_free(_ae_tmp_old); }
                    { const char* _ae_tmp_old = gerr; gerr = _ae_tup0._1; aether_heap_str_free(_ae_tmp_old); }
#line 101 "examples/03-std/08-proxy-pool.ae"
if (!string_equals(gerr, ((const char*)&_ae_slit_cbf29ce484222325))) {
                        {
#line 102 "examples/03-std/08-proxy-pool.ae"
_aether_interp_print("request %d: %s\n", (int)i, (const void*)(gerr));
                        }
                    }
#line 104 "examples/03-std/08-proxy-pool.ae"
                    _tuple_string_string _ae_tup1 = map_get_string(counts, who);
                    { const char* _ae_tmp_old = seen; seen = _ae_tup1._0; aether_heap_str_free(_ae_tmp_old); }
                    if (_ae_tup1._1) aether_heap_str_free(_ae_tup1._1);
#line 105 "examples/03-std/08-proxy-pool.ae"
(_ae_cc6 = (void*)(counts), _ae_ck7 = (const char*)(who), _ae_cv8 = (void*)(const char*)(_aether_interp("%s+", (const void*)(seen))), _aether_map_put_adopted(_ae_cc6, _ae_ck7, _ae_cv8));
                }
            }
        }
#line 107 "examples/03-std/08-proxy-pool.ae"
const char* names[3] = {((const char*)&_ae_slit_af63dc4c8601ec8c), ((const char*)&_ae_slit_af63df4c8601f1a5), ((const char*)&_ae_slit_af63de4c8601eff2)};
        (void)names;
#line 108 "examples/03-std/08-proxy-pool.ae"
        {
#line 108 "examples/03-std/08-proxy-pool.ae"
int i = 0;
#line 108 "examples/03-std/08-proxy-pool.ae"
            for (; (i < (3)); (++(i))) {
                {
#line 109 "examples/03-std/08-proxy-pool.ae"
                    _tuple_string_string _ae_tup2 = (_ae_ad_6 = (char*)aether_uniform_heap_str((const char*)(names[aether_array_index((int64_t)(i), 3, "examples/03-std/08-proxy-pool.ae", 109)]), 0), _ae_ad_6_j = aether_unwind_track_str_place((const void*)&_ae_ad_6, NULL), _ae_ad_r9 = map_get_string(counts, _ae_ad_6), aether_unwind_forget_tok(_ae_ad_6_j, (const void*)&_ae_ad_6), aether_heap_str_free(_ae_ad_6), _ae_ad_r9);
                    { const char* _ae_tmp_old = tally; tally = _ae_tup2._0; aether_heap_str_free(_ae_tmp_old); }
                    if (_ae_tup2._1) aether_heap_str_free(_ae_tup2._1);
#line 110 "examples/03-std/08-proxy-pool.ae"
{ const char* _ae_ad_7 = (const char*)aether_uniform_heap_str((const char*)(names[aether_array_index((int64_t)(i), 3, "examples/03-std/08-proxy-pool.ae", 110)]), 0); int _ae_ad_8 = (int)(aether_string_length_inline(tally)); _aether_interp_print("upstream %s answered %d of 6\n", (const void*)(_ae_ad_7), (int)_ae_ad_8); aether_heap_str_free(_ae_ad_7); };
                }
            }
        }
#line 113 "examples/03-std/08-proxy-pool.ae"
http_server_stop(gateway);
#line 114 "examples/03-std/08-proxy-pool.ae"
http_server_stop(a);
#line 115 "examples/03-std/08-proxy-pool.ae"
http_server_stop(b);
#line 116 "examples/03-std/08-proxy-pool.ae"
http_server_stop(c);
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt6, (const void*)_ae_dfc6);
#line 98 "examples/03-std/08-proxy-pool.ae"
map_free(counts);
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt5, (const void*)_ae_dfc5);
#line 86 "examples/03-std/08-proxy-pool.ae"
http_server_free(gateway);
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt4, (const void*)_ae_dfc4);
#line 78 "examples/03-std/08-proxy-pool.ae"
proxy_opts_free(opts);
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt3, (const void*)_ae_dfc3);
#line 76 "examples/03-std/08-proxy-pool.ae"
proxy_upstream_pool_free(pool);
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt2, (const void*)_ae_dfc2);
#line 62 "examples/03-std/08-proxy-pool.ae"
http_server_free(c);
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt1, (const void*)_ae_dfc1);
#line 61 "examples/03-std/08-proxy-pool.ae"
http_server_free(b);
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt0, (const void*)_ae_dfc0);
#line 60 "examples/03-std/08-proxy-pool.ae"
http_server_free(a);
        }
    }
    /* deferred */ aether_unwind_forget((const void*)&tally); aether_heap_str_free(tally); tally = NULL;
    /* deferred */ aether_unwind_forget((const void*)&seen); aether_heap_str_free(seen); seen = NULL;
    /* deferred */ aether_unwind_forget((const void*)&gerr); aether_heap_str_free(gerr); gerr = NULL;
    /* deferred */ aether_unwind_forget((const void*)&who); aether_heap_str_free(who); who = NULL;
    /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
    return aether_main_status(0);
}

// Deferred statements a panic runs (#2923)
static void _ae_defer_0(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* a; memcpy(&a, _ae_c[0], sizeof(a));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&a, sizeof(a) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 60 "examples/03-std/08-proxy-pool.ae"
http_server_free(a);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
static void _ae_defer_1(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* b; memcpy(&b, _ae_c[0], sizeof(b));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&b, sizeof(b) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 61 "examples/03-std/08-proxy-pool.ae"
http_server_free(b);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
static void _ae_defer_2(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* c; memcpy(&c, _ae_c[0], sizeof(c));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&c, sizeof(c) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 62 "examples/03-std/08-proxy-pool.ae"
http_server_free(c);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
static void _ae_defer_3(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* pool; memcpy(&pool, _ae_c[0], sizeof(pool));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&pool, sizeof(pool) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 76 "examples/03-std/08-proxy-pool.ae"
proxy_upstream_pool_free(pool);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
static void _ae_defer_4(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* opts; memcpy(&opts, _ae_c[0], sizeof(opts));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&opts, sizeof(opts) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 78 "examples/03-std/08-proxy-pool.ae"
proxy_opts_free(opts);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
static void _ae_defer_5(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* gateway; memcpy(&gateway, _ae_c[0], sizeof(gateway));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&gateway, sizeof(gateway) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 86 "examples/03-std/08-proxy-pool.ae"
http_server_free(gateway);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
static void _ae_defer_6(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* counts; memcpy(&counts, _ae_c[0], sizeof(counts));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&counts, sizeof(counts) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 98 "examples/03-std/08-proxy-pool.ae"
map_free(counts);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
