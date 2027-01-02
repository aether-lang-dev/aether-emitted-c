// aether-link: -lssl -lcrypto -lnghttp2 -lz
// aether-include: std/string
// aether-include: std/collections
// aether-include: std/intarr
// aether-include: std/http/middleware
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
static const char _ae_slit_b93b0cfa7ef4ee75_bytes[] = "Content-Type";
static const _AeStaticStr _ae_slit_b93b0cfa7ef4ee75 = { 0xAE57C0DEu, 0x7FFFFFFF, 12, 13, (char*)_ae_slit_b93b0cfa7ef4ee75_bytes };
static const char _ae_slit_846b7c02d8a19ca8_bytes[] = "hello from std.http\n";
static const _AeStaticStr _ae_slit_846b7c02d8a19ca8 = { 0xAE57C0DEu, 0x7FFFFFFF, 20, 21, (char*)_ae_slit_846b7c02d8a19ca8_bytes };
static const char _ae_slit_cbf29ce484222325_bytes[] = "";
static const _AeStaticStr _ae_slit_cbf29ce484222325 = { 0xAE57C0DEu, 0x7FFFFFFF, 0, 1, (char*)_ae_slit_cbf29ce484222325_bytes };
static const char _ae_slit_de03819cde345867_bytes[] = "stranger";
static const _AeStaticStr _ae_slit_de03819cde345867 = { 0xAE57C0DEu, 0x7FFFFFFF, 8, 9, (char*)_ae_slit_de03819cde345867_bytes };
static const char _ae_slit_3fbb3e0a5fd795f5_bytes[] = "(direct)";
static const _AeStaticStr _ae_slit_3fbb3e0a5fd795f5 = { 0xAE57C0DEu, 0x7FFFFFFF, 8, 9, (char*)_ae_slit_3fbb3e0a5fd795f5_bytes };
static const char _ae_slit_8874a3cc15dc8285_bytes[] = "http";
static const _AeStaticStr _ae_slit_8874a3cc15dc8285 = { 0xAE57C0DEu, 0x7FFFFFFF, 4, 5, (char*)_ae_slit_8874a3cc15dc8285_bytes };
static const char _ae_slit_bab549c925b28802_bytes[] = "https";
static const _AeStaticStr _ae_slit_bab549c925b28802 = { 0xAE57C0DEu, 0x7FFFFFFF, 5, 6, (char*)_ae_slit_bab549c925b28802_bytes };
static const char _ae_slit_af63b74c8601adad_bytes[] = ":";
static const _AeStaticStr _ae_slit_af63b74c8601adad = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63b74c8601adad_bytes };
static const char _ae_slit_dda94b7cb2b41453_bytes[] = "server start failed";
static const _AeStaticStr _ae_slit_dda94b7cb2b41453 = { 0xAE57C0DEu, 0x7FFFFFFF, 19, 20, (char*)_ae_slit_dda94b7cb2b41453_bytes };
static const char _ae_slit_269afc14295624a1_bytes[] = "cors: allocation failed";
static const _AeStaticStr _ae_slit_269afc14295624a1 = { 0xAE57C0DEu, 0x7FFFFFFF, 23, 24, (char*)_ae_slit_269afc14295624a1_bytes };
static const char _ae_slit_f71aad461b8893a6_bytes[] = "gzip: allocation failed";
static const _AeStaticStr _ae_slit_f71aad461b8893a6 = { 0xAE57C0DEu, 0x7FFFFFFF, 23, 24, (char*)_ae_slit_f71aad461b8893a6_bytes };
static const char _ae_slit_59fd57f121785593_bytes[] = "real_ip: name the proxies to trust (\"10.0.0.0/8, ::1\"): a forwarding header from any other peer is the client's own word";
static const _AeStaticStr _ae_slit_59fd57f121785593 = { 0xAE57C0DEu, 0x7FFFFFFF, 120, 121, (char*)_ae_slit_59fd57f121785593_bytes };
static const char _ae_slit_aabafe7104d914be_bytes[] = "127.0.0.1";
static const _AeStaticStr _ae_slit_aabafe7104d914be = { 0xAE57C0DEu, 0x7FFFFFFF, 9, 10, (char*)_ae_slit_aabafe7104d914be_bytes };
static const char _ae_slit_16cb45bf34ed4a05_bytes[] = "127.0.0.1, ::1";
static const _AeStaticStr _ae_slit_16cb45bf34ed4a05 = { 0xAE57C0DEu, 0x7FFFFFFF, 14, 15, (char*)_ae_slit_16cb45bf34ed4a05_bytes };
static const char _ae_slit_af63a74c8601927d_bytes[] = "*";
static const _AeStaticStr _ae_slit_af63a74c8601927d = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63a74c8601927d_bytes };
static const char _ae_slit_38f84ee06d14a7b9_bytes[] = "GET, POST, OPTIONS";
static const _AeStaticStr _ae_slit_38f84ee06d14a7b9 = { 0xAE57C0DEu, 0x7FFFFFFF, 18, 19, (char*)_ae_slit_38f84ee06d14a7b9_bytes };
static const char _ae_slit_f0511d686b7de4b2_bytes[] = "/healthz";
static const _AeStaticStr _ae_slit_f0511d686b7de4b2 = { 0xAE57C0DEu, 0x7FFFFFFF, 8, 9, (char*)_ae_slit_f0511d686b7de4b2_bytes };
static const char _ae_slit_ab64a36368879b65_bytes[] = "/readyz";
static const _AeStaticStr _ae_slit_ab64a36368879b65 = { 0xAE57C0DEu, 0x7FFFFFFF, 7, 8, (char*)_ae_slit_ab64a36368879b65_bytes };
static const char _ae_slit_14df8b2feda0faea_bytes[] = "combined";
static const _AeStaticStr _ae_slit_14df8b2feda0faea = { 0xAE57C0DEu, 0x7FFFFFFF, 8, 9, (char*)_ae_slit_14df8b2feda0faea_bytes };
static const char _ae_slit_af63a04c86018698_bytes[] = "-";
static const _AeStaticStr _ae_slit_af63a04c86018698 = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63a04c86018698_bytes };
static const char _ae_slit_bd40c104b032f5eb_bytes[] = "/metrics";
static const _AeStaticStr _ae_slit_bd40c104b032f5eb = { 0xAE57C0DEu, 0x7FFFFFFF, 8, 9, (char*)_ae_slit_bd40c104b032f5eb_bytes };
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

static const int ae_const_PORT = (8080);
// Forward declarations
void text(void*, int, const char*);
void handle_root(void*, void*, void*);
void handle_greet(void*, void*, void*);
void handle_echo(void*, void*, void*);
void handle_whoami(void*, void*, void*);
static inline AETHER_MAYBE_UNUSED const char* ae_http_status_text(int);
static inline AETHER_MAYBE_UNUSED const char* http_server_set_keepalive(void*, int, int, int64_t);
static AETHER_MAYBE_UNUSED void http_console_monitor(void*);
static inline AETHER_MAYBE_UNUSED const char* http_url_authority(const char*, int);
static inline AETHER_MAYBE_UNUSED const char* http_server_set_health_probes(void*, const char*, const char*, void*, void*);
static inline AETHER_MAYBE_UNUSED const char* http_server_set_access_log(void*, const char*, const char*);
static inline AETHER_MAYBE_UNUSED const char* http_server_set_metrics(void*, const char*);
static inline AETHER_MAYBE_UNUSED int ae_http_ws_send_text(void*, const char*);
static inline AETHER_MAYBE_UNUSED const char* http_server_error_or(void*, const char*);
static inline AETHER_MAYBE_UNUSED const char* ae_http_server_set_host(void*, const char*);
static inline AETHER_MAYBE_UNUSED const char* http_server_start(void*);
static inline AETHER_MAYBE_UNUSED const char* ae_http_request_body(void*);
static inline AETHER_MAYBE_UNUSED const char* middleware_use_cors(void*, const char*, const char*, const char*, int, int);
static inline AETHER_MAYBE_UNUSED const char* middleware_use_gzip(void*, int, int);
static inline AETHER_MAYBE_UNUSED const char* middleware_use_real_ip(void*, const char*, const char*);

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

// Extern C function: aether_cors_opts_new
void* aether_cors_opts_new(const char*, const char*, const char*, int, int);

// Extern C function: aether_middleware_cors
int aether_middleware_cors(void*, void*, void*);

// Extern C function: aether_basic_auth_opts_new
void* aether_basic_auth_opts_new(const char*, void*, void*);

// Extern C function: aether_middleware_basic_auth
int aether_middleware_basic_auth(void*, void*, void*);

// Extern C function: aether_bearer_auth_opts_new
void* aether_bearer_auth_opts_new(const char*, void*, void*);

// Extern C function: aether_middleware_bearer_auth
int aether_middleware_bearer_auth(void*, void*, void*);

// Extern C function: aether_session_auth_opts_new
void* aether_session_auth_opts_new(const char*, const char*, void*, void*);

// Extern C function: aether_middleware_session_auth
int aether_middleware_session_auth(void*, void*, void*);

// Extern C function: aether_rate_limit_opts_new
void* aether_rate_limit_opts_new(int, int);

// Extern C function: aether_middleware_rate_limit
int aether_middleware_rate_limit(void*, void*, void*);

// Extern C function: aether_vhost_map_new
void* aether_vhost_map_new(int);

// Extern C function: aether_vhost_register_host
int aether_vhost_register_host(void*, const char*);

// Extern C function: aether_middleware_vhost
int aether_middleware_vhost(void*, void*, void*);

// Extern C function: http_server_use_middleware_owned
void http_server_use_middleware_owned(void*, void*, void*, void*);

// Extern C function: http_server_use_middleware_loop_safe
void http_server_use_middleware_loop_safe(void*, void*, void*, void*);

// Extern C function: http_server_use_response_transformer_owned
void http_server_use_response_transformer_owned(void*, void*, void*, void*);

// Extern C function: aether_cors_opts_free
void aether_cors_opts_free(void*);

// Extern C function: aether_basic_auth_opts_free
void aether_basic_auth_opts_free(void*);

// Extern C function: aether_bearer_auth_opts_free
void aether_bearer_auth_opts_free(void*);

// Extern C function: aether_session_auth_opts_free
void aether_session_auth_opts_free(void*);

// Extern C function: aether_rate_limit_opts_free
void aether_rate_limit_opts_free(void*);

// Extern C function: aether_vhost_map_free
void aether_vhost_map_free(void*);

// Extern C function: aether_gzip_opts_free
void aether_gzip_opts_free(void*);

// Extern C function: aether_static_opts_free
void aether_static_opts_free(void*);

// Extern C function: aether_rewrite_opts_free
void aether_rewrite_opts_free(void*);

// Extern C function: aether_error_pages_opts_free
void aether_error_pages_opts_free(void*);

// Extern C function: aether_real_ip_opts_free
void aether_real_ip_opts_free(void*);

// Extern C function: aether_gzip_opts_new
void* aether_gzip_opts_new(int, int);

// Extern C function: aether_xform_gzip
void aether_xform_gzip(void*, void*, void*);

// Extern C function: aether_static_opts_new
void* aether_static_opts_new(const char*, const char*);

// Extern C function: aether_middleware_static
int aether_middleware_static(void*, void*, void*);

// Extern C function: aether_rewrite_opts_new
void* aether_rewrite_opts_new(void);

// Extern C function: aether_rewrite_add_rule
int aether_rewrite_add_rule(void*, const char*, const char*);

// Extern C function: aether_middleware_rewrite
int aether_middleware_rewrite(void*, void*, void*);

// Extern C function: aether_error_pages_opts_new
void* aether_error_pages_opts_new(void);

// Extern C function: aether_error_pages_register
int aether_error_pages_register(void*, int, const char*, const char*);

// Extern C function: aether_xform_error_pages
void aether_xform_error_pages(void*, void*, void*);

// Extern C function: aether_string_length_inline (@c_import, header owns the prototype)
// Extern C function: string_substring
const char* string_substring(const char*, int, int);

// Extern C function: aether_real_ip_opts_new
void* aether_real_ip_opts_new(const char*, const char*);

// Extern C function: aether_middleware_real_ip
int aether_middleware_real_ip(void*, void*, void*);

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

static void _closure_fn_0(void* _ae_env_p, const char* host, int port);

typedef struct { void* to; const void* from; size_t size; } _AeBack;
static void _ae_write_back(const void* _ae_p) {
    for (const _AeBack* b = (const _AeBack*)_ae_p; b->to; b++) memcpy(b->to, b->from, b->size);
}
static void _ae_defer_0(const void* _ae_p);
// Import: std.http
// Import: std.http.middleware
#line 25 "examples/03-std/05-http-server.ae"
void text(void* res, int status, const char* body) {
#line 26 "examples/03-std/05-http-server.ae"
http_response_set_status(res, status);
#line 27 "examples/03-std/05-http-server.ae"
http_response_set_header(res, "Content-Type", "text/plain");
#line 28 "examples/03-std/05-http-server.ae"
http_response_set_body(res, aether_string_data(body));
}

#line 31 "examples/03-std/05-http-server.ae"
void handle_root(void* req, void* res, void* ud) {
#line 32 "examples/03-std/05-http-server.ae"
text(res, 200, ((const char*)&_ae_slit_846b7c02d8a19ca8));
}

#line 35 "examples/03-std/05-http-server.ae"
void handle_greet(void* req, void* res, void* ud) {
    const char* name = NULL;
    aether_unwind_track_str_place((const void*)&name, NULL);
#line 36 "examples/03-std/05-http-server.ae"
{ const char* _ae_new = aether_uniform_heap_str((const char*)(http_get_query_param(req, "name")), 0); const char* _ae_tmp_old = name; name = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 37 "examples/03-std/05-http-server.ae"
if (string_equals(name, ((const char*)&_ae_slit_cbf29ce484222325))) {
        {
#line 38 "examples/03-std/05-http-server.ae"
{ const char* _ae_new = ((const char*)&_ae_slit_de03819cde345867); const char* _ae_tmp_old = name; name = _ae_new; aether_heap_str_free(_ae_tmp_old); }
        }
    }
char* _ae_ad_0; int _ae_ad_0_j; 
#line 40 "examples/03-std/05-http-server.ae"
(_ae_ad_0 = (char*)(_aether_interp("hello, %s\n", (const void*)(name))), _ae_ad_0_j = aether_unwind_track_str_place((const void*)&_ae_ad_0, NULL), text(res, 200, _ae_ad_0), aether_unwind_forget_tok(_ae_ad_0_j, (const void*)&_ae_ad_0), aether_heap_str_free(_ae_ad_0));
    /* deferred */ aether_unwind_forget((const void*)&name); aether_heap_str_free(name); name = NULL;
}

#line 43 "examples/03-std/05-http-server.ae"
void handle_echo(void* req, void* res, void* ud) {
char* _ae_ad_1; int _ae_ad_1_j; 
#line 44 "examples/03-std/05-http-server.ae"
(_ae_ad_1 = (char*)(ae_http_request_body(req)), _ae_ad_1_j = aether_unwind_track_str_place((const void*)&_ae_ad_1, NULL), text(res, 200, _ae_ad_1), aether_unwind_forget_tok(_ae_ad_1_j, (const void*)&_ae_ad_1), aether_heap_str_free(_ae_ad_1));
}

#line 49 "examples/03-std/05-http-server.ae"
void handle_whoami(void* req, void* res, void* ud) {
    const char* ip = NULL;
    aether_unwind_track_str_place((const void*)&ip, NULL);
#line 50 "examples/03-std/05-http-server.ae"
{ const char* _ae_new = aether_uniform_heap_str((const char*)(http_get_header(req, "X-Real-IP")), 0); const char* _ae_tmp_old = ip; ip = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 51 "examples/03-std/05-http-server.ae"
if (string_equals(ip, ((const char*)&_ae_slit_cbf29ce484222325))) {
        {
#line 52 "examples/03-std/05-http-server.ae"
{ const char* _ae_new = ((const char*)&_ae_slit_3fbb3e0a5fd795f5); const char* _ae_tmp_old = ip; ip = _ae_new; aether_heap_str_free(_ae_tmp_old); }
        }
    }
char* _ae_ad_2; int _ae_ad_2_j; 
#line 54 "examples/03-std/05-http-server.ae"
(_ae_ad_2 = (char*)(_aether_interp("client=%s\n", (const void*)(ip))), _ae_ad_2_j = aether_unwind_track_str_place((const void*)&_ae_ad_2, NULL), text(res, 200, _ae_ad_2), aether_unwind_forget_tok(_ae_ad_2_j, (const void*)&_ae_ad_2), aether_heap_str_free(_ae_ad_2));
    /* deferred */ aether_unwind_forget((const void*)&ip); aether_heap_str_free(ip); ip = NULL;
}

// Import: std.string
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

#line 433 "std/http/module.ae"
static inline AETHER_MAYBE_UNUSED const char* http_server_set_keepalive(void* server, int enabled, int max_requests, int64_t idle_timeout) {
#line 434 "std/http/module.ae"
    {
        const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(http_server_set_keepalive_raw(server, enabled, max_requests, idle_timeout)), 0);
#line 434 "std/http/module.ae"
#line 434 "std/http/module.ae"
        return _ae_builder_ret;
    }
}

#line 614 "std/http/module.ae"
static AETHER_MAYBE_UNUSED void http_console_monitor(void* server) {
    const char* scheme = NULL;
    aether_unwind_track_str_place((const void*)&scheme, NULL);
#line 615 "std/http/module.ae"
http_server_monitor_listening_raw(server, (_AeClosure){ .fn = (void(*)(void))_closure_fn_0, .env = NULL });
    /* deferred */ aether_unwind_forget((const void*)&scheme); aether_heap_str_free(scheme); scheme = NULL;
}

#line 632 "std/http/module.ae"
static inline AETHER_MAYBE_UNUSED const char* http_url_authority(const char* host, int port) {
#line 633 "std/http/module.ae"
if (string_contains(host, ((const char*)&_ae_slit_af63b74c8601adad)) != 0) {
        {
#line 634 "std/http/module.ae"
            {
                const char* _ae_builder_ret = (const char*)(_aether_interp("[%s]:%d", (const void*)(host), (int)port));
#line 634 "std/http/module.ae"
#line 634 "std/http/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 636 "std/http/module.ae"
    {
        const char* _ae_builder_ret = (const char*)(_aether_interp("%s:%d", (const void*)(host), (int)port));
#line 636 "std/http/module.ae"
#line 636 "std/http/module.ae"
        return _ae_builder_ret;
    }
}

#line 650 "std/http/module.ae"
static inline AETHER_MAYBE_UNUSED const char* http_server_set_health_probes(void* server, const char* live_path, const char* ready_path, void* ready_check, void* user_data) {
#line 652 "std/http/module.ae"
    {
        const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(http_server_set_health_probes_raw(server, aether_string_data(live_path), aether_string_data(ready_path), ready_check, user_data)), 0);
#line 652 "std/http/module.ae"
#line 652 "std/http/module.ae"
        return _ae_builder_ret;
    }
}

#line 664 "std/http/module.ae"
static inline AETHER_MAYBE_UNUSED const char* http_server_set_access_log(void* server, const char* format, const char* output_path) {
#line 665 "std/http/module.ae"
    {
        const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(http_server_set_access_log_raw(server, aether_string_data(format), aether_string_data(output_path))), 0);
#line 665 "std/http/module.ae"
#line 665 "std/http/module.ae"
        return _ae_builder_ret;
    }
}

#line 675 "std/http/module.ae"
static inline AETHER_MAYBE_UNUSED const char* http_server_set_metrics(void* server, const char* metrics_endpoint) {
#line 676 "std/http/module.ae"
    {
        const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(http_server_set_metrics_raw(server, aether_string_data(metrics_endpoint))), 0);
#line 676 "std/http/module.ae"
#line 676 "std/http/module.ae"
        return _ae_builder_ret;
    }
}

#line 886 "std/http/module.ae"
static inline AETHER_MAYBE_UNUSED int ae_http_ws_send_text(void* ws, const char* text) {
#line 887 "std/http/module.ae"
    {
        int _ae_builder_ret = http_ws_send_text(ws, aether_string_data(text));
#line 887 "std/http/module.ae"
#line 887 "std/http/module.ae"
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

#line 1023 "std/http/module.ae"
static inline AETHER_MAYBE_UNUSED const char* ae_http_server_set_host(void* server, const char* host) {
#line 1024 "std/http/module.ae"
http_server_set_host(server, aether_string_data(host));
#line 1025 "std/http/module.ae"
    {
        const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 1025 "std/http/module.ae"
#line 1025 "std/http/module.ae"
        return _ae_builder_ret;
    }
}

#line 1028 "std/http/module.ae"
static inline AETHER_MAYBE_UNUSED const char* http_server_start(void* server) {
#line 1029 "std/http/module.ae"
if (http_server_has_monitor(server) == 0) {
        {
#line 1030 "std/http/module.ae"
http_console_monitor(server);
        }
    }
#line 1032 "std/http/module.ae"
int rc = http_server_start_raw(server);
#line 1033 "std/http/module.ae"
if (rc < 0) {
        {
#line 1034 "std/http/module.ae"
            {
                const char* _ae_builder_ret = (const char*)(http_server_error_or(server, ((const char*)&_ae_slit_dda94b7cb2b41453)));
#line 1034 "std/http/module.ae"
#line 1034 "std/http/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1036 "std/http/module.ae"
    {
        const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 1036 "std/http/module.ae"
#line 1036 "std/http/module.ae"
        return _ae_builder_ret;
    }
}

#line 1239 "std/http/module.ae"
static inline AETHER_MAYBE_UNUSED const char* ae_http_request_body(void* req) {
#line 1240 "std/http/module.ae"
    {
        const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(http_request_body(req)), 0);
#line 1240 "std/http/module.ae"
#line 1240 "std/http/module.ae"
        return _ae_builder_ret;
    }
}

#line 148 "std/http/middleware/module.ae"
static inline AETHER_MAYBE_UNUSED const char* middleware_use_cors(void* server, const char* allow_origin, const char* allow_methods, const char* allow_headers, int allow_credentials, int max_age_seconds) {
#line 154 "std/http/middleware/module.ae"
void* opts = aether_cors_opts_new(aether_string_data(allow_origin), aether_string_data(allow_methods), aether_string_data(allow_headers), allow_credentials, max_age_seconds);
#line 157 "std/http/middleware/module.ae"
if (opts == NULL) {
        {
#line 158 "std/http/middleware/module.ae"
            {
                const char* _ae_builder_ret = ((const char*)&_ae_slit_269afc14295624a1);
#line 158 "std/http/middleware/module.ae"
#line 158 "std/http/middleware/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 160 "std/http/middleware/module.ae"
http_server_use_middleware_loop_safe(server, (void*)(intptr_t)(aether_middleware_cors), opts, aether_cors_opts_free);
#line 161 "std/http/middleware/module.ae"
    {
        const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 161 "std/http/middleware/module.ae"
#line 161 "std/http/middleware/module.ae"
        return _ae_builder_ret;
    }
}

#line 333 "std/http/middleware/module.ae"
static inline AETHER_MAYBE_UNUSED const char* middleware_use_gzip(void* server, int min_size, int level) {
#line 334 "std/http/middleware/module.ae"
void* opts = aether_gzip_opts_new(min_size, level);
#line 335 "std/http/middleware/module.ae"
if (opts == NULL) {
        {
#line 336 "std/http/middleware/module.ae"
            {
                const char* _ae_builder_ret = ((const char*)&_ae_slit_f71aad461b8893a6);
#line 336 "std/http/middleware/module.ae"
#line 336 "std/http/middleware/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 338 "std/http/middleware/module.ae"
http_server_use_response_transformer_owned(server, aether_xform_gzip, opts, aether_gzip_opts_free);
#line 340 "std/http/middleware/module.ae"
    {
        const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 340 "std/http/middleware/module.ae"
#line 340 "std/http/middleware/module.ae"
        return _ae_builder_ret;
    }
}

#line 449 "std/http/middleware/module.ae"
static inline AETHER_MAYBE_UNUSED const char* middleware_use_real_ip(void* server, const char* header_name, const char* trusted) {
#line 450 "std/http/middleware/module.ae"
if (string_equals(trusted, ((const char*)&_ae_slit_cbf29ce484222325))) {
        {
#line 451 "std/http/middleware/module.ae"
            {
                const char* _ae_builder_ret = ((const char*)&_ae_slit_59fd57f121785593);
#line 451 "std/http/middleware/module.ae"
#line 451 "std/http/middleware/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 453 "std/http/middleware/module.ae"
void* opts = aether_real_ip_opts_new(aether_string_data(header_name), aether_string_data(trusted));
#line 454 "std/http/middleware/module.ae"
if (opts == NULL) {
        {
#line 455 "std/http/middleware/module.ae"
            {
                const char* _ae_builder_ret = (const char*)(_aether_interp("real_ip: '%s' is not a comma-separated list of IP addresses and networks such as 10.0.0.0/8 or fd00::/8", (const void*)(trusted)));
#line 455 "std/http/middleware/module.ae"
#line 455 "std/http/middleware/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 457 "std/http/middleware/module.ae"
http_server_use_middleware_loop_safe(server, (void*)(intptr_t)(aether_middleware_real_ip), opts, aether_real_ip_opts_free);
#line 459 "std/http/middleware/module.ae"
    {
        const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 459 "std/http/middleware/module.ae"
#line 459 "std/http/middleware/module.ae"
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
    
    const char* ka = NULL;
    const char* err = NULL;
    aether_unwind_track_str_place((const void*)&ka, NULL);
    aether_unwind_track_str_place((const void*)&err, NULL);
    {
#line 58 "examples/03-std/05-http-server.ae"
void* server = http_server_create(ae_const_PORT);
#line 59 "examples/03-std/05-http-server.ae"
        void* _ae_dfc0[1] = { (void*)&server }; int _ae_dt0 = aether_unwind_track((const void*)_ae_dfc0, _ae_defer_0);
        (void)_ae_dt0;
#line 60 "examples/03-std/05-http-server.ae"
aether_heap_str_free((void*)(ae_http_server_set_host(server, ((const char*)&_ae_slit_aabafe7104d914be))));
#line 62 "examples/03-std/05-http-server.ae"
{ const char* _ae_new = (const char*)(http_server_set_keepalive(server, 1, 0, 30000000000LL)); const char* _ae_tmp_old = ka; ka = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 63 "examples/03-std/05-http-server.ae"
if (!string_equals(ka, ((const char*)&_ae_slit_cbf29ce484222325))) {
            {
#line 64 "examples/03-std/05-http-server.ae"
_aether_interp_print("keep-alive: %s\n", (const void*)(ka));
#line 65 "examples/03-std/05-http-server.ae"
{ int _ae_exit_code = (int)(1);
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt0, (const void*)_ae_dfc0);
#line 59 "examples/03-std/05-http-server.ae"
http_server_free(server);
                }
                /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
                /* deferred */ aether_unwind_forget((const void*)&ka); aether_heap_str_free(ka); ka = NULL;
                exit(_ae_exit_code); }
            }
        }
#line 73 "examples/03-std/05-http-server.ae"
aether_heap_str_free((void*)(middleware_use_real_ip(server, ((const char*)&_ae_slit_cbf29ce484222325), ((const char*)&_ae_slit_16cb45bf34ed4a05))));
#line 74 "examples/03-std/05-http-server.ae"
aether_heap_str_free((void*)(middleware_use_cors(server, ((const char*)&_ae_slit_af63a74c8601927d), ((const char*)&_ae_slit_38f84ee06d14a7b9), ((const char*)&_ae_slit_b93b0cfa7ef4ee75), 0, 600)));
#line 75 "examples/03-std/05-http-server.ae"
aether_heap_str_free((void*)(middleware_use_gzip(server, 256, 6)));
#line 77 "examples/03-std/05-http-server.ae"
aether_heap_str_free((void*)(http_server_set_health_probes(server, ((const char*)&_ae_slit_f0511d686b7de4b2), ((const char*)&_ae_slit_ab64a36368879b65), NULL, NULL)));
#line 78 "examples/03-std/05-http-server.ae"
aether_heap_str_free((void*)(http_server_set_access_log(server, ((const char*)&_ae_slit_14df8b2feda0faea), ((const char*)&_ae_slit_af63a04c86018698))));
#line 79 "examples/03-std/05-http-server.ae"
aether_heap_str_free((void*)(http_server_set_metrics(server, ((const char*)&_ae_slit_bd40c104b032f5eb))));
#line 81 "examples/03-std/05-http-server.ae"
http_server_get(server, "/", handle_root, NULL);
#line 82 "examples/03-std/05-http-server.ae"
http_server_get(server, "/greet", handle_greet, NULL);
#line 83 "examples/03-std/05-http-server.ae"
http_server_post(server, "/echo", handle_echo, NULL);
#line 84 "examples/03-std/05-http-server.ae"
http_server_get(server, "/whoami", handle_whoami, NULL);
#line 86 "examples/03-std/05-http-server.ae"
{ const char* _ae_new = (const char*)(http_server_start(server)); const char* _ae_tmp_old = err; err = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 87 "examples/03-std/05-http-server.ae"
if (!string_equals(err, ((const char*)&_ae_slit_cbf29ce484222325))) {
            {
#line 88 "examples/03-std/05-http-server.ae"
_aether_interp_print("server: %s\n", (const void*)(err));
#line 89 "examples/03-std/05-http-server.ae"
{ int _ae_exit_code = (int)(1);
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt0, (const void*)_ae_dfc0);
#line 59 "examples/03-std/05-http-server.ae"
http_server_free(server);
                }
                /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
                /* deferred */ aether_unwind_forget((const void*)&ka); aether_heap_str_free(ka); ka = NULL;
                exit(_ae_exit_code); }
            }
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt0, (const void*)_ae_dfc0);
http_server_free(server);
        }
    }
    /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
    /* deferred */ aether_unwind_forget((const void*)&ka); aether_heap_str_free(ka); ka = NULL;
    return aether_main_status(0);
}
// Closure definitions
static void _closure_fn_0(void* _ae_env_p, const char* host, int port) {
    _closure_env_0* _ae_env = (_closure_env_0*)_ae_env_p;
    (void)_ae_env;
    const char* scheme = NULL;
    aether_unwind_track_str_place((const void*)&scheme, NULL);
#line 616 "std/http/module.ae"
{ const char* _ae_new = ((const char*)&_ae_slit_8874a3cc15dc8285); const char* _ae_tmp_old = scheme; scheme = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 617 "std/http/module.ae"
if (http_server_monitor_tls() == 1) {
        {
#line 618 "std/http/module.ae"
{ const char* _ae_new = ((const char*)&_ae_slit_bab549c925b28802); const char* _ae_tmp_old = scheme; scheme = _ae_new; aether_heap_str_free(_ae_tmp_old); }
        }
    }
#line 620 "std/http/module.ae"
{ const char* _ae_ad_3 = (const char*)(scheme); const char* _ae_ad_4 = (const char*)(http_url_authority(host, port)); _aether_interp_print("Server running at %s://%s\n", (const void*)(_ae_ad_3), (const void*)(_ae_ad_4)); aether_heap_str_free(_ae_ad_4); };
#line 621 "std/http/module.ae"
puts("Press Ctrl+C to stop\n");
    /* deferred */ aether_unwind_forget((const void*)&scheme); aether_heap_str_free(scheme); scheme = NULL;
}


// Deferred statements a panic runs (#2923)
static void _ae_defer_0(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* server; memcpy(&server, _ae_c[0], sizeof(server));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&server, sizeof(server) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 59 "examples/03-std/05-http-server.ae"
http_server_free(server);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
