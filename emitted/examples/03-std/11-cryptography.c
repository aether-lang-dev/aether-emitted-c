// aether-link: -lssl -lcrypto
// aether-include: std/string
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
static const char _ae_slit_cce699745b3ce668_bytes[] = "copy_from_slice";
static const _AeStaticStr _ae_slit_cce699745b3ce668 = { 0xAE57C0DEu, 0x7FFFFFFF, 15, 16, (char*)_ae_slit_cce699745b3ce668_bytes };
static const char _ae_slit_618de1d6b4ff6e05_bytes[] = "hex_encode";
static const _AeStaticStr _ae_slit_618de1d6b4ff6e05 = { 0xAE57C0DEu, 0x7FFFFFFF, 10, 11, (char*)_ae_slit_618de1d6b4ff6e05_bytes };
static const char _ae_slit_cbf29ce484222325_bytes[] = "";
static const _AeStaticStr _ae_slit_cbf29ce484222325 = { 0xAE57C0DEu, 0x7FFFFFFF, 0, 1, (char*)_ae_slit_cbf29ce484222325_bytes };
static const char _ae_slit_f611536fffbffeeb_bytes[] = "sha512";
static const _AeStaticStr _ae_slit_f611536fffbffeeb = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_f611536fffbffeeb_bytes };
static const char _ae_slit_ff97a6d112f8f278_bytes[] = "ed25519.sign: the `msg` slice has no bound (.len -1); give it one, as `(p as byte[])[0..n]`";
static const _AeStaticStr _ae_slit_ff97a6d112f8f278 = { 0xAE57C0DEu, 0x7FFFFFFF, 91, 92, (char*)_ae_slit_ff97a6d112f8f278_bytes };
static const char _ae_slit_bf2d50c50fa6835c_bytes[] = "ed25519.verify: the `msg` slice has no bound (.len -1); give it one, as `(p as byte[])[0..n]`";
static const _AeStaticStr _ae_slit_bf2d50c50fa6835c = { 0xAE57C0DEu, 0x7FFFFFFF, 93, 94, (char*)_ae_slit_bf2d50c50fa6835c_bytes };
static const char _ae_slit_6b4b7ecc6df54ff8_bytes[] = "ed25519.verify: the `sig` slice has no bound (.len -1); give it one, as `(p as byte[])[0..n]`";
static const _AeStaticStr _ae_slit_6b4b7ecc6df54ff8 = { 0xAE57C0DEu, 0x7FFFFFFF, 93, 94, (char*)_ae_slit_6b4b7ecc6df54ff8_bytes };
static const char _ae_slit_31c5f470214e1c5a_bytes[] = "sha256";
static const _AeStaticStr _ae_slit_31c5f470214e1c5a = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_31c5f470214e1c5a_bytes };
static const char _ae_slit_31dd74702161d4bb_bytes[] = "sha224";
static const _AeStaticStr _ae_slit_31dd74702161d4bb = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_31dd74702161d4bb_bytes };
static const char _ae_slit_28a53d701c009156_bytes[] = "sha384";
static const _AeStaticStr _ae_slit_28a53d701c009156 = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_28a53d701c009156_bytes };
static const char _ae_slit_1349a4c62916fe66_bytes[] = "sha512-224";
static const _AeStaticStr _ae_slit_1349a4c62916fe66 = { 0xAE57C0DEu, 0x7FFFFFFF, 10, 11, (char*)_ae_slit_1349a4c62916fe66_bytes };
static const char _ae_slit_135434c62920479b_bytes[] = "sha512-256";
static const _AeStaticStr _ae_slit_135434c62920479b = { 0xAE57C0DEu, 0x7FFFFFFF, 10, 11, (char*)_ae_slit_135434c62920479b_bytes };
static const char _ae_slit_df1374d6a8f2c105_bytes[] = "hmac.make_k0: the `key` slice has no bound (.len -1); give it one, as `(p as byte[])[0..n]`";
static const _AeStaticStr _ae_slit_df1374d6a8f2c105 = { 0xAE57C0DEu, 0x7FFFFFFF, 91, 92, (char*)_ae_slit_df1374d6a8f2c105_bytes };
static const char _ae_slit_049a4de10bff2ed8_bytes[] = "unknown algorithm";
static const _AeStaticStr _ae_slit_049a4de10bff2ed8 = { 0xAE57C0DEu, 0x7FFFFFFF, 17, 18, (char*)_ae_slit_049a4de10bff2ed8_bytes };
static const char _ae_slit_b9e086e32551d9d4_bytes[] = "allocation failed";
static const _AeStaticStr _ae_slit_b9e086e32551d9d4 = { 0xAE57C0DEu, 0x7FFFFFFF, 17, 18, (char*)_ae_slit_b9e086e32551d9d4_bytes };
static const char _ae_slit_8cf78114f496ef37_bytes[] = "hmac.update: the `data` slice has no bound (.len -1); give it one, as `(p as byte[])[0..n]`";
static const _AeStaticStr _ae_slit_8cf78114f496ef37 = { 0xAE57C0DEu, 0x7FFFFFFF, 91, 92, (char*)_ae_slit_8cf78114f496ef37_bytes };
static const char _ae_slit_187f6aab6e009466_bytes[] = "sha2.update: the `data` slice has no bound (.len -1); give it one, as `(p as byte[])[0..n]`";
static const _AeStaticStr _ae_slit_187f6aab6e009466 = { 0xAE57C0DEu, 0x7FFFFFFF, 91, 92, (char*)_ae_slit_187f6aab6e009466_bytes };
static const char _ae_slit_4d225d2f7a929f7a_bytes[] = "sha2.sha256_hex: the `data` slice has no bound (.len -1); give it one, as `(p as byte[])[0..n]`";
static const _AeStaticStr _ae_slit_4d225d2f7a929f7a = { 0xAE57C0DEu, 0x7FFFFFFF, 95, 96, (char*)_ae_slit_4d225d2f7a929f7a_bytes };
static const char _ae_slit_0075df0517258664_bytes[] = "sha2.sha256_bytes: the `data` slice has no bound (.len -1); give it one, as `(p as byte[])[0..n]`";
static const _AeStaticStr _ae_slit_0075df0517258664 = { 0xAE57C0DEu, 0x7FFFFFFF, 97, 98, (char*)_ae_slit_0075df0517258664_bytes };
static const char _ae_slit_d9112224b16f2e59_bytes[] = "7fffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffed";
static const _AeStaticStr _ae_slit_d9112224b16f2e59 = { 0xAE57C0DEu, 0x7FFFFFFF, 64, 65, (char*)_ae_slit_d9112224b16f2e59_bytes };
static const char _ae_slit_0a96148d21b5e528_bytes[] = "1000000000000000000000000000000014def9dea2f79cd65812631a5cf5d3ed";
static const _AeStaticStr _ae_slit_0a96148d21b5e528 = { 0xAE57C0DEu, 0x7FFFFFFF, 64, 65, (char*)_ae_slit_0a96148d21b5e528_bytes };
static const char _ae_slit_949260d96da6276d_bytes[] = "52036cee2b6ffe738cc740797779e89800700a4d4141d8ab75eb4dca135978a3";
static const _AeStaticStr _ae_slit_949260d96da6276d = { 0xAE57C0DEu, 0x7FFFFFFF, 64, 65, (char*)_ae_slit_949260d96da6276d_bytes };
static const char _ae_slit_2fdd26222271b68a_bytes[] = "216936d3cd6e53fec0a4e231fdd6dc5c692cc7609525a7b2c9562d608f25d51a";
static const _AeStaticStr _ae_slit_2fdd26222271b68a = { 0xAE57C0DEu, 0x7FFFFFFF, 64, 65, (char*)_ae_slit_2fdd26222271b68a_bytes };
static const char _ae_slit_0f0664cda479ffa0_bytes[] = "6666666666666666666666666666666666666666666666666666666666666658";
static const _AeStaticStr _ae_slit_0f0664cda479ffa0 = { 0xAE57C0DEu, 0x7FFFFFFF, 64, 65, (char*)_ae_slit_0f0664cda479ffa0_bytes };
static const char _ae_slit_a7699fb8f5915bbc_bytes[] = "fffffffffffffffffffffffffffffffffffffffffffffffffffffffeffffffffffffffffffffffffffffffffffffffffffffffffffffffff";
static const _AeStaticStr _ae_slit_a7699fb8f5915bbc = { 0xAE57C0DEu, 0x7FFFFFFF, 112, 113, (char*)_ae_slit_a7699fb8f5915bbc_bytes };
static const char _ae_slit_a4a912f6d636db73_bytes[] = "3fffffffffffffffffffffffffffffffffffffffffffffffffffffff7cca23e9c44edb49aed63690216cc2728dc58f552378c292ab5844f3";
static const _AeStaticStr _ae_slit_a4a912f6d636db73 = { 0xAE57C0DEu, 0x7FFFFFFF, 112, 113, (char*)_ae_slit_a4a912f6d636db73_bytes };
static const char _ae_slit_a874d09db5b2a3b2_bytes[] = "4f1970c66bed0ded221d15a622bf36da9e146570470f1767ea6de324a3d3a46412ae1af72ab66511433b80e18b00938e2626a82bc70cc05e";
static const _AeStaticStr _ae_slit_a874d09db5b2a3b2 = { 0xAE57C0DEu, 0x7FFFFFFF, 112, 113, (char*)_ae_slit_a874d09db5b2a3b2_bytes };
static const char _ae_slit_468627ae865fd23e_bytes[] = "693f46716eb6bc248876203756c9c7624bea73736ca3984087789c1e05a0c2d73ad3ff1ce67c39c4fdbd132c4ed7c8ad9808795bf230fa14";
static const _AeStaticStr _ae_slit_468627ae865fd23e = { 0xAE57C0DEu, 0x7FFFFFFF, 112, 113, (char*)_ae_slit_468627ae865fd23e_bytes };
static const char _ae_slit_e71fa2190541574b_bytes[] = "abc";
static const _AeStaticStr _ae_slit_e71fa2190541574b = { 0xAE57C0DEu, 0x7FFFFFFF, 3, 4, (char*)_ae_slit_e71fa2190541574b_bytes };
static const char _ae_slit_1344c053f5ffd653_bytes[] = "pay 10 to alice";
static const _AeStaticStr _ae_slit_1344c053f5ffd653 = { 0xAE57C0DEu, 0x7FFFFFFF, 15, 16, (char*)_ae_slit_1344c053f5ffd653_bytes };
static const char _ae_slit_d4067fcc16f8936b_bytes[] = "shared key";
static const _AeStaticStr _ae_slit_d4067fcc16f8936b = { 0xAE57C0DEu, 0x7FFFFFFF, 10, 11, (char*)_ae_slit_d4067fcc16f8936b_bytes };
static const char _ae_slit_70c86e2eb7bbdee9_bytes[] = "wrong key";
static const _AeStaticStr _ae_slit_70c86e2eb7bbdee9 = { 0xAE57C0DEu, 0x7FFFFFFF, 9, 10, (char*)_ae_slit_70c86e2eb7bbdee9_bytes };
static const char _ae_slit_2dcdea4028408f26_bytes[] = "an example seed, never a real one";
static const _AeStaticStr _ae_slit_2dcdea4028408f26 = { 0xAE57C0DEu, 0x7FFFFFFF, 33, 34, (char*)_ae_slit_2dcdea4028408f26_bytes };
static const char _ae_slit_e8bd8c6122eee41e_bytes[] = "pay 99 to alice";
static const _AeStaticStr _ae_slit_e8bd8c6122eee41e = { 0xAE57C0DEu, 0x7FFFFFFF, 15, 16, (char*)_ae_slit_e8bd8c6122eee41e_bytes };
typedef struct hmac_HmacCtx hmac_HmacCtx;
typedef struct sha2_Sha2Ctx sha2_Sha2Ctx;
typedef struct ecc_Fe ecc_Fe;
typedef struct ecc_Field ecc_Field;
typedef struct ecc_Curve ecc_Curve;
typedef struct ecc_Pt ecc_Pt;
typedef struct ecc_EdCurve ecc_EdCurve;
typedef struct hmac_HmacCtx {
    void* inner;
    void* opad;
    int block_size;
    int digest_len;
    const char* algo;
} hmac_HmacCtx;
static inline AETHER_MAYBE_UNUSED void _aether_drop_hmac_HmacCtx(hmac_HmacCtx* s) {
    if (!s) return;
    aether_heap_str_free(s->algo); s->algo = (const char*)0;
}
static inline AETHER_MAYBE_UNUSED void hmac_HmacCtx_publish(hmac_HmacCtx* s) {
    aether_string_publish(s->algo);
}
static inline AETHER_MAYBE_UNUSED void _aether_heap_free_hmac_HmacCtx(hmac_HmacCtx* s) {
    if (!s) return;
    _aether_drop_hmac_HmacCtx(s);
    free(s);
}
static inline AETHER_MAYBE_UNUSED void _aether_store_hmac_HmacCtx(hmac_HmacCtx* dst, hmac_HmacCtx src) {
    hmac_HmacCtx old = *dst;
    *dst = src;
    _aether_drop_hmac_HmacCtx(&old);
}
static inline AETHER_MAYBE_UNUSED void _aether_vdrop_hmac_HmacCtx(hmac_HmacCtx volatile* s) {
    hmac_HmacCtx _ae_v = *s; _aether_drop_hmac_HmacCtx(&_ae_v); *s = _ae_v;
}
static inline AETHER_MAYBE_UNUSED void _aether_udrop_hmac_HmacCtx(const void* p) {
    _aether_vdrop_hmac_HmacCtx((hmac_HmacCtx volatile*)p);
}
static inline AETHER_MAYBE_UNUSED void _aether_vstore_hmac_HmacCtx(hmac_HmacCtx volatile* dst, hmac_HmacCtx src) {
    hmac_HmacCtx _ae_v = *dst; _aether_store_hmac_HmacCtx(&_ae_v, src); *dst = _ae_v;
}
static inline AETHER_MAYBE_UNUSED hmac_HmacCtx _aether_copy_hmac_HmacCtx(hmac_HmacCtx src) {
    src.algo = aether_uniform_heap_str(src.algo, 0);
    return src;
}
static inline AETHER_MAYBE_UNUSED void _aether_dup_each_hmac_HmacCtx(hmac_HmacCtx* into, hmac_HmacCtx const volatile* src, int n) {
    for (int _ae_g_k = 0; _ae_g_k < n; _ae_g_k++) into[_ae_g_k] = _aether_copy_hmac_HmacCtx(src[_ae_g_k]);
}
static inline AETHER_MAYBE_UNUSED hmac_HmacCtx _aether_move_hmac_HmacCtx(hmac_HmacCtx* s) {
    hmac_HmacCtx v = *s;
    s->algo = (const char*)0;
    return v;
}
static inline AETHER_MAYBE_UNUSED hmac_HmacCtx _aether_volatile_move_hmac_HmacCtx(hmac_HmacCtx volatile* s) {
    hmac_HmacCtx v = *s; hmac_HmacCtx w = v; (void)_aether_move_hmac_HmacCtx(&w); *s = w; return v;
}
static inline AETHER_MAYBE_UNUSED void _aether_cell_drop_hmac_HmacCtx(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _aether_drop_hmac_HmacCtx((hmac_HmacCtx*)(void*)cell); free(h); }
}

typedef struct sha2_Sha2Ctx {
    int64_t h0;
    int64_t h1;
    int64_t h2;
    int64_t h3;
    int64_t h4;
    int64_t h5;
    int64_t h6;
    int64_t h7;
    void* block;
    int block_len;
    int64_t count_lo;
    int64_t count_hi;
    int64_t w[80];
    int is512;
    int block_size;
    int digest_len;
} sha2_Sha2Ctx;

typedef struct ecc_Fe {
    uint32_t v[18];
} ecc_Fe;

typedef struct ecc_Field {
    int n;
    int bits;
    ecc_Fe m;
    uint32_t m0inv;
    ecc_Fe r2;
    ecc_Fe one;
    ecc_Fe pm2;
} ecc_Field;

typedef struct ecc_Curve {
    ecc_Field p;
    ecc_Field q;
    int nbytes;
    int a_m3;
    ecc_Fe b;
    ecc_Fe b3;
    ecc_Fe gx;
    ecc_Fe gy;
    int hlen;
} ecc_Curve;

typedef struct ecc_Pt {
    ecc_Fe x;
    ecc_Fe y;
    ecc_Fe z;
} ecc_Pt;

typedef struct ecc_EdCurve {
    ecc_Field p;
    ecc_Field q;
    int nb;
    int a_neg;
    ecc_Fe d;
    ecc_Fe gx;
    ecc_Fe gy;
    ecc_Fe sqrt_e;
    ecc_Fe sqrt_m1;
} ecc_EdCurve;

typedef struct { void* _0; const char* _1; } _tuple_ptr_string;

/* Ownership of composite values (#2921): retain and drop every part. */
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_ptr_string(_tuple_ptr_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_ptr_string(_tuple_ptr_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_ptr_string(_tuple_ptr_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_ptr_string(_tuple_ptr_string* p) {
    p->_1 = aether_uniform_heap_str(p->_1, 0);
}
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_ptr_string(_tuple_ptr_string* p) {
    aether_heap_str_free(p->_1); p->_1 = (const char*)0;
}
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_ptr_string(_tuple_ptr_string* p) {
    aether_string_publish(p->_1);
}
static AETHER_MAYBE_UNUSED void _ae_drop_unwind__tuple_ptr_string(const void* p) {
    _ae_drop__tuple_ptr_string((_tuple_ptr_string*)(void*)p);
}
static AETHER_MAYBE_UNUSED void _ae_cell_release__tuple_ptr_string(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _ae_drop__tuple_ptr_string((_tuple_ptr_string*)(void*)cell); free(h); }
}
static const int64_t ae_const_sha2_K256[] = {0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5, 0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da, 0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967, 0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85, 0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070, 0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};
static const int64_t ae_const_sha2_K512[] = {0x428a2f98d728ae22, 0x7137449123ef65cd, 0xb5c0fbcfec4d3b2f, 0xe9b5dba58189dbbc, 0x3956c25bf348b538, 0x59f111f1b605d019, 0x923f82a4af194f9b, 0xab1c5ed5da6d8118, 0xd807aa98a3030242, 0x12835b0145706fbe, 0x243185be4ee4b28c, 0x550c7dc3d5ffb4e2, 0x72be5d74f27b896f, 0x80deb1fe3b1696b1, 0x9bdc06a725c71235, 0xc19bf174cf692694, 0xe49b69c19ef14ad2, 0xefbe4786384f25e3, 0x0fc19dc68b8cd5b5, 0x240ca1cc77ac9c65, 0x2de92c6f592b0275, 0x4a7484aa6ea6e483, 0x5cb0a9dcbd41fbd4, 0x76f988da831153b5, 0x983e5152ee66dfab, 0xa831c66d2db43210, 0xb00327c898fb213f, 0xbf597fc7beef0ee4, 0xc6e00bf33da88fc2, 0xd5a79147930aa725, 0x06ca6351e003826f, 0x142929670a0e6e70, 0x27b70a8546d22ffc, 0x2e1b21385c26c926, 0x4d2c6dfc5ac42aed, 0x53380d139d95b3df, 0x650a73548baf63de, 0x766a0abb3c77b2a8, 0x81c2c92e47edaee6, 0x92722c851482353b, 0xa2bfe8a14cf10364, 0xa81a664bbc423001, 0xc24b8b70d0f89791, 0xc76c51a30654be30, 0xd192e819d6ef5218, 0xd69906245565a910, 0xf40e35855771202a, 0x106aa07032bbd1b8, 0x19a4c116b8d2d0c8, 0x1e376c085141ab53, 0x2748774cdf8eeb99, 0x34b0bcb5e19b48a8, 0x391c0cb3c5c95a63, 0x4ed8aa4ae3418acb, 0x5b9cca4f7763e373, 0x682e6ff3d6b2b8a3, 0x748f82ee5defb2fc, 0x78a5636f43172f60, 0x84c87814a1f0ab72, 0x8cc702081a6439ec, 0x90befffa23631e28, 0xa4506cebde82bde9, 0xbef9a3f7b2c67915, 0xc67178f2e372532b, 0xca273eceea26619c, 0xd186b8c721c0c207, 0xeada7dd6cde0eb1e, 0xf57d4f7fee6ed178, 0x06f067aa72176fba, 0x0a637dc5a2c898a6, 0x113f9804bef90dae, 0x1b710b35131c471b, 0x28db77f523047d84, 0x32caab7b40c72493, 0x3c9ebe0a15c9bebc, 0x431d67c49c100d4c, 0x4cc5d4becb3e42b6, 0x597f299cfc657e2a, 0x5fcb6fab3ad6faec, 0x6c44198c4a475817};
static const int ae_const_ecc_NMAX = (18);
static const int ae_const_ecc_ED25519 = (5);
static const int ae_const_ecc_ED448 = (6);
// Forward declarations
int tag_ok(const char*, const char*, void*);
static inline AETHER_MAYBE_UNUSED int bytes_set_length(void*, int);
static inline AETHER_MAYBE_UNUSED void* bytes_new(int);
static inline AETHER_MAYBE_UNUSED AetherSlice bytes_view(void*);
static inline AETHER_MAYBE_UNUSED void bytes_unbounded(const char*);
static inline AETHER_MAYBE_UNUSED int bytes_copy_from_slice(void*, int, AetherSlice);
static inline AETHER_MAYBE_UNUSED int bytes_length(void*);
static inline AETHER_MAYBE_UNUSED int bytes_set(void*, int, int);
static inline AETHER_MAYBE_UNUSED int bytes_get(void*, int);
static inline AETHER_MAYBE_UNUSED int bytes_get_be32(void*, int);
static inline AETHER_MAYBE_UNUSED int bytes_set_be64(void*, int, int64_t);
static inline AETHER_MAYBE_UNUSED int64_t bytes_get_be64(void*, int);
static inline AETHER_MAYBE_UNUSED int bytes_copy_from_bytes(void*, int, void*, int, int);
static inline AETHER_MAYBE_UNUSED const char* bytes_finish(void*, int);
static inline AETHER_MAYBE_UNUSED void bytes_free(void*);
static inline AETHER_MAYBE_UNUSED void bytes_wipe_free(void*);
static inline AETHER_MAYBE_UNUSED int encoding_hex_digit(int);
static inline AETHER_MAYBE_UNUSED void encoding_unbounded(const char*);
static AETHER_MAYBE_UNUSED const char* encoding_hex_encode(AetherSlice);
static inline AETHER_MAYBE_UNUSED void encoding_csv_free(void*);
static inline AETHER_MAYBE_UNUSED AetherSlice string_bytes(const char*);
static inline AETHER_MAYBE_UNUSED int ct_eq(int, int);
static AETHER_MAYBE_UNUSED int ct_bytes_eq_slice(AetherSlice, AetherSlice);
static inline AETHER_MAYBE_UNUSED void* ed25519_sha512(AetherSlice);
static inline AETHER_MAYBE_UNUSED void ed25519_wipe_free(void*);
static inline AETHER_MAYBE_UNUSED void ed25519_expand_seed(void*, void*, void*);
static inline AETHER_MAYBE_UNUSED void* ed25519_publickey(void*);
static inline AETHER_MAYBE_UNUSED void* ed25519_sign(void*, AetherSlice);
static AETHER_MAYBE_UNUSED void* ed25519_sign_with(void*, AetherSlice, void*);
static inline AETHER_MAYBE_UNUSED int ed25519_verify(void*, AetherSlice, AetherSlice);
static inline AETHER_MAYBE_UNUSED int hmac_block_size_for(const char*);
static AETHER_MAYBE_UNUSED void* hmac_make_k0(const char*, AetherSlice, int);
static AETHER_MAYBE_UNUSED _tuple_ptr_string hmac_new(const char*, AetherSlice);
static inline AETHER_MAYBE_UNUSED void hmac_update(void*, AetherSlice);
static inline AETHER_MAYBE_UNUSED void* hmac_final_bytes(void*);
static inline AETHER_MAYBE_UNUSED void* hmac_hmac_bytes(const char*, AetherSlice, AetherSlice);
static inline AETHER_MAYBE_UNUSED void* hmac_hmac_sha256(AetherSlice, AetherSlice);
static inline AETHER_MAYBE_UNUSED int64_t sha2_m32(int64_t);
static inline AETHER_MAYBE_UNUSED int64_t sha2_theta0_256(int64_t);
static inline AETHER_MAYBE_UNUSED int64_t sha2_theta1_256(int64_t);
static inline AETHER_MAYBE_UNUSED int64_t sha2_sum0_256(int64_t);
static inline AETHER_MAYBE_UNUSED int64_t sha2_sum1_256(int64_t);
static inline AETHER_MAYBE_UNUSED int64_t sha2_ch32(int64_t, int64_t, int64_t);
static inline AETHER_MAYBE_UNUSED int64_t sha2_maj32(int64_t, int64_t, int64_t);
static inline AETHER_MAYBE_UNUSED int64_t sha2_sigma0_512(int64_t);
static inline AETHER_MAYBE_UNUSED int64_t sha2_sigma1_512(int64_t);
static inline AETHER_MAYBE_UNUSED int64_t sha2_sum0_512(int64_t);
static inline AETHER_MAYBE_UNUSED int64_t sha2_sum1_512(int64_t);
static inline AETHER_MAYBE_UNUSED int64_t sha2_ch64(int64_t, int64_t, int64_t);
static inline AETHER_MAYBE_UNUSED int64_t sha2_maj64(int64_t, int64_t, int64_t);
static AETHER_MAYBE_UNUSED void sha2_process_block_256(sha2_Sha2Ctx*);
static AETHER_MAYBE_UNUSED void sha2_process_block_512(sha2_Sha2Ctx*);
static inline AETHER_MAYBE_UNUSED void sha2_process_block(sha2_Sha2Ctx*);
static AETHER_MAYBE_UNUSED _tuple_ptr_string sha2_new(const char*);
static AETHER_MAYBE_UNUSED void sha2_update(void*, AetherSlice);
static inline AETHER_MAYBE_UNUSED void sha2_push_pad_byte(sha2_Sha2Ctx*, int);
static AETHER_MAYBE_UNUSED void* sha2_finalize_to_bytes(sha2_Sha2Ctx*);
static inline AETHER_MAYBE_UNUSED void sha2_emit_be32_words(sha2_Sha2Ctx*, void*);
static inline AETHER_MAYBE_UNUSED void sha2_set_be32_masked(void*, int, int64_t);
static inline AETHER_MAYBE_UNUSED void sha2_emit_be64_words(sha2_Sha2Ctx*, void*);
static inline AETHER_MAYBE_UNUSED void* sha2_final_bytes(void*);
static AETHER_MAYBE_UNUSED const char* sha2_final_hex(void*);
static inline AETHER_MAYBE_UNUSED void sha2_free_internals(sha2_Sha2Ctx*);
static inline AETHER_MAYBE_UNUSED void sha2_wipe_ctx_free(void*);
static inline AETHER_MAYBE_UNUSED const char* sha2_sha256_hex(AetherSlice);
static inline AETHER_MAYBE_UNUSED void* sha2_sha256_bytes(AetherSlice);
static AETHER_MAYBE_UNUSED void ecc_fe_zero(ecc_Fe*);
static AETHER_MAYBE_UNUSED void ecc_fe_copy(ecc_Fe*, ecc_Fe*);
static inline AETHER_MAYBE_UNUSED int ecc_hexv(int);
static AETHER_MAYBE_UNUSED void ecc_fe_from_hex(ecc_Fe*, const char*);
static AETHER_MAYBE_UNUSED void ecc_fe_from_le(ecc_Fe*, void*, int, int);
static AETHER_MAYBE_UNUSED void ecc_fe_to_le(ecc_Fe*, void*, int, int);
static AETHER_MAYBE_UNUSED void ecc_fe_shr(ecc_Fe*, int);
static AETHER_MAYBE_UNUSED void ecc_field_init(ecc_Field*, const char*);
static AETHER_MAYBE_UNUSED void ecc_fe_add(ecc_Field*, ecc_Fe*, ecc_Fe*, ecc_Fe*);
static AETHER_MAYBE_UNUSED void ecc_fe_sub(ecc_Field*, ecc_Fe*, ecc_Fe*, ecc_Fe*);
static inline AETHER_MAYBE_UNUSED void ecc_fe_neg(ecc_Field*, ecc_Fe*, ecc_Fe*);
static AETHER_MAYBE_UNUSED void ecc_fe_mul(ecc_Field*, ecc_Fe*, ecc_Fe*, ecc_Fe*);
static inline AETHER_MAYBE_UNUSED void ecc_fe_sqr(ecc_Field*, ecc_Fe*, ecc_Fe*);
static AETHER_MAYBE_UNUSED void ecc_fe_pow(ecc_Field*, ecc_Fe*, ecc_Fe*, ecc_Fe*, int);
static inline AETHER_MAYBE_UNUSED void ecc_fe_inv(ecc_Field*, ecc_Fe*, ecc_Fe*);
static inline AETHER_MAYBE_UNUSED void ecc_fe_from_int(ecc_Field*, ecc_Fe*, int);
static inline AETHER_MAYBE_UNUSED void ecc_fe_to_mont(ecc_Field*, ecc_Fe*, ecc_Fe*);
static inline AETHER_MAYBE_UNUSED void ecc_fe_from_mont(ecc_Field*, ecc_Fe*, ecc_Fe*);
static AETHER_MAYBE_UNUSED void ecc_fe_cmov(ecc_Field*, ecc_Fe*, ecc_Fe*, uint32_t);
static AETHER_MAYBE_UNUSED int ecc_fe_is_zero(ecc_Field*, ecc_Fe*);
static AETHER_MAYBE_UNUSED int ecc_fe_eq(ecc_Field*, ecc_Fe*, ecc_Fe*);
static AETHER_MAYBE_UNUSED int ecc_fe_lt(ecc_Field*, ecc_Fe*, ecc_Fe*);
static AETHER_MAYBE_UNUSED void ecc_fe_dbl_bit(ecc_Field*, ecc_Fe*, uint32_t);
static AETHER_MAYBE_UNUSED void ecc_fe_reduce_le(ecc_Field*, ecc_Fe*, void*, int, int);
static inline AETHER_MAYBE_UNUSED void ecc_set_mont_hex(ecc_Field*, ecc_Fe*, const char*);
static inline AETHER_MAYBE_UNUSED void ecc_pt_copy(ecc_Pt*, ecc_Pt*);
static inline AETHER_MAYBE_UNUSED void ecc_wipe_free(void*);
static AETHER_MAYBE_UNUSED void ecc_exp_from_p(ecc_Field*, ecc_Fe*, int, int);
static AETHER_MAYBE_UNUSED int ecc_ed_init(ecc_EdCurve*, int);
static inline AETHER_MAYBE_UNUSED void ecc_ed_identity(ecc_EdCurve*, ecc_Pt*);
static AETHER_MAYBE_UNUSED void ecc_ed_add(ecc_EdCurve*, ecc_Pt*, ecc_Pt*, ecc_Pt*);
static AETHER_MAYBE_UNUSED void ecc_ed_dbl(ecc_EdCurve*, ecc_Pt*, ecc_Pt*);
static inline AETHER_MAYBE_UNUSED void ecc_ed_cmov(ecc_EdCurve*, ecc_Pt*, ecc_Pt*, uint32_t);
static AETHER_MAYBE_UNUSED void ecc_ed_table(ecc_EdCurve*, AetherSlice, ecc_Pt*);
static AETHER_MAYBE_UNUSED void ecc_ed_mul_ct(ecc_EdCurve*, ecc_Pt*, ecc_Pt*, void*, int);
static AETHER_MAYBE_UNUSED void ecc_ed_mul2_vt(ecc_EdCurve*, ecc_Pt*, void*, ecc_Pt*, void*, ecc_Pt*, int);
static inline AETHER_MAYBE_UNUSED void* ecc_ed_encode(ecc_EdCurve*, ecc_Pt*);
static AETHER_MAYBE_UNUSED int ecc_ed_decode(ecc_EdCurve*, ecc_Pt*, void*);
static inline AETHER_MAYBE_UNUSED void* ecc_ed_scalar_mult_base(int, void*);
static inline AETHER_MAYBE_UNUSED void* ecc_ed_reduce(int, void*);
static inline AETHER_MAYBE_UNUSED void* ecc_ed_sign_s(int, void*, void*, void*);
static AETHER_MAYBE_UNUSED int ecc_ed_verify(int, void*, void*, void*, void*);
static inline AETHER_MAYBE_UNUSED int bits_lsr32(int, int);
static inline AETHER_MAYBE_UNUSED int64_t bits_lsr64(int64_t, int);
static inline AETHER_MAYBE_UNUSED int bits_rotr32(int, int);
static inline AETHER_MAYBE_UNUSED int64_t bits_rotr64(int64_t, int);
static inline AETHER_MAYBE_UNUSED int bits_ucmp64(int64_t, int64_t);
static inline AETHER_MAYBE_UNUSED void mem_wipe(void*, int64_t);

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

// Extern C function: cryptography_base64_encode_raw
const char* cryptography_base64_encode_raw(void*, int);

// Extern C function: cryptography_base64_encode_padded_raw
const char* cryptography_base64_encode_padded_raw(void*, int);

// Extern C function: cryptography_base64url_encode_raw
const char* cryptography_base64url_encode_raw(void*, int);

// Extern C function: cryptography_base64url_encode_padded_raw
const char* cryptography_base64url_encode_padded_raw(void*, int);

// Extern C function: cryptography_base64_decode_owned
const char* cryptography_base64_decode_owned(const char*);

// Extern C function: cryptography_base64url_decode_owned
const char* cryptography_base64url_decode_owned(const char*);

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

// Extern C function: malloc (libc-provided, declaration skipped)
// Extern C function: free (libc-provided, declaration skipped)
// Extern C function: malloc (libc-provided, declaration skipped)
// Extern C function: free (libc-provided, declaration skipped)
// Extern C function: string_char_at_n
int string_char_at_n(const char*, int, int);

// Extern C function: aether_string_length_inline (@c_import, header owns the prototype)
// Extern C function: aether_string_char_at_inline (@c_import, header owns the prototype)
// Extern C function: string_seq_cons_adopt
StringSeq* string_seq_cons_adopt(const char*, StringSeq*);

// Extern C function: string_char_at_n
int string_char_at_n(const char*, int, int);

// Extern C function: strlen (libc-provided, declaration skipped)
// Extern C function: aether_bits_lsr32
int aether_bits_lsr32(int, int);

// Extern C function: aether_bits_lsr64
int64_t aether_bits_lsr64(int64_t, int);

// Extern C function: aether_bits_rotr32
int aether_bits_rotr32(int, int);

// Extern C function: aether_bits_rotl32
int aether_bits_rotl32(int, int);

// Extern C function: aether_bits_rotr64
int64_t aether_bits_rotr64(int64_t, int);

// Extern C function: aether_bits_rotl64
int64_t aether_bits_rotl64(int64_t, int);

// Extern C function: aether_bits_popcount32
int aether_bits_popcount32(int);

// Extern C function: aether_bits_popcount64
int aether_bits_popcount64(int64_t);

// Extern C function: aether_bits_clz32
int aether_bits_clz32(int);

// Extern C function: aether_bits_clz64
int aether_bits_clz64(int64_t);

// Extern C function: aether_bits_udiv32
int aether_bits_udiv32(int, int);

// Extern C function: aether_bits_urem32
int aether_bits_urem32(int, int);

// Extern C function: aether_bits_udiv64
int64_t aether_bits_udiv64(int64_t, int64_t);

// Extern C function: aether_bits_urem64
int64_t aether_bits_urem64(int64_t, int64_t);

// Extern C function: aether_bits_ucmp64
int aether_bits_ucmp64(int64_t, int64_t);

// Extern C function: aether_bits_wrapping_add64
int64_t aether_bits_wrapping_add64(int64_t, int64_t);

// Extern C function: aether_bits_wrapping_mul64
int64_t aether_bits_wrapping_mul64(int64_t, int64_t);

// Extern C function: aether_mem_get_byte
int aether_mem_get_byte(void*, int);

// Extern C function: aether_mem_set_byte
int aether_mem_set_byte(void*, int, int);

// Extern C function: aether_mem_get_byte_sz
int aether_mem_get_byte_sz(void*, size_t);

// Extern C function: aether_mem_set_byte_sz
int aether_mem_set_byte_sz(void*, size_t, int);

// Extern C function: aether_mem_get_ptr
void* aether_mem_get_ptr(void*, int);

// Extern C function: aether_mem_set_ptr
int aether_mem_set_ptr(void*, int, void*);

// Extern C function: aether_mem_swap_ptrs
void aether_mem_swap_ptrs(void*, int, int);

// Extern C function: aether_mem_get_int
int aether_mem_get_int(void*, int);

// Extern C function: aether_mem_set_int
int aether_mem_set_int(void*, int, int);

// Extern C function: aether_mem_get_long
int64_t aether_mem_get_long(void*, int);

// Extern C function: aether_mem_set_long
int aether_mem_set_long(void*, int, int64_t);

// Extern C function: aether_mem_get_int8
int aether_mem_get_int8(void*, int);

// Extern C function: aether_mem_set_int8
int aether_mem_set_int8(void*, int, int);

// Extern C function: aether_mem_get_uint8
int aether_mem_get_uint8(void*, int);

// Extern C function: aether_mem_set_uint8
int aether_mem_set_uint8(void*, int, int);

// Extern C function: aether_mem_get_int16
int aether_mem_get_int16(void*, int);

// Extern C function: aether_mem_set_int16
int aether_mem_set_int16(void*, int, int);

// Extern C function: aether_mem_get_uint16
int aether_mem_get_uint16(void*, int);

// Extern C function: aether_mem_set_uint16
int aether_mem_set_uint16(void*, int, int);

// Extern C function: aether_mem_get_uint32
int64_t aether_mem_get_uint32(void*, int);

// Extern C function: aether_mem_set_uint32
int aether_mem_set_uint32(void*, int, int64_t);

// Extern C function: aether_mem_get_float32
double aether_mem_get_float32(void*, int);

// Extern C function: aether_mem_set_float32
int aether_mem_set_float32(void*, int, double);

// Extern C function: aether_mem_get_float64
double aether_mem_get_float64(void*, int);

// Extern C function: aether_mem_set_float64
int aether_mem_set_float64(void*, int, double);

// Extern C function: aether_mem_bits_of_float
int64_t aether_mem_bits_of_float(double);

// Extern C function: aether_mem_float_from_bits
double aether_mem_float_from_bits(int64_t);

// Extern C function: aether_mem_clz32
int aether_mem_clz32(int);

// Extern C function: aether_mem_clz64
int aether_mem_clz64(int64_t);

// Extern C function: aether_mem_udiv64_32
int aether_mem_udiv64_32(int64_t, int, void*);

// Extern C function: aether_mem_call_fn3_int
int aether_mem_call_fn3_int(void*, int64_t, int64_t, void*);

// Extern C function: aether_mem_call_fn3_void
void aether_mem_call_fn3_void(void*, int64_t, int64_t, void*);

// Extern C function: aether_mem_call_fn2_void
void aether_mem_call_fn2_void(void*, void*, void*);

// Extern C function: aether_mem_ptr_to_long
int64_t aether_mem_ptr_to_long(void*);

// Extern C function: aether_mem_long_to_ptr
void* aether_mem_long_to_ptr(int64_t);

// Extern C function: aether_mem_copy
void* aether_mem_copy(void*, void*, int64_t);

// Extern C function: aether_mem_move
void* aether_mem_move(void*, void*, int64_t);

// Extern C function: aether_mem_compare
int aether_mem_compare(void*, void*, int64_t);

// Extern C function: aether_mem_set_bulk
void* aether_mem_set_bulk(void*, int, int64_t);

// Extern C function: aether_mem_wipe
void aether_mem_wipe(void*, int64_t);

// Extern C function: aether_mem_copy_at
void* aether_mem_copy_at(void*, int64_t, void*, int64_t, int64_t);

// Extern C function: aether_mem_move_at
void* aether_mem_move_at(void*, int64_t, void*, int64_t, int64_t);

// Extern C function: aether_mem_fill_at
void* aether_mem_fill_at(void*, int64_t, int, int64_t);

// Extern C function: aether_mem_compare_at
int aether_mem_compare_at(void*, int64_t, void*, int64_t, int64_t);

// Extern C function: aether_mem_get_u16_le
int aether_mem_get_u16_le(void*, int);

// Extern C function: aether_mem_get_u16_be
int aether_mem_get_u16_be(void*, int);

// Extern C function: aether_mem_set_u16_le
int aether_mem_set_u16_le(void*, int, int);

// Extern C function: aether_mem_set_u16_be
int aether_mem_set_u16_be(void*, int, int);

// Extern C function: aether_mem_get_u32_le
int64_t aether_mem_get_u32_le(void*, int);

// Extern C function: aether_mem_get_u32_be
int64_t aether_mem_get_u32_be(void*, int);

// Extern C function: aether_mem_set_u32_le
int aether_mem_set_u32_le(void*, int, int64_t);

// Extern C function: aether_mem_set_u32_be
int aether_mem_set_u32_be(void*, int, int64_t);

// Extern C function: aether_mem_get_u64_le
int64_t aether_mem_get_u64_le(void*, int);

// Extern C function: aether_mem_get_u64_be
int64_t aether_mem_get_u64_be(void*, int);

// Extern C function: aether_mem_set_u64_le
int aether_mem_set_u64_le(void*, int, int64_t);

// Extern C function: aether_mem_set_u64_be
int aether_mem_set_u64_be(void*, int, int64_t);

// Extern C function: aether_heap_in_use
int64_t aether_heap_in_use(void);

// Extern C function: aether_heap_in_use_exact
int aether_heap_in_use_exact(void);

// Extern C function: aether_thread_epoch
int64_t aether_thread_epoch(void);

// Extern C function: aether_mem_get_byte_unchecked
int aether_mem_get_byte_unchecked(void*, int);

// Extern C function: aether_mem_set_byte_unchecked
int aether_mem_set_byte_unchecked(void*, int, int);

// Extern C function: aether_mem_get_byte_sz_unchecked
int aether_mem_get_byte_sz_unchecked(void*, size_t);

// Extern C function: aether_mem_set_byte_sz_unchecked
int aether_mem_set_byte_sz_unchecked(void*, size_t, int);

// Extern C function: aether_mem_get_ptr_unchecked
void* aether_mem_get_ptr_unchecked(void*, int);

// Extern C function: aether_mem_set_ptr_unchecked
int aether_mem_set_ptr_unchecked(void*, int, void*);

// Extern C function: aether_mem_get_int_unchecked
int aether_mem_get_int_unchecked(void*, int);

// Extern C function: aether_mem_set_int_unchecked
int aether_mem_set_int_unchecked(void*, int, int);

// Extern C function: aether_mem_get_long_unchecked
int64_t aether_mem_get_long_unchecked(void*, int);

// Extern C function: aether_mem_set_long_unchecked
int aether_mem_set_long_unchecked(void*, int, int64_t);

// Extern C function: aether_mem_get_int8_unchecked
int aether_mem_get_int8_unchecked(void*, int);

// Extern C function: aether_mem_set_int8_unchecked
int aether_mem_set_int8_unchecked(void*, int, int);

// Extern C function: aether_mem_get_uint8_unchecked
int aether_mem_get_uint8_unchecked(void*, int);

// Extern C function: aether_mem_set_uint8_unchecked
int aether_mem_set_uint8_unchecked(void*, int, int);

// Extern C function: aether_mem_get_int16_unchecked
int aether_mem_get_int16_unchecked(void*, int);

// Extern C function: aether_mem_set_int16_unchecked
int aether_mem_set_int16_unchecked(void*, int, int);

// Extern C function: aether_mem_get_uint16_unchecked
int aether_mem_get_uint16_unchecked(void*, int);

// Extern C function: aether_mem_set_uint16_unchecked
int aether_mem_set_uint16_unchecked(void*, int, int);

// Extern C function: aether_mem_get_uint32_unchecked
int64_t aether_mem_get_uint32_unchecked(void*, int);

// Extern C function: aether_mem_set_uint32_unchecked
int aether_mem_set_uint32_unchecked(void*, int, int64_t);

// Extern C function: aether_mem_get_float32_unchecked
double aether_mem_get_float32_unchecked(void*, int);

// Extern C function: aether_mem_set_float32_unchecked
int aether_mem_set_float32_unchecked(void*, int, double);

// Extern C function: aether_mem_get_float64_unchecked
double aether_mem_get_float64_unchecked(void*, int);

// Extern C function: aether_mem_set_float64_unchecked
int aether_mem_set_float64_unchecked(void*, int, double);


static void* ct_declassify_hook = NULL;
// Import: std.bytes
// Import: std.encoding
// Import: std.string
// Import: std.cryptography.ct
// Import: std.cryptography.ed25519
// Import: std.cryptography.hmac
// Import: std.cryptography.sha2
#line 28 "examples/03-std/11-cryptography.ae"
int tag_ok(const char* key, const char* msg, void* received) {
_AE_C11_ONLY(AetherSlice _ae_eo0;) AetherSlice _ae_ad_0; int _ae_ad_0_j; AetherSlice _ae_ad_1; int _ae_ad_1_j; void* _ae_ad_r0; 
#line 29 "examples/03-std/11-cryptography.ae"
void* expected = _AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo0) (string_bytes(key)) _AE_SEQ_NEXT (_ae_ad_0 = _ae_eo0, _ae_ad_0_j = aether_slice_journal((const void*)&_ae_ad_0, _ae_ad_0, aether_slice_release_at), _ae_ad_1 = string_bytes(msg), _ae_ad_1_j = aether_slice_journal((const void*)&_ae_ad_1, _ae_ad_1, aether_slice_release_at), _ae_ad_r0 = hmac_hmac_sha256(_ae_eo0, _ae_ad_1), aether_unwind_forget_tok(_ae_ad_0_j, (const void*)&_ae_ad_0), aether_slice_release_at((const void*)&_ae_ad_0), aether_unwind_forget_tok(_ae_ad_1_j, (const void*)&_ae_ad_1), aether_slice_release_at((const void*)&_ae_ad_1), _ae_ad_r0) _AE_SEQ_CLOSE;
_AE_C11_ONLY(AetherSlice _ae_eo1;) AetherSlice _ae_ad_2; int _ae_ad_2_j; AetherSlice _ae_ad_3; int _ae_ad_3_j; int _ae_ad_r1; 
#line 30 "examples/03-std/11-cryptography.ae"
int same = (_AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo1) (bytes_view(expected)) _AE_SEQ_NEXT (_ae_ad_2 = _ae_eo1, _ae_ad_2_j = aether_slice_journal((const void*)&_ae_ad_2, _ae_ad_2, aether_slice_release_at), _ae_ad_3 = bytes_view(received), _ae_ad_3_j = aether_slice_journal((const void*)&_ae_ad_3, _ae_ad_3, aether_slice_release_at), _ae_ad_r1 = ct_bytes_eq_slice(_ae_eo1, _ae_ad_3), aether_unwind_forget_tok(_ae_ad_2_j, (const void*)&_ae_ad_2), aether_slice_release_at((const void*)&_ae_ad_2), aether_unwind_forget_tok(_ae_ad_3_j, (const void*)&_ae_ad_3), aether_slice_release_at((const void*)&_ae_ad_3), _ae_ad_r1) _AE_SEQ_CLOSE == 1);
#line 31 "examples/03-std/11-cryptography.ae"
bytes_free(expected);
#line 32 "examples/03-std/11-cryptography.ae"
    {
        int _ae_builder_ret = same;
#line 32 "examples/03-std/11-cryptography.ae"
#line 32 "examples/03-std/11-cryptography.ae"
        return _ae_builder_ret;
    }
}

#line 91 "std/bytes/module.ae"
static inline AETHER_MAYBE_UNUSED int bytes_set_length(void* b, int length) {
    {
        int _ae_builder_ret = aether_bytes_set_length(b, length);
#line 91 "std/bytes/module.ae"
#line 91 "std/bytes/module.ae"
        return _ae_builder_ret;
    }
}

#line 93 "std/bytes/module.ae"
static inline AETHER_MAYBE_UNUSED void* bytes_new(int initial_capacity) {
#line 94 "std/bytes/module.ae"
    {
        void* _ae_builder_ret = aether_bytes_new(initial_capacity);
#line 94 "std/bytes/module.ae"
#line 94 "std/bytes/module.ae"
        return _ae_builder_ret;
    }
}

#line 105 "std/bytes/module.ae"
static inline AETHER_MAYBE_UNUSED AetherSlice bytes_view(void* b) {
#line 106 "std/bytes/module.ae"
if (b == NULL) {
        {
#line 107 "std/bytes/module.ae"
            {
                AetherSlice _ae_builder_ret = aether_slice_make((void*)0, 0);
#line 107 "std/bytes/module.ae"
#line 107 "std/bytes/module.ae"
                return _ae_builder_ret;
            }
        }
    }
_AE_C11_ONLY(AetherSlice _ae_eo2;) 
#line 109 "std/bytes/module.ae"
    {
        AetherSlice _ae_builder_ret = aether_slice_copy(_AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo2) (aether_slice_view((void*)(aether_bytes_data(b)))) _AE_SEQ_NEXT aether_slice_sub(_ae_eo2, (int64_t)(0), (int64_t)(aether_bytes_length(b)), sizeof(unsigned char), "std/bytes/module.ae", 109) _AE_SEQ_CLOSE);
#line 109 "std/bytes/module.ae"
#line 109 "std/bytes/module.ae"
        return _ae_builder_ret;
    }
}

#line 123 "std/bytes/module.ae"
static inline AETHER_MAYBE_UNUSED void bytes_unbounded(const char* fname) {
#line 124 "std/bytes/module.ae"
    aether_panic_capture_stack();
    aether_panic_owned(_aether_interp("bytes.%s: the slice has no bound (.len -1); give it one, as `(p as byte[])[0..n]`", (const void*)(fname)), aether_unwind_free_str);
}

#line 138 "std/bytes/module.ae"
static inline AETHER_MAYBE_UNUSED int bytes_copy_from_slice(void* b, int dst, AetherSlice s) {
#line 139 "std/bytes/module.ae"
if ((aether_slice_len_int(s)) < 0) {
        {
#line 140 "std/bytes/module.ae"
bytes_unbounded(((const char*)&_ae_slit_cce699745b3ce668));
        }
    }
#line 142 "std/bytes/module.ae"
    {
        int _ae_builder_ret = aether_bytes_copy_from_ptr(b, dst, ((unsigned char*)(s).ptr), (aether_slice_len_int(s)));
#line 142 "std/bytes/module.ae"
#line 142 "std/bytes/module.ae"
        return _ae_builder_ret;
    }
}

#line 172 "std/bytes/module.ae"
static inline AETHER_MAYBE_UNUSED int bytes_length(void* b) {
#line 173 "std/bytes/module.ae"
    {
        int _ae_builder_ret = aether_bytes_length(b);
#line 173 "std/bytes/module.ae"
#line 173 "std/bytes/module.ae"
        return _ae_builder_ret;
    }
}

#line 182 "std/bytes/module.ae"
static inline AETHER_MAYBE_UNUSED int bytes_set(void* b, int index, int value) {
#line 183 "std/bytes/module.ae"
    {
        int _ae_builder_ret = aether_bytes_set(b, index, value);
#line 183 "std/bytes/module.ae"
#line 183 "std/bytes/module.ae"
        return _ae_builder_ret;
    }
}

#line 191 "std/bytes/module.ae"
static inline AETHER_MAYBE_UNUSED int bytes_get(void* b, int index) {
#line 192 "std/bytes/module.ae"
    {
        int _ae_builder_ret = aether_bytes_get(b, index);
#line 192 "std/bytes/module.ae"
#line 192 "std/bytes/module.ae"
        return _ae_builder_ret;
    }
}

#line 260 "std/bytes/module.ae"
static inline AETHER_MAYBE_UNUSED int bytes_get_be32(void* b, int index) {
#line 261 "std/bytes/module.ae"
    {
        int _ae_builder_ret = aether_bytes_get_be32(b, index);
#line 261 "std/bytes/module.ae"
#line 261 "std/bytes/module.ae"
        return _ae_builder_ret;
    }
}

#line 267 "std/bytes/module.ae"
static inline AETHER_MAYBE_UNUSED int bytes_set_be64(void* b, int index, int64_t value) {
#line 268 "std/bytes/module.ae"
    {
        int _ae_builder_ret = aether_bytes_set_be64(b, index, value);
#line 268 "std/bytes/module.ae"
#line 268 "std/bytes/module.ae"
        return _ae_builder_ret;
    }
}

#line 273 "std/bytes/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t bytes_get_be64(void* b, int index) {
#line 274 "std/bytes/module.ae"
    {
        int64_t _ae_builder_ret = aether_bytes_get_be64(b, index);
#line 274 "std/bytes/module.ae"
#line 274 "std/bytes/module.ae"
        return _ae_builder_ret;
    }
}

#line 294 "std/bytes/module.ae"
static inline AETHER_MAYBE_UNUSED int bytes_copy_from_bytes(void* dst, int dst_off, void* src, int src_off, int length) {
#line 295 "std/bytes/module.ae"
    {
        int _ae_builder_ret = aether_bytes_copy_from_bytes(dst, dst_off, src, src_off, length);
#line 295 "std/bytes/module.ae"
#line 295 "std/bytes/module.ae"
        return _ae_builder_ret;
    }
}

#line 312 "std/bytes/module.ae"
static inline AETHER_MAYBE_UNUSED const char* bytes_finish(void* b, int length) {
#line 313 "std/bytes/module.ae"
    {
        const char* _ae_builder_ret = (const char*)(aether_string_adopt(aether_bytes_finish(b, length)));
#line 313 "std/bytes/module.ae"
#line 313 "std/bytes/module.ae"
        return _ae_builder_ret;
    }
}

#line 328 "std/bytes/module.ae"
static inline AETHER_MAYBE_UNUSED void bytes_free(void* b) {
#line 329 "std/bytes/module.ae"
aether_bytes_free(b);
}

#line 345 "std/bytes/module.ae"
static inline AETHER_MAYBE_UNUSED void bytes_wipe_free(void* b) {
#line 346 "std/bytes/module.ae"
aether_bytes_wipe_free(b);
}

#line 39 "std/encoding/module.ae"
static inline AETHER_MAYBE_UNUSED int encoding_hex_digit(int nibble) {
#line 40 "std/encoding/module.ae"
if (nibble < 10) {
        {
            {
                int _ae_builder_ret = (48 + nibble);
#line 40 "std/encoding/module.ae"
#line 40 "std/encoding/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 41 "std/encoding/module.ae"
    {
        int _ae_builder_ret = (87 + nibble);
#line 41 "std/encoding/module.ae"
#line 41 "std/encoding/module.ae"
        return _ae_builder_ret;
    }
}

#line 54 "std/encoding/module.ae"
static inline AETHER_MAYBE_UNUSED void encoding_unbounded(const char* fname) {
#line 55 "std/encoding/module.ae"
    aether_panic_capture_stack();
    aether_panic_owned(_aether_interp("encoding.%s: the slice has no bound (.len -1); give it one, as `(p as byte[])[0..n]`", (const void*)(fname)), aether_unwind_free_str);
}

#line 60 "std/encoding/module.ae"
static AETHER_MAYBE_UNUSED const char* encoding_hex_encode__aether_view(AetherSlice data) {
#line 61 "std/encoding/module.ae"
if ((aether_slice_len_int(data)) < 0) {
        {
encoding_unbounded(((const char*)&_ae_slit_618de1d6b4ff6e05));
        }
    }
#line 62 "std/encoding/module.ae"
int length = (aether_slice_len_int(data));
#line 63 "std/encoding/module.ae"
if (length <= 0) {
        {
            {
                const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 63 "std/encoding/module.ae"
#line 63 "std/encoding/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 64 "std/encoding/module.ae"
void* buf = bytes_new((length * 2));
#line 65 "std/encoding/module.ae"
int i = 0;
    int c = 0;
while (i < length) {
        {
#line 67 "std/encoding/module.ae"
c = ((*(unsigned char*)aether_slice_view_at(data, (int64_t)(i), sizeof(unsigned char))) & 255);
#line 68 "std/encoding/module.ae"
bytes_set(buf, (i * 2), encoding_hex_digit(((c >> 4) & 15)));
#line 69 "std/encoding/module.ae"
bytes_set(buf, ((i * 2) + 1), encoding_hex_digit((c & 15)));
#line 70 "std/encoding/module.ae"
i = (i + 1);
        }
    }
#line 72 "std/encoding/module.ae"
    {
        const char* _ae_builder_ret = (const char*)(bytes_finish(buf, (length * 2)));
#line 72 "std/encoding/module.ae"
#line 72 "std/encoding/module.ae"
        return _ae_builder_ret;
    }
}

#line 60 "std/encoding/module.ae"
static AETHER_MAYBE_UNUSED const char* encoding_hex_encode(AetherSlice data) {
    if (data.len == AETHER_SLICE_UNBOUNDED) return encoding_hex_encode__aether_view(data);
#line 61 "std/encoding/module.ae"
if ((aether_slice_len_int(data)) < 0) {
        {
encoding_unbounded(((const char*)&_ae_slit_618de1d6b4ff6e05));
        }
    }
#line 62 "std/encoding/module.ae"
int length = (aether_slice_len_int(data));
#line 63 "std/encoding/module.ae"
if (length <= 0) {
        {
            {
                const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 63 "std/encoding/module.ae"
#line 63 "std/encoding/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 64 "std/encoding/module.ae"
void* buf = bytes_new((length * 2));
#line 65 "std/encoding/module.ae"
int i = 0;
    int c = 0;
while (i < length) {
        {
#line 67 "std/encoding/module.ae"
c = ((*(unsigned char*)aether_slice_view_at(data, (int64_t)(i), sizeof(unsigned char))) & 255);
#line 68 "std/encoding/module.ae"
bytes_set(buf, (i * 2), encoding_hex_digit(((c >> 4) & 15)));
#line 69 "std/encoding/module.ae"
bytes_set(buf, ((i * 2) + 1), encoding_hex_digit((c & 15)));
#line 70 "std/encoding/module.ae"
i = (i + 1);
        }
    }
#line 72 "std/encoding/module.ae"
    {
        const char* _ae_builder_ret = (const char*)(bytes_finish(buf, (length * 2)));
#line 72 "std/encoding/module.ae"
#line 72 "std/encoding/module.ae"
        return _ae_builder_ret;
    }
}

#line 351 "std/encoding/module.ae"
static inline AETHER_MAYBE_UNUSED void encoding_csv_free(void* handle) {
#line 352 "std/encoding/module.ae"
string_array_free(handle);
}

#line 877 "std/string/module.ae"
static inline AETHER_MAYBE_UNUSED AetherSlice string_bytes(const char* s) {
#line 878 "std/string/module.ae"
int n = aether_string_length_inline(s);
#line 879 "std/string/module.ae"
if (n <= 0) {
        {
            {
                AetherSlice _ae_builder_ret = aether_slice_make((void*)0, 0);
#line 879 "std/string/module.ae"
#line 879 "std/string/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 880 "std/string/module.ae"
    {
        AetherSlice _ae_builder_ret = aether_string_view(aether_slice_sub(aether_slice_view((void*)(aether_string_raw_ptr((void*)(s)))), (int64_t)(0), (int64_t)(n), sizeof(unsigned char), "std/string/module.ae", 880), (const void*)(s));
#line 880 "std/string/module.ae"
#line 880 "std/string/module.ae"
        return _ae_builder_ret;
    }
}

#line 57 "std/cryptography/ct/module.ae"
static inline AETHER_MAYBE_UNUSED int ct_eq(int a, int b) {
#line 58 "std/cryptography/ct/module.ae"
uint32_t x = ((uint32_t)((a ^ b)));
#line 59 "std/cryptography/ct/module.ae"
    {
        int _ae_builder_ret = ((int)(((((x | (0 - x)) >> 31) ^ 1) & 1)));
#line 59 "std/cryptography/ct/module.ae"
#line 59 "std/cryptography/ct/module.ae"
        return _ae_builder_ret;
    }
}

#line 88 "std/cryptography/ct/module.ae"
static AETHER_MAYBE_UNUSED int ct_bytes_eq_slice__aether_view(AetherSlice a, AetherSlice b) {
#line 89 "std/cryptography/ct/module.ae"
if ((aether_slice_len_int(a)) != (aether_slice_len_int(b))) {
        {
#line 90 "std/cryptography/ct/module.ae"
            {
                int _ae_builder_ret = 0;
#line 90 "std/cryptography/ct/module.ae"
#line 90 "std/cryptography/ct/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 92 "std/cryptography/ct/module.ae"
int acc = 0;
#line 93 "std/cryptography/ct/module.ae"
int i = 0;
while (i < (aether_slice_len_int(a))) {
        {
#line 95 "std/cryptography/ct/module.ae"
acc = (acc | (((*(unsigned char*)aether_slice_view_at(a, (int64_t)(i), sizeof(unsigned char))) ^ (*(unsigned char*)aether_slice_view_at(b, (int64_t)(i), sizeof(unsigned char)))) & 255));
#line 96 "std/cryptography/ct/module.ae"
i = (i + 1);
        }
    }
#line 98 "std/cryptography/ct/module.ae"
    {
        int _ae_builder_ret = ct_eq(acc, 0);
#line 98 "std/cryptography/ct/module.ae"
#line 98 "std/cryptography/ct/module.ae"
        return _ae_builder_ret;
    }
}

#line 88 "std/cryptography/ct/module.ae"
static AETHER_MAYBE_UNUSED int ct_bytes_eq_slice(AetherSlice a, AetherSlice b) {
    if (a.len == AETHER_SLICE_UNBOUNDED && b.len == AETHER_SLICE_UNBOUNDED) return ct_bytes_eq_slice__aether_view(a, b);
#line 89 "std/cryptography/ct/module.ae"
if ((aether_slice_len_int(a)) != (aether_slice_len_int(b))) {
        {
#line 90 "std/cryptography/ct/module.ae"
            {
                int _ae_builder_ret = 0;
#line 90 "std/cryptography/ct/module.ae"
#line 90 "std/cryptography/ct/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 92 "std/cryptography/ct/module.ae"
int acc = 0;
#line 93 "std/cryptography/ct/module.ae"
int i = 0;
while (i < (aether_slice_len_int(a))) {
        {
#line 95 "std/cryptography/ct/module.ae"
acc = (acc | (((*(unsigned char*)aether_slice_view_at(a, (int64_t)(i), sizeof(unsigned char))) ^ (*(unsigned char*)aether_slice_at(b, (int64_t)(i), sizeof(unsigned char), "std/cryptography/ct/module.ae", 95))) & 255));
#line 96 "std/cryptography/ct/module.ae"
i = (i + 1);
        }
    }
#line 98 "std/cryptography/ct/module.ae"
    {
        int _ae_builder_ret = ct_eq(acc, 0);
#line 98 "std/cryptography/ct/module.ae"
#line 98 "std/cryptography/ct/module.ae"
        return _ae_builder_ret;
    }
}

// Import: std.cryptography.ecc
#line 41 "std/cryptography/ed25519/module.ae"
static inline AETHER_MAYBE_UNUSED void* ed25519_sha512(AetherSlice b) {
    const char* err = NULL;
    aether_unwind_track_str_place((const void*)&err, NULL);
#line 42 "std/cryptography/ed25519/module.ae"
    _tuple_ptr_string _ae_tup0 = sha2_new(((const char*)&_ae_slit_f611536fffbffeeb));
    void* ctx = _ae_tup0._0;
    { const char* _ae_tmp_old = err; err = _ae_tup0._1; aether_heap_str_free(_ae_tmp_old); }
#line 43 "std/cryptography/ed25519/module.ae"
if (!string_equals(err, ((const char*)&_ae_slit_cbf29ce484222325))) {
        {
#line 44 "std/cryptography/ed25519/module.ae"
            {
                void* _ae_builder_ret = NULL;
#line 44 "std/cryptography/ed25519/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 44 "std/cryptography/ed25519/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 46 "std/cryptography/ed25519/module.ae"
sha2_update(ctx, b);
#line 47 "std/cryptography/ed25519/module.ae"
    {
        void* _ae_builder_ret = sha2_final_bytes(ctx);
#line 47 "std/cryptography/ed25519/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 47 "std/cryptography/ed25519/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
}

#line 50 "std/cryptography/ed25519/module.ae"
static inline AETHER_MAYBE_UNUSED void ed25519_wipe_free(void* b) {
#line 51 "std/cryptography/ed25519/module.ae"
bytes_wipe_free(b);
}

#line 56 "std/cryptography/ed25519/module.ae"
static inline AETHER_MAYBE_UNUSED void ed25519_expand_seed(void* seed, void* a_le, void* prefix) {
AetherSlice _ae_ad_4; int _ae_ad_4_j; void* _ae_ad_r2; 
#line 57 "std/cryptography/ed25519/module.ae"
void* h = (_ae_ad_4 = aether_slice_sub(bytes_view(seed), (int64_t)(0), (int64_t)(32), sizeof(unsigned char), "std/cryptography/ed25519/module.ae", 57), _ae_ad_4_j = aether_slice_journal((const void*)&_ae_ad_4, _ae_ad_4, aether_slice_release_at), _ae_ad_r2 = ed25519_sha512(_ae_ad_4), aether_unwind_forget_tok(_ae_ad_4_j, (const void*)&_ae_ad_4), aether_slice_release_at((const void*)&_ae_ad_4), _ae_ad_r2);
#line 58 "std/cryptography/ed25519/module.ae"
bytes_copy_from_bytes(a_le, 0, h, 0, 32);
#line 59 "std/cryptography/ed25519/module.ae"
bytes_set(a_le, 0, (bytes_get(a_le, 0) & 248));
#line 60 "std/cryptography/ed25519/module.ae"
bytes_set(a_le, 31, ((bytes_get(a_le, 31) & 63) | 64));
#line 61 "std/cryptography/ed25519/module.ae"
bytes_copy_from_bytes(prefix, 0, h, 32, 32);
#line 62 "std/cryptography/ed25519/module.ae"
ed25519_wipe_free(h);
}

#line 66 "std/cryptography/ed25519/module.ae"
static inline AETHER_MAYBE_UNUSED void* ed25519_publickey(void* seed) {
#line 67 "std/cryptography/ed25519/module.ae"
void* a_le = bytes_new(32);
#line 68 "std/cryptography/ed25519/module.ae"
void* prefix = bytes_new(32);
#line 69 "std/cryptography/ed25519/module.ae"
ed25519_expand_seed(seed, a_le, prefix);
#line 70 "std/cryptography/ed25519/module.ae"
void* pub = ecc_ed_scalar_mult_base(ae_const_ecc_ED25519, a_le);
#line 71 "std/cryptography/ed25519/module.ae"
ed25519_wipe_free(a_le);
#line 72 "std/cryptography/ed25519/module.ae"
ed25519_wipe_free(prefix);
#line 73 "std/cryptography/ed25519/module.ae"
    {
        void* _ae_builder_ret = pub;
#line 73 "std/cryptography/ed25519/module.ae"
#line 73 "std/cryptography/ed25519/module.ae"
        return _ae_builder_ret;
    }
}

#line 77 "std/cryptography/ed25519/module.ae"
static inline AETHER_MAYBE_UNUSED void* ed25519_sign(void* seed, AetherSlice msg) {
#line 78 "std/cryptography/ed25519/module.ae"
if ((aether_slice_len_int(msg)) < 0) {
        {
            aether_panic_capture_stack();
            aether_panic(((const char*)&_ae_slit_ff97a6d112f8f278));
        }
    }
#line 79 "std/cryptography/ed25519/module.ae"
    {
        void* _ae_builder_ret = ed25519_sign_with(seed, msg, NULL);
#line 79 "std/cryptography/ed25519/module.ae"
#line 79 "std/cryptography/ed25519/module.ae"
        return _ae_builder_ret;
    }
}

#line 96 "std/cryptography/ed25519/module.ae"
static AETHER_MAYBE_UNUSED void* ed25519_sign_with(void* seed, AetherSlice msg, void* extra) {
#line 97 "std/cryptography/ed25519/module.ae"
int msg_len = (aether_slice_len_int(msg));
#line 98 "std/cryptography/ed25519/module.ae"
void* a_le = bytes_new(32);
#line 99 "std/cryptography/ed25519/module.ae"
void* prefix = bytes_new(32);
#line 100 "std/cryptography/ed25519/module.ae"
ed25519_expand_seed(seed, a_le, prefix);
#line 101 "std/cryptography/ed25519/module.ae"
void* aenc = ecc_ed_scalar_mult_base(ae_const_ecc_ED25519, a_le);
#line 104 "std/cryptography/ed25519/module.ae"
int zl = 0;
#line 105 "std/cryptography/ed25519/module.ae"
if (extra != NULL) {
        {
#line 106 "std/cryptography/ed25519/module.ae"
zl = bytes_length(extra);
        }
    }
#line 108 "std/cryptography/ed25519/module.ae"
if (zl > 128) {
        {
zl = 128;
        }
    }
#line 109 "std/cryptography/ed25519/module.ae"
int zpad = 0;
#line 110 "std/cryptography/ed25519/module.ae"
if (zl > 0) {
        {
zpad = 128;
        }
    }
#line 111 "std/cryptography/ed25519/module.ae"
int rin_len = (zpad + 32 + msg_len);
#line 112 "std/cryptography/ed25519/module.ae"
void* rin = bytes_new(rin_len);
#line 113 "std/cryptography/ed25519/module.ae"
if (zpad > 0) {
        {
#line 114 "std/cryptography/ed25519/module.ae"
bytes_set(rin, (zpad - 1), 0);
#line 115 "std/cryptography/ed25519/module.ae"
bytes_copy_from_bytes(rin, 0, extra, 0, zl);
        }
    }
#line 117 "std/cryptography/ed25519/module.ae"
bytes_copy_from_bytes(rin, zpad, prefix, 0, 32);
#line 118 "std/cryptography/ed25519/module.ae"
if (msg_len > 0) {
        {
bytes_copy_from_slice(rin, (zpad + 32), aether_slice_sub(msg, (int64_t)(0), (int64_t)(msg_len), sizeof(unsigned char), "std/cryptography/ed25519/module.ae", 118));
        }
    }
AetherSlice _ae_ad_5; int _ae_ad_5_j; void* _ae_ad_r3; 
#line 119 "std/cryptography/ed25519/module.ae"
void* rh = (_ae_ad_5 = aether_slice_sub(bytes_view(rin), (int64_t)(0), (int64_t)(rin_len), sizeof(unsigned char), "std/cryptography/ed25519/module.ae", 119), _ae_ad_5_j = aether_slice_journal((const void*)&_ae_ad_5, _ae_ad_5, aether_slice_release_at), _ae_ad_r3 = ed25519_sha512(_ae_ad_5), aether_unwind_forget_tok(_ae_ad_5_j, (const void*)&_ae_ad_5), aether_slice_release_at((const void*)&_ae_ad_5), _ae_ad_r3);
#line 120 "std/cryptography/ed25519/module.ae"
void* r = ecc_ed_reduce(ae_const_ecc_ED25519, rh);
#line 121 "std/cryptography/ed25519/module.ae"
void* renc = ecc_ed_scalar_mult_base(ae_const_ecc_ED25519, r);
#line 124 "std/cryptography/ed25519/module.ae"
int kin_len = (64 + msg_len);
#line 125 "std/cryptography/ed25519/module.ae"
void* kin = bytes_new(kin_len);
#line 126 "std/cryptography/ed25519/module.ae"
bytes_copy_from_bytes(kin, 0, renc, 0, 32);
#line 127 "std/cryptography/ed25519/module.ae"
bytes_copy_from_bytes(kin, 32, aenc, 0, 32);
#line 128 "std/cryptography/ed25519/module.ae"
if (msg_len > 0) {
        {
bytes_copy_from_slice(kin, 64, aether_slice_sub(msg, (int64_t)(0), (int64_t)(msg_len), sizeof(unsigned char), "std/cryptography/ed25519/module.ae", 128));
        }
    }
AetherSlice _ae_ad_6; int _ae_ad_6_j; void* _ae_ad_r4; 
#line 129 "std/cryptography/ed25519/module.ae"
void* kh = (_ae_ad_6 = aether_slice_sub(bytes_view(kin), (int64_t)(0), (int64_t)(kin_len), sizeof(unsigned char), "std/cryptography/ed25519/module.ae", 129), _ae_ad_6_j = aether_slice_journal((const void*)&_ae_ad_6, _ae_ad_6, aether_slice_release_at), _ae_ad_r4 = ed25519_sha512(_ae_ad_6), aether_unwind_forget_tok(_ae_ad_6_j, (const void*)&_ae_ad_6), aether_slice_release_at((const void*)&_ae_ad_6), _ae_ad_r4);
#line 130 "std/cryptography/ed25519/module.ae"
void* k = ecc_ed_reduce(ae_const_ecc_ED25519, kh);
#line 133 "std/cryptography/ed25519/module.ae"
void* s = ecc_ed_sign_s(ae_const_ecc_ED25519, r, k, a_le);
#line 135 "std/cryptography/ed25519/module.ae"
void* sig = bytes_new(64);
#line 136 "std/cryptography/ed25519/module.ae"
bytes_copy_from_bytes(sig, 0, renc, 0, 32);
#line 137 "std/cryptography/ed25519/module.ae"
bytes_copy_from_bytes(sig, 32, s, 0, 32);
#line 139 "std/cryptography/ed25519/module.ae"
ed25519_wipe_free(a_le);
ed25519_wipe_free(prefix);
ed25519_wipe_free(rin);
ed25519_wipe_free(rh);
ed25519_wipe_free(r);
#line 140 "std/cryptography/ed25519/module.ae"
bytes_wipe_free(aenc);
bytes_wipe_free(renc);
bytes_wipe_free(kin);
bytes_wipe_free(kh);
bytes_wipe_free(k);
bytes_wipe_free(s);
#line 141 "std/cryptography/ed25519/module.ae"
    {
        void* _ae_builder_ret = sig;
#line 141 "std/cryptography/ed25519/module.ae"
#line 141 "std/cryptography/ed25519/module.ae"
        return _ae_builder_ret;
    }
}

#line 146 "std/cryptography/ed25519/module.ae"
static inline AETHER_MAYBE_UNUSED int ed25519_verify(void* public, AetherSlice msg, AetherSlice sig) {
#line 147 "std/cryptography/ed25519/module.ae"
if ((aether_slice_len_int(msg)) < 0) {
        {
            aether_panic_capture_stack();
            aether_panic(((const char*)&_ae_slit_bf2d50c50fa6835c));
        }
    }
#line 148 "std/cryptography/ed25519/module.ae"
if ((aether_slice_len_int(sig)) < 0) {
        {
            aether_panic_capture_stack();
            aether_panic(((const char*)&_ae_slit_6b4b7ecc6df54ff8));
        }
    }
#line 149 "std/cryptography/ed25519/module.ae"
if (((aether_slice_len_int(sig)) != 64) || (public == NULL) || (bytes_length(public) != 32)) {
        {
            {
                int _ae_builder_ret = 0;
#line 149 "std/cryptography/ed25519/module.ae"
#line 149 "std/cryptography/ed25519/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 150 "std/cryptography/ed25519/module.ae"
int msg_len = (aether_slice_len_int(msg));
#line 151 "std/cryptography/ed25519/module.ae"
void* renc = bytes_new(32);
#line 152 "std/cryptography/ed25519/module.ae"
bytes_copy_from_slice(renc, 0, aether_slice_sub(sig, (int64_t)(0), (int64_t)(32), sizeof(unsigned char), "std/cryptography/ed25519/module.ae", 152));
#line 153 "std/cryptography/ed25519/module.ae"
void* senc = bytes_new(32);
#line 154 "std/cryptography/ed25519/module.ae"
bytes_copy_from_slice(senc, 0, aether_slice_sub(sig, (int64_t)(32), (int64_t)(64), sizeof(unsigned char), "std/cryptography/ed25519/module.ae", 154));
#line 157 "std/cryptography/ed25519/module.ae"
int kin_len = (64 + msg_len);
#line 158 "std/cryptography/ed25519/module.ae"
void* kin = bytes_new(kin_len);
#line 159 "std/cryptography/ed25519/module.ae"
bytes_copy_from_bytes(kin, 0, renc, 0, 32);
#line 160 "std/cryptography/ed25519/module.ae"
bytes_copy_from_bytes(kin, 32, public, 0, 32);
#line 161 "std/cryptography/ed25519/module.ae"
if (msg_len > 0) {
        {
bytes_copy_from_slice(kin, 64, aether_slice_sub(msg, (int64_t)(0), (int64_t)(msg_len), sizeof(unsigned char), "std/cryptography/ed25519/module.ae", 161));
        }
    }
AetherSlice _ae_ad_7; int _ae_ad_7_j; void* _ae_ad_r5; 
#line 162 "std/cryptography/ed25519/module.ae"
void* kh = (_ae_ad_7 = aether_slice_sub(bytes_view(kin), (int64_t)(0), (int64_t)(kin_len), sizeof(unsigned char), "std/cryptography/ed25519/module.ae", 162), _ae_ad_7_j = aether_slice_journal((const void*)&_ae_ad_7, _ae_ad_7, aether_slice_release_at), _ae_ad_r5 = ed25519_sha512(_ae_ad_7), aether_unwind_forget_tok(_ae_ad_7_j, (const void*)&_ae_ad_7), aether_slice_release_at((const void*)&_ae_ad_7), _ae_ad_r5);
#line 163 "std/cryptography/ed25519/module.ae"
void* k = ecc_ed_reduce(ae_const_ecc_ED25519, kh);
#line 165 "std/cryptography/ed25519/module.ae"
int ok = ecc_ed_verify(ae_const_ecc_ED25519, public, renc, senc, k);
#line 166 "std/cryptography/ed25519/module.ae"
bytes_wipe_free(renc);
bytes_wipe_free(senc);
bytes_wipe_free(kin);
bytes_wipe_free(kh);
bytes_wipe_free(k);
#line 167 "std/cryptography/ed25519/module.ae"
    {
        int _ae_builder_ret = ok;
#line 167 "std/cryptography/ed25519/module.ae"
#line 167 "std/cryptography/ed25519/module.ae"
        return _ae_builder_ret;
    }
}

// Import: std.bits
// Import: std.mem
#line 60 "std/cryptography/hmac/module.ae"
static inline AETHER_MAYBE_UNUSED int hmac_block_size_for(const char* algo) {
#line 61 "std/cryptography/hmac/module.ae"
if (string_equals(algo, ((const char*)&_ae_slit_31c5f470214e1c5a))) {
        {
#line 62 "std/cryptography/hmac/module.ae"
            {
                int _ae_builder_ret = 64;
#line 62 "std/cryptography/hmac/module.ae"
#line 62 "std/cryptography/hmac/module.ae"
                return _ae_builder_ret;
            }
        }
#line 63 "std/cryptography/hmac/module.ae"
    } else {
if (string_equals(algo, ((const char*)&_ae_slit_31dd74702161d4bb))) {
            {
#line 64 "std/cryptography/hmac/module.ae"
                {
                    int _ae_builder_ret = 64;
#line 64 "std/cryptography/hmac/module.ae"
#line 64 "std/cryptography/hmac/module.ae"
                    return _ae_builder_ret;
                }
            }
#line 65 "std/cryptography/hmac/module.ae"
        } else {
if (string_equals(algo, ((const char*)&_ae_slit_f611536fffbffeeb))) {
                {
#line 66 "std/cryptography/hmac/module.ae"
                    {
                        int _ae_builder_ret = 128;
#line 66 "std/cryptography/hmac/module.ae"
#line 66 "std/cryptography/hmac/module.ae"
                        return _ae_builder_ret;
                    }
                }
#line 67 "std/cryptography/hmac/module.ae"
            } else {
if (string_equals(algo, ((const char*)&_ae_slit_28a53d701c009156))) {
                    {
#line 68 "std/cryptography/hmac/module.ae"
                        {
                            int _ae_builder_ret = 128;
#line 68 "std/cryptography/hmac/module.ae"
#line 68 "std/cryptography/hmac/module.ae"
                            return _ae_builder_ret;
                        }
                    }
#line 69 "std/cryptography/hmac/module.ae"
                } else {
if (string_equals(algo, ((const char*)&_ae_slit_1349a4c62916fe66))) {
                        {
#line 70 "std/cryptography/hmac/module.ae"
                            {
                                int _ae_builder_ret = 128;
#line 70 "std/cryptography/hmac/module.ae"
#line 70 "std/cryptography/hmac/module.ae"
                                return _ae_builder_ret;
                            }
                        }
#line 71 "std/cryptography/hmac/module.ae"
                    } else {
if (string_equals(algo, ((const char*)&_ae_slit_135434c62920479b))) {
                            {
#line 72 "std/cryptography/hmac/module.ae"
                                {
                                    int _ae_builder_ret = 128;
#line 72 "std/cryptography/hmac/module.ae"
#line 72 "std/cryptography/hmac/module.ae"
                                    return _ae_builder_ret;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
#line 74 "std/cryptography/hmac/module.ae"
    {
        int _ae_builder_ret = 0;
#line 74 "std/cryptography/hmac/module.ae"
#line 74 "std/cryptography/hmac/module.ae"
        return _ae_builder_ret;
    }
}

#line 81 "std/cryptography/hmac/module.ae"
static AETHER_MAYBE_UNUSED void* hmac_make_k0__aether_view(const char* algo, AetherSlice key, int block_size) {
    const char* herr = NULL;
    aether_unwind_track_str_place((const void*)&herr, NULL);
#line 82 "std/cryptography/hmac/module.ae"
if ((aether_slice_len_int(key)) < 0) {
        {
            aether_panic_capture_stack();
            aether_panic(((const char*)&_ae_slit_df1374d6a8f2c105));
        }
    }
#line 83 "std/cryptography/hmac/module.ae"
int key_len = (aether_slice_len_int(key));
#line 84 "std/cryptography/hmac/module.ae"
void* k0 = bytes_new(block_size);
#line 86 "std/cryptography/hmac/module.ae"
int j = 0;
while (j < block_size) {
        {
#line 88 "std/cryptography/hmac/module.ae"
bytes_set(k0, j, 0);
#line 89 "std/cryptography/hmac/module.ae"
j = (j + 1);
        }
    }
#line 91 "std/cryptography/hmac/module.ae"
    int i = 0;
if (key_len > block_size) {
        {
#line 93 "std/cryptography/hmac/module.ae"
            _tuple_ptr_string _ae_tup1 = sha2_new(algo);
            void* hctx = _ae_tup1._0;
            { const char* _ae_tmp_old = herr; herr = _ae_tup1._1; aether_heap_str_free(_ae_tmp_old); }
#line 94 "std/cryptography/hmac/module.ae"
if (!string_equals(herr, ((const char*)&_ae_slit_cbf29ce484222325))) {
                {
#line 95 "std/cryptography/hmac/module.ae"
bytes_wipe_free(k0);
#line 96 "std/cryptography/hmac/module.ae"
                    {
                        void* _ae_builder_ret = NULL;
#line 96 "std/cryptography/hmac/module.ae"
                        /* deferred */ aether_unwind_forget((const void*)&herr); aether_heap_str_free(herr); herr = NULL;
#line 96 "std/cryptography/hmac/module.ae"
                        return _ae_builder_ret;
                    }
                }
            }
#line 98 "std/cryptography/hmac/module.ae"
sha2_update(hctx, key);
#line 99 "std/cryptography/hmac/module.ae"
void* digest = sha2_final_bytes(hctx);
#line 100 "std/cryptography/hmac/module.ae"
int dl = bytes_length(digest);
#line 101 "std/cryptography/hmac/module.ae"
i = 0;
while (i < dl) {
                {
#line 103 "std/cryptography/hmac/module.ae"
bytes_set(k0, i, bytes_get(digest, i));
#line 104 "std/cryptography/hmac/module.ae"
i = (i + 1);
                }
            }
#line 106 "std/cryptography/hmac/module.ae"
bytes_wipe_free(digest);
        }
#line 107 "std/cryptography/hmac/module.ae"
    } else {
        {
#line 108 "std/cryptography/hmac/module.ae"
i = 0;
while (i < key_len) {
                {
#line 110 "std/cryptography/hmac/module.ae"
bytes_set(k0, i, (*(unsigned char*)aether_slice_view_at(key, (int64_t)(i), sizeof(unsigned char))));
#line 111 "std/cryptography/hmac/module.ae"
i = (i + 1);
                }
            }
        }
    }
#line 114 "std/cryptography/hmac/module.ae"
    {
        void* _ae_builder_ret = k0;
#line 114 "std/cryptography/hmac/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&herr); aether_heap_str_free(herr); herr = NULL;
#line 114 "std/cryptography/hmac/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&herr); aether_heap_str_free(herr); herr = NULL;
}

#line 81 "std/cryptography/hmac/module.ae"
static AETHER_MAYBE_UNUSED void* hmac_make_k0(const char* algo, AetherSlice key, int block_size) {
    if (key.len == AETHER_SLICE_UNBOUNDED) return hmac_make_k0__aether_view(algo, key, block_size);
    const char* herr = NULL;
    aether_unwind_track_str_place((const void*)&herr, NULL);
#line 82 "std/cryptography/hmac/module.ae"
if ((aether_slice_len_int(key)) < 0) {
        {
            aether_panic_capture_stack();
            aether_panic(((const char*)&_ae_slit_df1374d6a8f2c105));
        }
    }
#line 83 "std/cryptography/hmac/module.ae"
int key_len = (aether_slice_len_int(key));
#line 84 "std/cryptography/hmac/module.ae"
void* k0 = bytes_new(block_size);
#line 86 "std/cryptography/hmac/module.ae"
int j = 0;
while (j < block_size) {
        {
#line 88 "std/cryptography/hmac/module.ae"
bytes_set(k0, j, 0);
#line 89 "std/cryptography/hmac/module.ae"
j = (j + 1);
        }
    }
#line 91 "std/cryptography/hmac/module.ae"
    int i = 0;
if (key_len > block_size) {
        {
#line 93 "std/cryptography/hmac/module.ae"
            _tuple_ptr_string _ae_tup2 = sha2_new(algo);
            void* hctx = _ae_tup2._0;
            { const char* _ae_tmp_old = herr; herr = _ae_tup2._1; aether_heap_str_free(_ae_tmp_old); }
#line 94 "std/cryptography/hmac/module.ae"
if (!string_equals(herr, ((const char*)&_ae_slit_cbf29ce484222325))) {
                {
#line 95 "std/cryptography/hmac/module.ae"
bytes_wipe_free(k0);
#line 96 "std/cryptography/hmac/module.ae"
                    {
                        void* _ae_builder_ret = NULL;
#line 96 "std/cryptography/hmac/module.ae"
                        /* deferred */ aether_unwind_forget((const void*)&herr); aether_heap_str_free(herr); herr = NULL;
#line 96 "std/cryptography/hmac/module.ae"
                        return _ae_builder_ret;
                    }
                }
            }
#line 98 "std/cryptography/hmac/module.ae"
sha2_update(hctx, key);
#line 99 "std/cryptography/hmac/module.ae"
void* digest = sha2_final_bytes(hctx);
#line 100 "std/cryptography/hmac/module.ae"
int dl = bytes_length(digest);
#line 101 "std/cryptography/hmac/module.ae"
i = 0;
while (i < dl) {
                {
#line 103 "std/cryptography/hmac/module.ae"
bytes_set(k0, i, bytes_get(digest, i));
#line 104 "std/cryptography/hmac/module.ae"
i = (i + 1);
                }
            }
#line 106 "std/cryptography/hmac/module.ae"
bytes_wipe_free(digest);
        }
#line 107 "std/cryptography/hmac/module.ae"
    } else {
        {
#line 108 "std/cryptography/hmac/module.ae"
i = 0;
while (i < key_len) {
                {
#line 110 "std/cryptography/hmac/module.ae"
bytes_set(k0, i, (*(unsigned char*)aether_slice_at(key, (int64_t)(i), sizeof(unsigned char), "std/cryptography/hmac/module.ae", 110)));
#line 111 "std/cryptography/hmac/module.ae"
i = (i + 1);
                }
            }
        }
    }
#line 114 "std/cryptography/hmac/module.ae"
    {
        void* _ae_builder_ret = k0;
#line 114 "std/cryptography/hmac/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&herr); aether_heap_str_free(herr); herr = NULL;
#line 114 "std/cryptography/hmac/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&herr); aether_heap_str_free(herr); herr = NULL;
}

#line 121 "std/cryptography/hmac/module.ae"
static AETHER_MAYBE_UNUSED _tuple_ptr_string hmac_new(const char* algo, AetherSlice key) {
    const char* ierr = NULL;
    aether_unwind_track_str_place((const void*)&ierr, NULL);
#line 122 "std/cryptography/hmac/module.ae"
int bs = hmac_block_size_for(algo);
#line 123 "std/cryptography/hmac/module.ae"
if (bs == 0) {
        {
#line 124 "std/cryptography/hmac/module.ae"
            {
                _tuple_ptr_string _ae_builder_ret = (_tuple_ptr_string){NULL, ((const char*)&_ae_slit_049a4de10bff2ed8)};
#line 124 "std/cryptography/hmac/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&ierr); aether_heap_str_free(ierr); ierr = NULL;
#line 124 "std/cryptography/hmac/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 126 "std/cryptography/hmac/module.ae"
hmac_HmacCtx* ctx = ((hmac_HmacCtx*)(_aether_alloc_or_null((size_t)(((int)sizeof(struct hmac_HmacCtx))))));
#line 127 "std/cryptography/hmac/module.ae"
if (ctx == NULL) {
        {
#line 128 "std/cryptography/hmac/module.ae"
            {
                _tuple_ptr_string _ae_builder_ret = (_tuple_ptr_string){NULL, ((const char*)&_ae_slit_b9e086e32551d9d4)};
#line 128 "std/cryptography/hmac/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&ierr); aether_heap_str_free(ierr); ierr = NULL;
#line 128 "std/cryptography/hmac/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 130 "std/cryptography/hmac/module.ae"
void* k0 = hmac_make_k0(algo, key, bs);
#line 131 "std/cryptography/hmac/module.ae"
if (k0 == NULL) {
        {
#line 132 "std/cryptography/hmac/module.ae"
mem_wipe(ctx, ((int)sizeof(struct hmac_HmacCtx)));
#line 133 "std/cryptography/hmac/module.ae"
free((void*)ctx);
#line 134 "std/cryptography/hmac/module.ae"
            {
                _tuple_ptr_string _ae_builder_ret = (_tuple_ptr_string){NULL, ((const char*)&_ae_slit_049a4de10bff2ed8)};
#line 134 "std/cryptography/hmac/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&ierr); aether_heap_str_free(ierr); ierr = NULL;
#line 134 "std/cryptography/hmac/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 138 "std/cryptography/hmac/module.ae"
void* ipad = bytes_new(bs);
#line 139 "std/cryptography/hmac/module.ae"
void* opad = bytes_new(bs);
#line 140 "std/cryptography/hmac/module.ae"
int i = 0;
    int kb = 0;
while (i < bs) {
        {
#line 142 "std/cryptography/hmac/module.ae"
kb = bytes_get(k0, i);
#line 143 "std/cryptography/hmac/module.ae"
bytes_set(ipad, i, ((kb ^ 0x36) & 255));
#line 144 "std/cryptography/hmac/module.ae"
bytes_set(opad, i, ((kb ^ 0x5c) & 255));
#line 145 "std/cryptography/hmac/module.ae"
i = (i + 1);
        }
    }
#line 147 "std/cryptography/hmac/module.ae"
bytes_wipe_free(k0);
#line 150 "std/cryptography/hmac/module.ae"
    _tuple_ptr_string _ae_tup3 = sha2_new(algo);
    void* inner = _ae_tup3._0;
    { const char* _ae_tmp_old = ierr; ierr = _ae_tup3._1; aether_heap_str_free(_ae_tmp_old); }
#line 151 "std/cryptography/hmac/module.ae"
if (!string_equals(ierr, ((const char*)&_ae_slit_cbf29ce484222325))) {
        {
#line 152 "std/cryptography/hmac/module.ae"
bytes_wipe_free(ipad);
#line 153 "std/cryptography/hmac/module.ae"
bytes_wipe_free(opad);
#line 154 "std/cryptography/hmac/module.ae"
mem_wipe(ctx, ((int)sizeof(struct hmac_HmacCtx)));
#line 155 "std/cryptography/hmac/module.ae"
free((void*)ctx);
#line 156 "std/cryptography/hmac/module.ae"
            {
                _tuple_ptr_string _ae_builder_ret = (_tuple_ptr_string){NULL, aether_uniform_heap_str((const char*)(ierr), 0)};
#line 156 "std/cryptography/hmac/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&ierr); aether_heap_str_free(ierr); ierr = NULL;
#line 156 "std/cryptography/hmac/module.ae"
                return _ae_builder_ret;
            }
        }
    }
AetherSlice _ae_ad_8; int _ae_ad_8_j; 
#line 158 "std/cryptography/hmac/module.ae"
(_ae_ad_8 = aether_slice_sub(bytes_view(ipad), (int64_t)(0), (int64_t)(bs), sizeof(unsigned char), "std/cryptography/hmac/module.ae", 158), _ae_ad_8_j = aether_slice_journal((const void*)&_ae_ad_8, _ae_ad_8, aether_slice_release_at), sha2_update(inner, _ae_ad_8), aether_unwind_forget_tok(_ae_ad_8_j, (const void*)&_ae_ad_8), aether_slice_release_at((const void*)&_ae_ad_8));
#line 159 "std/cryptography/hmac/module.ae"
bytes_wipe_free(ipad);
#line 161 "std/cryptography/hmac/module.ae"
(ctx->inner = inner);
#line 162 "std/cryptography/hmac/module.ae"
(ctx->opad = opad);
#line 163 "std/cryptography/hmac/module.ae"
(ctx->block_size = bs);
#line 164 "std/cryptography/hmac/module.ae"
    { const char* _ae_tmp_old = ctx->algo; ctx->algo = aether_uniform_heap_str((const char*)(algo), 0); aether_heap_str_free(_ae_tmp_old); aether_string_publish(ctx->algo); }
#line 165 "std/cryptography/hmac/module.ae"
(ctx->digest_len = 0);
#line 166 "std/cryptography/hmac/module.ae"
    {
        _tuple_ptr_string _ae_builder_ret = (_tuple_ptr_string){ctx, ((const char*)&_ae_slit_cbf29ce484222325)};
#line 166 "std/cryptography/hmac/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&ierr); aether_heap_str_free(ierr); ierr = NULL;
#line 166 "std/cryptography/hmac/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&ierr); aether_heap_str_free(ierr); ierr = NULL;
}

#line 170 "std/cryptography/hmac/module.ae"
static inline AETHER_MAYBE_UNUSED void hmac_update(void* ctx, AetherSlice data) {
#line 171 "std/cryptography/hmac/module.ae"
if ((aether_slice_len_int(data)) < 0) {
        {
            aether_panic_capture_stack();
            aether_panic(((const char*)&_ae_slit_8cf78114f496ef37));
        }
    }
#line 172 "std/cryptography/hmac/module.ae"
hmac_HmacCtx* c = ((hmac_HmacCtx*)(ctx));
#line 173 "std/cryptography/hmac/module.ae"
sha2_update(c->inner, data);
}

#line 179 "std/cryptography/hmac/module.ae"
static inline AETHER_MAYBE_UNUSED void* hmac_final_bytes(void* ctx) {
    const char* oerr = NULL;
    aether_unwind_track_str_place((const void*)&oerr, NULL);
#line 180 "std/cryptography/hmac/module.ae"
hmac_HmacCtx* c = ((hmac_HmacCtx*)(ctx));
#line 182 "std/cryptography/hmac/module.ae"
void* inner_digest = sha2_final_bytes(c->inner);
#line 183 "std/cryptography/hmac/module.ae"
(c->inner = NULL);
#line 184 "std/cryptography/hmac/module.ae"
int idl = bytes_length(inner_digest);
char* _ae_ad_9; int _ae_ad_9_j; _tuple_ptr_string _ae_ad_r6; 
#line 186 "std/cryptography/hmac/module.ae"
    _tuple_ptr_string _ae_tup4 = (_ae_ad_9 = (char*)aether_uniform_heap_str((const char*)(c->algo), 0), _ae_ad_9_j = aether_unwind_track_str_place((const void*)&_ae_ad_9, NULL), _ae_ad_r6 = sha2_new(_ae_ad_9), aether_unwind_forget_tok(_ae_ad_9_j, (const void*)&_ae_ad_9), aether_heap_str_free(_ae_ad_9), _ae_ad_r6);
    void* outer = _ae_tup4._0;
    { const char* _ae_tmp_old = oerr; oerr = _ae_tup4._1; aether_heap_str_free(_ae_tmp_old); }
#line 187 "std/cryptography/hmac/module.ae"
if (!string_equals(oerr, ((const char*)&_ae_slit_cbf29ce484222325))) {
        {
#line 188 "std/cryptography/hmac/module.ae"
bytes_wipe_free(inner_digest);
#line 189 "std/cryptography/hmac/module.ae"
bytes_wipe_free(c->opad);
#line 190 "std/cryptography/hmac/module.ae"
            { const char* _ae_tmp_old = c->algo; c->algo = ((const char*)&_ae_slit_cbf29ce484222325); aether_heap_str_free(_ae_tmp_old); aether_string_publish(c->algo); }
#line 191 "std/cryptography/hmac/module.ae"
mem_wipe(ctx, ((int)sizeof(struct hmac_HmacCtx)));
#line 192 "std/cryptography/hmac/module.ae"
free((void*)ctx);
#line 193 "std/cryptography/hmac/module.ae"
            {
                void* _ae_builder_ret = NULL;
#line 193 "std/cryptography/hmac/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&oerr); aether_heap_str_free(oerr); oerr = NULL;
#line 193 "std/cryptography/hmac/module.ae"
                return _ae_builder_ret;
            }
        }
    }
AetherSlice _ae_ad_10; _AE_C11_ONLY(AetherSlice _ae_eo3;) int _ae_ad_10_j; 
#line 195 "std/cryptography/hmac/module.ae"
(_ae_ad_10 = _AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo3) (bytes_view(c->opad)) _AE_SEQ_NEXT aether_slice_sub(_ae_eo3, (int64_t)(0), (int64_t)(c->block_size), sizeof(unsigned char), "std/cryptography/hmac/module.ae", 195) _AE_SEQ_CLOSE, _ae_ad_10_j = aether_slice_journal((const void*)&_ae_ad_10, _ae_ad_10, aether_slice_release_at), sha2_update(outer, _ae_ad_10), aether_unwind_forget_tok(_ae_ad_10_j, (const void*)&_ae_ad_10), aether_slice_release_at((const void*)&_ae_ad_10));
AetherSlice _ae_ad_11; int _ae_ad_11_j; 
#line 196 "std/cryptography/hmac/module.ae"
(_ae_ad_11 = aether_slice_sub(bytes_view(inner_digest), (int64_t)(0), (int64_t)(idl), sizeof(unsigned char), "std/cryptography/hmac/module.ae", 196), _ae_ad_11_j = aether_slice_journal((const void*)&_ae_ad_11, _ae_ad_11, aether_slice_release_at), sha2_update(outer, _ae_ad_11), aether_unwind_forget_tok(_ae_ad_11_j, (const void*)&_ae_ad_11), aether_slice_release_at((const void*)&_ae_ad_11));
#line 197 "std/cryptography/hmac/module.ae"
bytes_wipe_free(inner_digest);
#line 198 "std/cryptography/hmac/module.ae"
void* result = sha2_final_bytes(outer);
#line 200 "std/cryptography/hmac/module.ae"
bytes_wipe_free(c->opad);
#line 201 "std/cryptography/hmac/module.ae"
(c->opad = NULL);
#line 202 "std/cryptography/hmac/module.ae"
    { const char* _ae_tmp_old = c->algo; c->algo = ((const char*)&_ae_slit_cbf29ce484222325); aether_heap_str_free(_ae_tmp_old); aether_string_publish(c->algo); }
#line 203 "std/cryptography/hmac/module.ae"
mem_wipe(ctx, ((int)sizeof(struct hmac_HmacCtx)));
#line 204 "std/cryptography/hmac/module.ae"
free((void*)ctx);
#line 205 "std/cryptography/hmac/module.ae"
    {
        void* _ae_builder_ret = result;
#line 205 "std/cryptography/hmac/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&oerr); aether_heap_str_free(oerr); oerr = NULL;
#line 205 "std/cryptography/hmac/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&oerr); aether_heap_str_free(oerr); oerr = NULL;
}

#line 242 "std/cryptography/hmac/module.ae"
static inline AETHER_MAYBE_UNUSED void* hmac_hmac_bytes(const char* algo, AetherSlice key, AetherSlice msg) {
    const char* err = NULL;
    aether_unwind_track_str_place((const void*)&err, NULL);
#line 243 "std/cryptography/hmac/module.ae"
    _tuple_ptr_string _ae_tup5 = hmac_new(algo, key);
    void* ctx = _ae_tup5._0;
    { const char* _ae_tmp_old = err; err = _ae_tup5._1; aether_heap_str_free(_ae_tmp_old); }
#line 244 "std/cryptography/hmac/module.ae"
if (!string_equals(err, ((const char*)&_ae_slit_cbf29ce484222325))) {
        {
#line 245 "std/cryptography/hmac/module.ae"
            {
                void* _ae_builder_ret = NULL;
#line 245 "std/cryptography/hmac/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 245 "std/cryptography/hmac/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 247 "std/cryptography/hmac/module.ae"
hmac_update(ctx, msg);
#line 248 "std/cryptography/hmac/module.ae"
    {
        void* _ae_builder_ret = hmac_final_bytes(ctx);
#line 248 "std/cryptography/hmac/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 248 "std/cryptography/hmac/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
}

#line 260 "std/cryptography/hmac/module.ae"
static inline AETHER_MAYBE_UNUSED void* hmac_hmac_sha256(AetherSlice key, AetherSlice msg) {
#line 261 "std/cryptography/hmac/module.ae"
    {
        void* _ae_builder_ret = hmac_hmac_bytes(((const char*)&_ae_slit_31c5f470214e1c5a), key, msg);
#line 261 "std/cryptography/hmac/module.ae"
#line 261 "std/cryptography/hmac/module.ae"
        return _ae_builder_ret;
    }
}

#line 117 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t sha2_m32(int64_t x) {
#line 118 "std/cryptography/sha2/module.ae"
    {
        int64_t _ae_builder_ret = (x & 0xFFFFFFFF);
#line 118 "std/cryptography/sha2/module.ae"
#line 118 "std/cryptography/sha2/module.ae"
        return _ae_builder_ret;
    }
}

#line 127 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t sha2_theta0_256(int64_t x) {
_AE_C11_ONLY(int _ae_eo4;) _AE_C11_ONLY(int64_t _ae_eo5;) 
#line 128 "std/cryptography/sha2/module.ae"
    {
        int64_t _ae_builder_ret = (_AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo4) (bits_rotr32(x, 7)) _AE_SEQ_NEXT _AE_SEQ_LET(_ae_eo5) (((int64_t)_ae_eo4 ^ (int64_t)bits_rotr32(x, 18))) _AE_SEQ_NEXT (_ae_eo5 ^ (int64_t)bits_lsr32(x, 3)) _AE_SEQ_CLOSE & 0xFFFFFFFF);
#line 128 "std/cryptography/sha2/module.ae"
#line 128 "std/cryptography/sha2/module.ae"
        return _ae_builder_ret;
    }
}

#line 130 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t sha2_theta1_256(int64_t x) {
_AE_C11_ONLY(int _ae_eo6;) _AE_C11_ONLY(int64_t _ae_eo7;) 
#line 131 "std/cryptography/sha2/module.ae"
    {
        int64_t _ae_builder_ret = (_AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo6) (bits_rotr32(x, 17)) _AE_SEQ_NEXT _AE_SEQ_LET(_ae_eo7) (((int64_t)_ae_eo6 ^ (int64_t)bits_rotr32(x, 19))) _AE_SEQ_NEXT (_ae_eo7 ^ (int64_t)bits_lsr32(x, 10)) _AE_SEQ_CLOSE & 0xFFFFFFFF);
#line 131 "std/cryptography/sha2/module.ae"
#line 131 "std/cryptography/sha2/module.ae"
        return _ae_builder_ret;
    }
}

#line 133 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t sha2_sum0_256(int64_t x) {
_AE_C11_ONLY(int _ae_eo8;) _AE_C11_ONLY(int64_t _ae_eo9;) 
#line 134 "std/cryptography/sha2/module.ae"
    {
        int64_t _ae_builder_ret = (_AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo8) (bits_rotr32(x, 2)) _AE_SEQ_NEXT _AE_SEQ_LET(_ae_eo9) (((int64_t)_ae_eo8 ^ (int64_t)bits_rotr32(x, 13))) _AE_SEQ_NEXT (_ae_eo9 ^ (int64_t)bits_rotr32(x, 22)) _AE_SEQ_CLOSE & 0xFFFFFFFF);
#line 134 "std/cryptography/sha2/module.ae"
#line 134 "std/cryptography/sha2/module.ae"
        return _ae_builder_ret;
    }
}

#line 136 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t sha2_sum1_256(int64_t x) {
_AE_C11_ONLY(int _ae_eo10;) _AE_C11_ONLY(int64_t _ae_eo11;) 
#line 137 "std/cryptography/sha2/module.ae"
    {
        int64_t _ae_builder_ret = (_AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo10) (bits_rotr32(x, 6)) _AE_SEQ_NEXT _AE_SEQ_LET(_ae_eo11) (((int64_t)_ae_eo10 ^ (int64_t)bits_rotr32(x, 11))) _AE_SEQ_NEXT (_ae_eo11 ^ (int64_t)bits_rotr32(x, 25)) _AE_SEQ_CLOSE & 0xFFFFFFFF);
#line 137 "std/cryptography/sha2/module.ae"
#line 137 "std/cryptography/sha2/module.ae"
        return _ae_builder_ret;
    }
}

#line 139 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t sha2_ch32(int64_t x, int64_t y, int64_t z) {
#line 140 "std/cryptography/sha2/module.ae"
    {
        int64_t _ae_builder_ret = (((x & y) ^ ((~(x)) & z)) & 0xFFFFFFFF);
#line 140 "std/cryptography/sha2/module.ae"
#line 140 "std/cryptography/sha2/module.ae"
        return _ae_builder_ret;
    }
}

#line 142 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t sha2_maj32(int64_t x, int64_t y, int64_t z) {
#line 143 "std/cryptography/sha2/module.ae"
    {
        int64_t _ae_builder_ret = (((x & y) ^ (x & z) ^ (y & z)) & 0xFFFFFFFF);
#line 143 "std/cryptography/sha2/module.ae"
#line 143 "std/cryptography/sha2/module.ae"
        return _ae_builder_ret;
    }
}

#line 147 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t sha2_sigma0_512(int64_t x) {
_AE_C11_ONLY(int64_t _ae_eo12;) _AE_C11_ONLY(int64_t _ae_eo13;) 
#line 148 "std/cryptography/sha2/module.ae"
    {
        int64_t _ae_builder_ret = _AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo12) (bits_rotr64(x, 1)) _AE_SEQ_NEXT _AE_SEQ_LET(_ae_eo13) ((_ae_eo12 ^ bits_rotr64(x, 8))) _AE_SEQ_NEXT (_ae_eo13 ^ bits_lsr64(x, 7)) _AE_SEQ_CLOSE;
#line 148 "std/cryptography/sha2/module.ae"
#line 148 "std/cryptography/sha2/module.ae"
        return _ae_builder_ret;
    }
}

#line 150 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t sha2_sigma1_512(int64_t x) {
_AE_C11_ONLY(int64_t _ae_eo14;) _AE_C11_ONLY(int64_t _ae_eo15;) 
#line 151 "std/cryptography/sha2/module.ae"
    {
        int64_t _ae_builder_ret = _AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo14) (bits_rotr64(x, 19)) _AE_SEQ_NEXT _AE_SEQ_LET(_ae_eo15) ((_ae_eo14 ^ bits_rotr64(x, 61))) _AE_SEQ_NEXT (_ae_eo15 ^ bits_lsr64(x, 6)) _AE_SEQ_CLOSE;
#line 151 "std/cryptography/sha2/module.ae"
#line 151 "std/cryptography/sha2/module.ae"
        return _ae_builder_ret;
    }
}

#line 153 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t sha2_sum0_512(int64_t x) {
_AE_C11_ONLY(int64_t _ae_eo16;) _AE_C11_ONLY(int64_t _ae_eo17;) 
#line 154 "std/cryptography/sha2/module.ae"
    {
        int64_t _ae_builder_ret = _AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo16) (bits_rotr64(x, 28)) _AE_SEQ_NEXT _AE_SEQ_LET(_ae_eo17) ((_ae_eo16 ^ bits_rotr64(x, 34))) _AE_SEQ_NEXT (_ae_eo17 ^ bits_rotr64(x, 39)) _AE_SEQ_CLOSE;
#line 154 "std/cryptography/sha2/module.ae"
#line 154 "std/cryptography/sha2/module.ae"
        return _ae_builder_ret;
    }
}

#line 156 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t sha2_sum1_512(int64_t x) {
_AE_C11_ONLY(int64_t _ae_eo18;) _AE_C11_ONLY(int64_t _ae_eo19;) 
#line 157 "std/cryptography/sha2/module.ae"
    {
        int64_t _ae_builder_ret = _AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo18) (bits_rotr64(x, 14)) _AE_SEQ_NEXT _AE_SEQ_LET(_ae_eo19) ((_ae_eo18 ^ bits_rotr64(x, 18))) _AE_SEQ_NEXT (_ae_eo19 ^ bits_rotr64(x, 41)) _AE_SEQ_CLOSE;
#line 157 "std/cryptography/sha2/module.ae"
#line 157 "std/cryptography/sha2/module.ae"
        return _ae_builder_ret;
    }
}

#line 159 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t sha2_ch64(int64_t x, int64_t y, int64_t z) {
#line 160 "std/cryptography/sha2/module.ae"
    {
        int64_t _ae_builder_ret = ((x & y) ^ ((~(x)) & z));
#line 160 "std/cryptography/sha2/module.ae"
#line 160 "std/cryptography/sha2/module.ae"
        return _ae_builder_ret;
    }
}

#line 162 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t sha2_maj64(int64_t x, int64_t y, int64_t z) {
#line 163 "std/cryptography/sha2/module.ae"
    {
        int64_t _ae_builder_ret = ((x & y) ^ (x & z) ^ (y & z));
#line 163 "std/cryptography/sha2/module.ae"
#line 163 "std/cryptography/sha2/module.ae"
        return _ae_builder_ret;
    }
}

#line 171 "std/cryptography/sha2/module.ae"
static AETHER_MAYBE_UNUSED void sha2_process_block_256(sha2_Sha2Ctx* ctx) {
#line 173 "std/cryptography/sha2/module.ae"
int i = 0;
    int word = 0;
while (i < 16) {
        {
#line 175 "std/cryptography/sha2/module.ae"
word = bytes_get_be32(ctx->block, (i * 4));
#line 178 "std/cryptography/sha2/module.ae"
(ctx->w[i] = sha2_m32(word));
#line 179 "std/cryptography/sha2/module.ae"
i = (i + 1);
        }
    }
#line 182 "std/cryptography/sha2/module.ae"
i = 16;
    int64_t w2 = 0;
    int64_t w7 = 0;
    int64_t w15 = 0;
    int64_t w16 = 0;
    int64_t t1 = 0;
    int64_t t0 = 0;
    int64_t v = 0;
while (i < 64) {
        {
#line 184 "std/cryptography/sha2/module.ae"
w2 = ctx->w[(i - 2)];
#line 185 "std/cryptography/sha2/module.ae"
w7 = ctx->w[(i - 7)];
#line 186 "std/cryptography/sha2/module.ae"
w15 = ctx->w[(i - 15)];
#line 187 "std/cryptography/sha2/module.ae"
w16 = ctx->w[(i - 16)];
#line 189 "std/cryptography/sha2/module.ae"
t1 = sha2_theta1_256((w2 & 0xFFFFFFFF));
#line 190 "std/cryptography/sha2/module.ae"
t0 = sha2_theta0_256((w15 & 0xFFFFFFFF));
#line 191 "std/cryptography/sha2/module.ae"
v = sha2_m32((t1 + w7 + t0 + w16));
#line 192 "std/cryptography/sha2/module.ae"
(ctx->w[i] = v);
#line 193 "std/cryptography/sha2/module.ae"
i = (i + 1);
        }
    }
#line 196 "std/cryptography/sha2/module.ae"
int64_t a = sha2_m32(ctx->h0);
#line 197 "std/cryptography/sha2/module.ae"
int64_t b = sha2_m32(ctx->h1);
#line 198 "std/cryptography/sha2/module.ae"
int64_t c = sha2_m32(ctx->h2);
#line 199 "std/cryptography/sha2/module.ae"
int64_t d = sha2_m32(ctx->h3);
#line 200 "std/cryptography/sha2/module.ae"
int64_t e = sha2_m32(ctx->h4);
#line 201 "std/cryptography/sha2/module.ae"
int64_t f = sha2_m32(ctx->h5);
#line 202 "std/cryptography/sha2/module.ae"
int64_t g = sha2_m32(ctx->h6);
#line 203 "std/cryptography/sha2/module.ae"
int64_t h = sha2_m32(ctx->h7);
#line 205 "std/cryptography/sha2/module.ae"
i = 0;
    int64_t kv = 0;
    int64_t wv = 0;
    int64_t s1 = 0;
    int64_t chv = 0;
    int64_t s0 = 0;
    int64_t mjv = 0;
    int64_t t2 = 0;
while (i < 64) {
        {
#line 207 "std/cryptography/sha2/module.ae"
kv = ae_const_sha2_K256[i];
#line 208 "std/cryptography/sha2/module.ae"
wv = ctx->w[i];
#line 209 "std/cryptography/sha2/module.ae"
s1 = sha2_sum1_256(e);
#line 210 "std/cryptography/sha2/module.ae"
chv = sha2_ch32(e, f, g);
#line 211 "std/cryptography/sha2/module.ae"
t1 = sha2_m32((h + s1 + chv + kv + wv));
#line 212 "std/cryptography/sha2/module.ae"
s0 = sha2_sum0_256(a);
#line 213 "std/cryptography/sha2/module.ae"
mjv = sha2_maj32(a, b, c);
#line 214 "std/cryptography/sha2/module.ae"
t2 = sha2_m32((s0 + mjv));
#line 215 "std/cryptography/sha2/module.ae"
h = g;
#line 216 "std/cryptography/sha2/module.ae"
g = f;
#line 217 "std/cryptography/sha2/module.ae"
f = e;
#line 218 "std/cryptography/sha2/module.ae"
e = sha2_m32((d + t1));
#line 219 "std/cryptography/sha2/module.ae"
d = c;
#line 220 "std/cryptography/sha2/module.ae"
c = b;
#line 221 "std/cryptography/sha2/module.ae"
b = a;
#line 222 "std/cryptography/sha2/module.ae"
a = sha2_m32((t1 + t2));
#line 223 "std/cryptography/sha2/module.ae"
i = (i + 1);
        }
    }
#line 226 "std/cryptography/sha2/module.ae"
(ctx->h0 = sha2_m32((ctx->h0 + a)));
#line 227 "std/cryptography/sha2/module.ae"
(ctx->h1 = sha2_m32((ctx->h1 + b)));
#line 228 "std/cryptography/sha2/module.ae"
(ctx->h2 = sha2_m32((ctx->h2 + c)));
#line 229 "std/cryptography/sha2/module.ae"
(ctx->h3 = sha2_m32((ctx->h3 + d)));
#line 230 "std/cryptography/sha2/module.ae"
(ctx->h4 = sha2_m32((ctx->h4 + e)));
#line 231 "std/cryptography/sha2/module.ae"
(ctx->h5 = sha2_m32((ctx->h5 + f)));
#line 232 "std/cryptography/sha2/module.ae"
(ctx->h6 = sha2_m32((ctx->h6 + g)));
#line 233 "std/cryptography/sha2/module.ae"
(ctx->h7 = sha2_m32((ctx->h7 + h)));
}

#line 239 "std/cryptography/sha2/module.ae"
static AETHER_MAYBE_UNUSED void sha2_process_block_512(sha2_Sha2Ctx* ctx) {
#line 240 "std/cryptography/sha2/module.ae"
int i = 0;
    int64_t word = 0;
while (i < 16) {
        {
#line 242 "std/cryptography/sha2/module.ae"
word = bytes_get_be64(ctx->block, (i * 8));
#line 243 "std/cryptography/sha2/module.ae"
(ctx->w[i] = word);
#line 244 "std/cryptography/sha2/module.ae"
i = (i + 1);
        }
    }
#line 246 "std/cryptography/sha2/module.ae"
i = 16;
_AE_C11_ONLY(int64_t _ae_eo20;)     int64_t w2 = 0;
    int64_t w7 = 0;
    int64_t w15 = 0;
    int64_t w16 = 0;
    int64_t v = 0;
while (i < 80) {
        {
#line 248 "std/cryptography/sha2/module.ae"
w2 = ctx->w[(i - 2)];
#line 249 "std/cryptography/sha2/module.ae"
w7 = ctx->w[(i - 7)];
#line 250 "std/cryptography/sha2/module.ae"
w15 = ctx->w[(i - 15)];
#line 251 "std/cryptography/sha2/module.ae"
w16 = ctx->w[(i - 16)];
#line 252 "std/cryptography/sha2/module.ae"
v = (_AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo20) (sha2_sigma1_512(w2) + w7) _AE_SEQ_NEXT (_ae_eo20 + sha2_sigma0_512(w15)) _AE_SEQ_CLOSE + w16);
#line 253 "std/cryptography/sha2/module.ae"
(ctx->w[i] = v);
#line 254 "std/cryptography/sha2/module.ae"
i = (i + 1);
        }
    }
#line 257 "std/cryptography/sha2/module.ae"
int64_t a = ctx->h0;
#line 258 "std/cryptography/sha2/module.ae"
int64_t b = ctx->h1;
#line 259 "std/cryptography/sha2/module.ae"
int64_t c = ctx->h2;
#line 260 "std/cryptography/sha2/module.ae"
int64_t d = ctx->h3;
#line 261 "std/cryptography/sha2/module.ae"
int64_t e = ctx->h4;
#line 262 "std/cryptography/sha2/module.ae"
int64_t f = ctx->h5;
#line 263 "std/cryptography/sha2/module.ae"
int64_t g = ctx->h6;
#line 264 "std/cryptography/sha2/module.ae"
int64_t h = ctx->h7;
#line 266 "std/cryptography/sha2/module.ae"
i = 0;
_AE_C11_ONLY(int64_t _ae_eo21;) _AE_C11_ONLY(int64_t _ae_eo22;)     int64_t kv = 0;
    int64_t wv = 0;
    int64_t t1 = 0;
    int64_t t2 = 0;
while (i < 80) {
        {
#line 268 "std/cryptography/sha2/module.ae"
kv = ae_const_sha2_K512[i];
#line 269 "std/cryptography/sha2/module.ae"
wv = ctx->w[i];
#line 270 "std/cryptography/sha2/module.ae"
t1 = (_AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo21) (h + sha2_sum1_512(e)) _AE_SEQ_NEXT (_ae_eo21 + sha2_ch64(e, f, g)) _AE_SEQ_CLOSE + kv + wv);
#line 271 "std/cryptography/sha2/module.ae"
t2 = _AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo22) (sha2_sum0_512(a)) _AE_SEQ_NEXT (_ae_eo22 + sha2_maj64(a, b, c)) _AE_SEQ_CLOSE;
#line 272 "std/cryptography/sha2/module.ae"
h = g;
#line 273 "std/cryptography/sha2/module.ae"
g = f;
#line 274 "std/cryptography/sha2/module.ae"
f = e;
#line 275 "std/cryptography/sha2/module.ae"
e = (d + t1);
#line 276 "std/cryptography/sha2/module.ae"
d = c;
#line 277 "std/cryptography/sha2/module.ae"
c = b;
#line 278 "std/cryptography/sha2/module.ae"
b = a;
#line 279 "std/cryptography/sha2/module.ae"
a = (t1 + t2);
#line 280 "std/cryptography/sha2/module.ae"
i = (i + 1);
        }
    }
#line 283 "std/cryptography/sha2/module.ae"
(ctx->h0 = (ctx->h0 + a));
#line 284 "std/cryptography/sha2/module.ae"
(ctx->h1 = (ctx->h1 + b));
#line 285 "std/cryptography/sha2/module.ae"
(ctx->h2 = (ctx->h2 + c));
#line 286 "std/cryptography/sha2/module.ae"
(ctx->h3 = (ctx->h3 + d));
#line 287 "std/cryptography/sha2/module.ae"
(ctx->h4 = (ctx->h4 + e));
#line 288 "std/cryptography/sha2/module.ae"
(ctx->h5 = (ctx->h5 + f));
#line 289 "std/cryptography/sha2/module.ae"
(ctx->h6 = (ctx->h6 + g));
#line 290 "std/cryptography/sha2/module.ae"
(ctx->h7 = (ctx->h7 + h));
}

#line 293 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED void sha2_process_block(sha2_Sha2Ctx* ctx) {
#line 294 "std/cryptography/sha2/module.ae"
if (ctx->is512 == 1) {
        {
#line 295 "std/cryptography/sha2/module.ae"
sha2_process_block_512(ctx);
        }
#line 296 "std/cryptography/sha2/module.ae"
    } else {
        {
#line 297 "std/cryptography/sha2/module.ae"
sha2_process_block_256(ctx);
        }
    }
}

#line 307 "std/cryptography/sha2/module.ae"
static AETHER_MAYBE_UNUSED _tuple_ptr_string sha2_new(const char* algo) {
#line 308 "std/cryptography/sha2/module.ae"
sha2_Sha2Ctx* ctx = ((sha2_Sha2Ctx*)(_aether_alloc_or_null((size_t)(((int)sizeof(struct sha2_Sha2Ctx))))));
#line 309 "std/cryptography/sha2/module.ae"
if (ctx == NULL) {
        {
#line 310 "std/cryptography/sha2/module.ae"
            {
                _tuple_ptr_string _ae_builder_ret = (_tuple_ptr_string){NULL, ((const char*)&_ae_slit_b9e086e32551d9d4)};
#line 310 "std/cryptography/sha2/module.ae"
#line 310 "std/cryptography/sha2/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 312 "std/cryptography/sha2/module.ae"
(ctx->block_len = 0);
#line 313 "std/cryptography/sha2/module.ae"
(ctx->count_lo = 0);
#line 314 "std/cryptography/sha2/module.ae"
(ctx->count_hi = 0);
#line 316 "std/cryptography/sha2/module.ae"
int is512 = 0;
#line 317 "std/cryptography/sha2/module.ae"
if (string_equals(algo, ((const char*)&_ae_slit_31c5f470214e1c5a))) {
        {
#line 318 "std/cryptography/sha2/module.ae"
(ctx->h0 = 0x6a09e667);
#line 319 "std/cryptography/sha2/module.ae"
(ctx->h1 = 0xbb67ae85);
#line 320 "std/cryptography/sha2/module.ae"
(ctx->h2 = 0x3c6ef372);
#line 321 "std/cryptography/sha2/module.ae"
(ctx->h3 = 0xa54ff53a);
#line 322 "std/cryptography/sha2/module.ae"
(ctx->h4 = 0x510e527f);
#line 323 "std/cryptography/sha2/module.ae"
(ctx->h5 = 0x9b05688c);
#line 324 "std/cryptography/sha2/module.ae"
(ctx->h6 = 0x1f83d9ab);
#line 325 "std/cryptography/sha2/module.ae"
(ctx->h7 = 0x5be0cd19);
#line 326 "std/cryptography/sha2/module.ae"
(ctx->digest_len = 32);
        }
#line 327 "std/cryptography/sha2/module.ae"
    } else {
if (string_equals(algo, ((const char*)&_ae_slit_31dd74702161d4bb))) {
            {
#line 328 "std/cryptography/sha2/module.ae"
(ctx->h0 = 0xc1059ed8);
#line 329 "std/cryptography/sha2/module.ae"
(ctx->h1 = 0x367cd507);
#line 330 "std/cryptography/sha2/module.ae"
(ctx->h2 = 0x3070dd17);
#line 331 "std/cryptography/sha2/module.ae"
(ctx->h3 = 0xf70e5939);
#line 332 "std/cryptography/sha2/module.ae"
(ctx->h4 = 0xffc00b31);
#line 333 "std/cryptography/sha2/module.ae"
(ctx->h5 = 0x68581511);
#line 334 "std/cryptography/sha2/module.ae"
(ctx->h6 = 0x64f98fa7);
#line 335 "std/cryptography/sha2/module.ae"
(ctx->h7 = 0xbefa4fa4);
#line 336 "std/cryptography/sha2/module.ae"
(ctx->digest_len = 28);
            }
#line 337 "std/cryptography/sha2/module.ae"
        } else {
if (string_equals(algo, ((const char*)&_ae_slit_f611536fffbffeeb))) {
                {
#line 338 "std/cryptography/sha2/module.ae"
is512 = 1;
#line 339 "std/cryptography/sha2/module.ae"
(ctx->h0 = 0x6a09e667f3bcc908);
#line 340 "std/cryptography/sha2/module.ae"
(ctx->h1 = 0xbb67ae8584caa73b);
#line 341 "std/cryptography/sha2/module.ae"
(ctx->h2 = 0x3c6ef372fe94f82b);
#line 342 "std/cryptography/sha2/module.ae"
(ctx->h3 = 0xa54ff53a5f1d36f1);
#line 343 "std/cryptography/sha2/module.ae"
(ctx->h4 = 0x510e527fade682d1);
#line 344 "std/cryptography/sha2/module.ae"
(ctx->h5 = 0x9b05688c2b3e6c1f);
#line 345 "std/cryptography/sha2/module.ae"
(ctx->h6 = 0x1f83d9abfb41bd6b);
#line 346 "std/cryptography/sha2/module.ae"
(ctx->h7 = 0x5be0cd19137e2179);
#line 347 "std/cryptography/sha2/module.ae"
(ctx->digest_len = 64);
                }
#line 348 "std/cryptography/sha2/module.ae"
            } else {
if (string_equals(algo, ((const char*)&_ae_slit_28a53d701c009156))) {
                    {
#line 349 "std/cryptography/sha2/module.ae"
is512 = 1;
#line 350 "std/cryptography/sha2/module.ae"
(ctx->h0 = 0xcbbb9d5dc1059ed8);
#line 351 "std/cryptography/sha2/module.ae"
(ctx->h1 = 0x629a292a367cd507);
#line 352 "std/cryptography/sha2/module.ae"
(ctx->h2 = 0x9159015a3070dd17);
#line 353 "std/cryptography/sha2/module.ae"
(ctx->h3 = 0x152fecd8f70e5939);
#line 354 "std/cryptography/sha2/module.ae"
(ctx->h4 = 0x67332667ffc00b31);
#line 355 "std/cryptography/sha2/module.ae"
(ctx->h5 = 0x8eb44a8768581511);
#line 356 "std/cryptography/sha2/module.ae"
(ctx->h6 = 0xdb0c2e0d64f98fa7);
#line 357 "std/cryptography/sha2/module.ae"
(ctx->h7 = 0x47b5481dbefa4fa4);
#line 358 "std/cryptography/sha2/module.ae"
(ctx->digest_len = 48);
                    }
#line 359 "std/cryptography/sha2/module.ae"
                } else {
if (string_equals(algo, ((const char*)&_ae_slit_1349a4c62916fe66))) {
                        {
#line 360 "std/cryptography/sha2/module.ae"
is512 = 1;
#line 361 "std/cryptography/sha2/module.ae"
(ctx->h0 = 0x8c3d37c819544da2);
#line 362 "std/cryptography/sha2/module.ae"
(ctx->h1 = 0x73e1996689dcd4d6);
#line 363 "std/cryptography/sha2/module.ae"
(ctx->h2 = 0x1dfab7ae32ff9c82);
#line 364 "std/cryptography/sha2/module.ae"
(ctx->h3 = 0x679dd514582f9fcf);
#line 365 "std/cryptography/sha2/module.ae"
(ctx->h4 = 0x0f6d2b697bd44da8);
#line 366 "std/cryptography/sha2/module.ae"
(ctx->h5 = 0x77e36f7304c48942);
#line 367 "std/cryptography/sha2/module.ae"
(ctx->h6 = 0x3f9d85a86a1d36c8);
#line 368 "std/cryptography/sha2/module.ae"
(ctx->h7 = 0x1112e6ad91d692a1);
#line 369 "std/cryptography/sha2/module.ae"
(ctx->digest_len = 28);
                        }
#line 370 "std/cryptography/sha2/module.ae"
                    } else {
if (string_equals(algo, ((const char*)&_ae_slit_135434c62920479b))) {
                            {
#line 371 "std/cryptography/sha2/module.ae"
is512 = 1;
#line 372 "std/cryptography/sha2/module.ae"
(ctx->h0 = 0x22312194fc2bf72c);
#line 373 "std/cryptography/sha2/module.ae"
(ctx->h1 = 0x9f555fa3c84c64c2);
#line 374 "std/cryptography/sha2/module.ae"
(ctx->h2 = 0x2393b86b6f53b151);
#line 375 "std/cryptography/sha2/module.ae"
(ctx->h3 = 0x963877195940eabd);
#line 376 "std/cryptography/sha2/module.ae"
(ctx->h4 = 0x96283ee2a88effe3);
#line 377 "std/cryptography/sha2/module.ae"
(ctx->h5 = 0xbe5e1e2553863992);
#line 378 "std/cryptography/sha2/module.ae"
(ctx->h6 = 0x2b0199fc2c85b8aa);
#line 379 "std/cryptography/sha2/module.ae"
(ctx->h7 = 0x0eb72ddc81c52ca2);
#line 380 "std/cryptography/sha2/module.ae"
(ctx->digest_len = 32);
                            }
#line 381 "std/cryptography/sha2/module.ae"
                        } else {
                            {
#line 382 "std/cryptography/sha2/module.ae"
mem_wipe(ctx, ((int)sizeof(struct sha2_Sha2Ctx)));
#line 383 "std/cryptography/sha2/module.ae"
free((void*)ctx);
#line 384 "std/cryptography/sha2/module.ae"
                                {
                                    _tuple_ptr_string _ae_builder_ret = (_tuple_ptr_string){NULL, ((const char*)&_ae_slit_049a4de10bff2ed8)};
#line 384 "std/cryptography/sha2/module.ae"
#line 384 "std/cryptography/sha2/module.ae"
                                    return _ae_builder_ret;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
#line 387 "std/cryptography/sha2/module.ae"
(ctx->is512 = is512);
#line 388 "std/cryptography/sha2/module.ae"
if (is512 == 1) {
        {
#line 389 "std/cryptography/sha2/module.ae"
(ctx->block_size = 128);
        }
#line 390 "std/cryptography/sha2/module.ae"
    } else {
        {
#line 391 "std/cryptography/sha2/module.ae"
(ctx->block_size = 64);
        }
    }
#line 393 "std/cryptography/sha2/module.ae"
(ctx->block = bytes_new(ctx->block_size));
#line 395 "std/cryptography/sha2/module.ae"
int j = 0;
while (j < ctx->block_size) {
        {
#line 397 "std/cryptography/sha2/module.ae"
bytes_set(ctx->block, j, 0);
#line 398 "std/cryptography/sha2/module.ae"
j = (j + 1);
        }
    }
#line 400 "std/cryptography/sha2/module.ae"
    {
        _tuple_ptr_string _ae_builder_ret = (_tuple_ptr_string){ctx, ((const char*)&_ae_slit_cbf29ce484222325)};
#line 400 "std/cryptography/sha2/module.ae"
#line 400 "std/cryptography/sha2/module.ae"
        return _ae_builder_ret;
    }
}

#line 405 "std/cryptography/sha2/module.ae"
static AETHER_MAYBE_UNUSED void sha2_update__aether_view(void* ctx, AetherSlice data) {
#line 406 "std/cryptography/sha2/module.ae"
if ((aether_slice_len_int(data)) < 0) {
        {
            aether_panic_capture_stack();
            aether_panic(((const char*)&_ae_slit_187f6aab6e009466));
        }
    }
#line 407 "std/cryptography/sha2/module.ae"
int length = (aether_slice_len_int(data));
#line 408 "std/cryptography/sha2/module.ae"
sha2_Sha2Ctx* c = ((sha2_Sha2Ctx*)(ctx));
#line 409 "std/cryptography/sha2/module.ae"
if (length <= 0) {
        {
#line 410 "std/cryptography/sha2/module.ae"
            return;
        }
    }
#line 412 "std/cryptography/sha2/module.ae"
int bs = c->block_size;
#line 413 "std/cryptography/sha2/module.ae"
int i = 0;
    unsigned char b = 0;
while (i < length) {
        {
#line 415 "std/cryptography/sha2/module.ae"
b = (*(unsigned char*)aether_slice_view_at(data, (int64_t)(i), sizeof(unsigned char)));
#line 416 "std/cryptography/sha2/module.ae"
bytes_set(c->block, c->block_len, (b & 255));
#line 417 "std/cryptography/sha2/module.ae"
(c->block_len = (c->block_len + 1));
#line 418 "std/cryptography/sha2/module.ae"
if (c->block_len == bs) {
                {
#line 419 "std/cryptography/sha2/module.ae"
sha2_process_block(c);
#line 420 "std/cryptography/sha2/module.ae"
(c->block_len = 0);
                }
            }
#line 422 "std/cryptography/sha2/module.ae"
i = (i + 1);
        }
    }
#line 425 "std/cryptography/sha2/module.ae"
int64_t old_lo = c->count_lo;
#line 426 "std/cryptography/sha2/module.ae"
(c->count_lo = (c->count_lo + (int64_t)length));
#line 428 "std/cryptography/sha2/module.ae"
if (bits_ucmp64(c->count_lo, old_lo) < 0) {
        {
#line 429 "std/cryptography/sha2/module.ae"
(c->count_hi = (c->count_hi + (int64_t)1));
        }
    }
}

#line 405 "std/cryptography/sha2/module.ae"
static AETHER_MAYBE_UNUSED void sha2_update(void* ctx, AetherSlice data) {
    if (data.len == AETHER_SLICE_UNBOUNDED) { sha2_update__aether_view(ctx, data); return; }
#line 406 "std/cryptography/sha2/module.ae"
if ((aether_slice_len_int(data)) < 0) {
        {
            aether_panic_capture_stack();
            aether_panic(((const char*)&_ae_slit_187f6aab6e009466));
        }
    }
#line 407 "std/cryptography/sha2/module.ae"
int length = (aether_slice_len_int(data));
#line 408 "std/cryptography/sha2/module.ae"
sha2_Sha2Ctx* c = ((sha2_Sha2Ctx*)(ctx));
#line 409 "std/cryptography/sha2/module.ae"
if (length <= 0) {
        {
#line 410 "std/cryptography/sha2/module.ae"
            return;
        }
    }
#line 412 "std/cryptography/sha2/module.ae"
int bs = c->block_size;
#line 413 "std/cryptography/sha2/module.ae"
int i = 0;
    unsigned char b = 0;
while (i < length) {
        {
#line 415 "std/cryptography/sha2/module.ae"
b = (*(unsigned char*)aether_slice_view_at(data, (int64_t)(i), sizeof(unsigned char)));
#line 416 "std/cryptography/sha2/module.ae"
bytes_set(c->block, c->block_len, (b & 255));
#line 417 "std/cryptography/sha2/module.ae"
(c->block_len = (c->block_len + 1));
#line 418 "std/cryptography/sha2/module.ae"
if (c->block_len == bs) {
                {
#line 419 "std/cryptography/sha2/module.ae"
sha2_process_block(c);
#line 420 "std/cryptography/sha2/module.ae"
(c->block_len = 0);
                }
            }
#line 422 "std/cryptography/sha2/module.ae"
i = (i + 1);
        }
    }
#line 425 "std/cryptography/sha2/module.ae"
int64_t old_lo = c->count_lo;
#line 426 "std/cryptography/sha2/module.ae"
(c->count_lo = (c->count_lo + (int64_t)length));
#line 428 "std/cryptography/sha2/module.ae"
if (bits_ucmp64(c->count_lo, old_lo) < 0) {
        {
#line 429 "std/cryptography/sha2/module.ae"
(c->count_hi = (c->count_hi + (int64_t)1));
        }
    }
}

#line 437 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED void sha2_push_pad_byte(sha2_Sha2Ctx* c, int b) {
#line 438 "std/cryptography/sha2/module.ae"
bytes_set(c->block, c->block_len, (b & 255));
#line 439 "std/cryptography/sha2/module.ae"
(c->block_len = (c->block_len + 1));
#line 440 "std/cryptography/sha2/module.ae"
if (c->block_len == c->block_size) {
        {
#line 441 "std/cryptography/sha2/module.ae"
sha2_process_block(c);
#line 442 "std/cryptography/sha2/module.ae"
(c->block_len = 0);
        }
    }
}

#line 450 "std/cryptography/sha2/module.ae"
static AETHER_MAYBE_UNUSED void* sha2_finalize_to_bytes(sha2_Sha2Ctx* c) {
#line 456 "std/cryptography/sha2/module.ae"
int64_t bit_lo = ((int64_t)(((uint64_t)(c->count_lo)) << 3));
_AE_C11_ONLY(int64_t _ae_eo23;) 
#line 457 "std/cryptography/sha2/module.ae"
int64_t bit_hi = _AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo23) (((int64_t)(((uint64_t)(c->count_hi)) << 3))) _AE_SEQ_NEXT (_ae_eo23 | bits_lsr64(c->count_lo, 61)) _AE_SEQ_CLOSE;
#line 460 "std/cryptography/sha2/module.ae"
sha2_push_pad_byte(c, 0x80);
#line 464 "std/cryptography/sha2/module.ae"
int len_bytes = 8;
#line 465 "std/cryptography/sha2/module.ae"
if (c->is512 == 1) {
        {
#line 466 "std/cryptography/sha2/module.ae"
len_bytes = 16;
        }
    }
#line 468 "std/cryptography/sha2/module.ae"
int pad_target = (c->block_size - len_bytes);
while (c->block_len != pad_target) {
        {
#line 470 "std/cryptography/sha2/module.ae"
sha2_push_pad_byte(c, 0);
        }
    }
#line 475 "std/cryptography/sha2/module.ae"
if (c->is512 == 1) {
        {
#line 476 "std/cryptography/sha2/module.ae"
bytes_set_be64(c->block, pad_target, bit_hi);
#line 477 "std/cryptography/sha2/module.ae"
bytes_set_be64(c->block, (pad_target + 8), bit_lo);
        }
#line 478 "std/cryptography/sha2/module.ae"
    } else {
        {
#line 479 "std/cryptography/sha2/module.ae"
bytes_set_be64(c->block, pad_target, bit_lo);
        }
    }
#line 481 "std/cryptography/sha2/module.ae"
(c->block_len = c->block_size);
#line 482 "std/cryptography/sha2/module.ae"
sha2_process_block(c);
#line 483 "std/cryptography/sha2/module.ae"
(c->block_len = 0);
#line 486 "std/cryptography/sha2/module.ae"
void* out = bytes_new(c->digest_len);
#line 487 "std/cryptography/sha2/module.ae"
if (c->is512 == 1) {
        {
#line 488 "std/cryptography/sha2/module.ae"
sha2_emit_be64_words(c, out);
        }
#line 489 "std/cryptography/sha2/module.ae"
    } else {
        {
#line 490 "std/cryptography/sha2/module.ae"
sha2_emit_be32_words(c, out);
        }
    }
#line 493 "std/cryptography/sha2/module.ae"
    {
        void* _ae_builder_ret = out;
#line 493 "std/cryptography/sha2/module.ae"
#line 493 "std/cryptography/sha2/module.ae"
        return _ae_builder_ret;
    }
}

#line 496 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED void sha2_emit_be32_words(sha2_Sha2Ctx* c, void* out) {
#line 497 "std/cryptography/sha2/module.ae"
sha2_set_be32_masked(out, 0, c->h0);
#line 498 "std/cryptography/sha2/module.ae"
sha2_set_be32_masked(out, 4, c->h1);
#line 499 "std/cryptography/sha2/module.ae"
sha2_set_be32_masked(out, 8, c->h2);
#line 500 "std/cryptography/sha2/module.ae"
sha2_set_be32_masked(out, 12, c->h3);
#line 501 "std/cryptography/sha2/module.ae"
sha2_set_be32_masked(out, 16, c->h4);
#line 502 "std/cryptography/sha2/module.ae"
sha2_set_be32_masked(out, 20, c->h5);
#line 503 "std/cryptography/sha2/module.ae"
if (c->digest_len > 24) {
        {
#line 504 "std/cryptography/sha2/module.ae"
sha2_set_be32_masked(out, 24, c->h6);
        }
    }
#line 506 "std/cryptography/sha2/module.ae"
if (c->digest_len > 28) {
        {
#line 507 "std/cryptography/sha2/module.ae"
sha2_set_be32_masked(out, 28, c->h7);
        }
    }
}

#line 513 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED void sha2_set_be32_masked(void* out, int off, int64_t v) {
#line 514 "std/cryptography/sha2/module.ae"
bytes_set(out, off, (bits_lsr64(v, 24) & (int64_t)255));
#line 515 "std/cryptography/sha2/module.ae"
bytes_set(out, (off + 1), (bits_lsr64(v, 16) & (int64_t)255));
#line 516 "std/cryptography/sha2/module.ae"
bytes_set(out, (off + 2), (bits_lsr64(v, 8) & (int64_t)255));
#line 517 "std/cryptography/sha2/module.ae"
bytes_set(out, (off + 3), (v & (int64_t)255));
}

#line 520 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED void sha2_emit_be64_words(sha2_Sha2Ctx* c, void* out) {
#line 521 "std/cryptography/sha2/module.ae"
bytes_set_be64(out, 0, c->h0);
#line 522 "std/cryptography/sha2/module.ae"
bytes_set_be64(out, 8, c->h1);
#line 523 "std/cryptography/sha2/module.ae"
bytes_set_be64(out, 16, c->h2);
#line 524 "std/cryptography/sha2/module.ae"
bytes_set_be64(out, 24, c->h3);
#line 525 "std/cryptography/sha2/module.ae"
if (c->digest_len > 32) {
        {
#line 526 "std/cryptography/sha2/module.ae"
bytes_set_be64(out, 32, c->h4);
        }
    }
#line 528 "std/cryptography/sha2/module.ae"
if (c->digest_len > 40) {
        {
#line 529 "std/cryptography/sha2/module.ae"
bytes_set_be64(out, 40, c->h5);
        }
    }
#line 531 "std/cryptography/sha2/module.ae"
if (c->digest_len > 48) {
        {
#line 532 "std/cryptography/sha2/module.ae"
bytes_set_be64(out, 48, c->h6);
        }
    }
#line 534 "std/cryptography/sha2/module.ae"
if (c->digest_len > 56) {
        {
#line 535 "std/cryptography/sha2/module.ae"
bytes_set_be64(out, 56, c->h7);
        }
    }
}

#line 548 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED void* sha2_final_bytes(void* ctx) {
#line 549 "std/cryptography/sha2/module.ae"
sha2_Sha2Ctx* c = ((sha2_Sha2Ctx*)(ctx));
#line 550 "std/cryptography/sha2/module.ae"
void* out = sha2_finalize_to_bytes(c);
#line 552 "std/cryptography/sha2/module.ae"
bytes_set_length(out, c->digest_len);
#line 553 "std/cryptography/sha2/module.ae"
sha2_wipe_ctx_free(ctx);
#line 554 "std/cryptography/sha2/module.ae"
    {
        void* _ae_builder_ret = out;
#line 554 "std/cryptography/sha2/module.ae"
#line 554 "std/cryptography/sha2/module.ae"
        return _ae_builder_ret;
    }
}

#line 558 "std/cryptography/sha2/module.ae"
static AETHER_MAYBE_UNUSED const char* sha2_final_hex(void* ctx) {
    const char* s = NULL;
    aether_unwind_track_str_place((const void*)&s, NULL);
#line 559 "std/cryptography/sha2/module.ae"
sha2_Sha2Ctx* c = ((sha2_Sha2Ctx*)(ctx));
#line 560 "std/cryptography/sha2/module.ae"
void* out = sha2_finalize_to_bytes(c);
#line 561 "std/cryptography/sha2/module.ae"
int dl = c->digest_len;
#line 562 "std/cryptography/sha2/module.ae"
void* hexbuf = bytes_new((dl * 2));
#line 563 "std/cryptography/sha2/module.ae"
int i = 0;
    int b = 0;
    int hi = 0;
    int lo = 0;
    int c_hi = 0;
    int c_lo = 0;
while (i < dl) {
        {
#line 565 "std/cryptography/sha2/module.ae"
b = bytes_get(out, i);
#line 566 "std/cryptography/sha2/module.ae"
hi = ((b >> 4) & 15);
#line 567 "std/cryptography/sha2/module.ae"
lo = (b & 15);
#line 568 "std/cryptography/sha2/module.ae"
c_hi = (48 + hi);
#line 569 "std/cryptography/sha2/module.ae"
if (hi >= 10) {
                {
#line 570 "std/cryptography/sha2/module.ae"
c_hi = (87 + hi);
                }
            }
#line 572 "std/cryptography/sha2/module.ae"
c_lo = (48 + lo);
#line 573 "std/cryptography/sha2/module.ae"
if (lo >= 10) {
                {
#line 574 "std/cryptography/sha2/module.ae"
c_lo = (87 + lo);
                }
            }
#line 576 "std/cryptography/sha2/module.ae"
bytes_set(hexbuf, (i * 2), c_hi);
#line 577 "std/cryptography/sha2/module.ae"
bytes_set(hexbuf, ((i * 2) + 1), c_lo);
#line 578 "std/cryptography/sha2/module.ae"
i = (i + 1);
        }
    }
#line 580 "std/cryptography/sha2/module.ae"
bytes_wipe_free(out);
#line 581 "std/cryptography/sha2/module.ae"
{ const char* _ae_new = (const char*)(bytes_finish(hexbuf, (dl * 2))); const char* _ae_tmp_old = s; s = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 582 "std/cryptography/sha2/module.ae"
sha2_wipe_ctx_free(ctx);
const char* _ae_mv7; 
#line 583 "std/cryptography/sha2/module.ae"
    {
        const char* _ae_builder_ret = (_ae_mv7 = s, s = NULL, _ae_mv7);
#line 583 "std/cryptography/sha2/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&s); aether_heap_str_free(s); s = NULL;
#line 583 "std/cryptography/sha2/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&s); aether_heap_str_free(s); s = NULL;
}

#line 586 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED void sha2_free_internals(sha2_Sha2Ctx* c) {
#line 587 "std/cryptography/sha2/module.ae"
if (c->block != NULL) {
        {
#line 588 "std/cryptography/sha2/module.ae"
bytes_wipe_free(c->block);
#line 589 "std/cryptography/sha2/module.ae"
(c->block = NULL);
        }
    }
}

#line 598 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED void sha2_wipe_ctx_free(void* ctx) {
#line 599 "std/cryptography/sha2/module.ae"
sha2_Sha2Ctx* c = ((sha2_Sha2Ctx*)(ctx));
#line 600 "std/cryptography/sha2/module.ae"
sha2_free_internals(c);
#line 601 "std/cryptography/sha2/module.ae"
mem_wipe(ctx, ((int)sizeof(struct sha2_Sha2Ctx)));
#line 602 "std/cryptography/sha2/module.ae"
free((void*)ctx);
}

#line 619 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED const char* sha2_sha256_hex(AetherSlice data) {
    const char* err = NULL;
    aether_unwind_track_str_place((const void*)&err, NULL);
#line 620 "std/cryptography/sha2/module.ae"
if ((aether_slice_len_int(data)) < 0) {
        {
            aether_panic_capture_stack();
            aether_panic(((const char*)&_ae_slit_4d225d2f7a929f7a));
        }
    }
#line 621 "std/cryptography/sha2/module.ae"
    _tuple_ptr_string _ae_tup6 = sha2_new(((const char*)&_ae_slit_31c5f470214e1c5a));
    void* ctx = _ae_tup6._0;
    { const char* _ae_tmp_old = err; err = _ae_tup6._1; aether_heap_str_free(_ae_tmp_old); }
#line 622 "std/cryptography/sha2/module.ae"
if (!string_equals(err, ((const char*)&_ae_slit_cbf29ce484222325))) {
        {
#line 623 "std/cryptography/sha2/module.ae"
            {
                const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 623 "std/cryptography/sha2/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 623 "std/cryptography/sha2/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 625 "std/cryptography/sha2/module.ae"
sha2_update(ctx, data);
#line 626 "std/cryptography/sha2/module.ae"
    {
        const char* _ae_builder_ret = (const char*)(sha2_final_hex(ctx));
#line 626 "std/cryptography/sha2/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 626 "std/cryptography/sha2/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
}

#line 628 "std/cryptography/sha2/module.ae"
static inline AETHER_MAYBE_UNUSED void* sha2_sha256_bytes(AetherSlice data) {
    const char* err = NULL;
    aether_unwind_track_str_place((const void*)&err, NULL);
#line 629 "std/cryptography/sha2/module.ae"
if ((aether_slice_len_int(data)) < 0) {
        {
            aether_panic_capture_stack();
            aether_panic(((const char*)&_ae_slit_0075df0517258664));
        }
    }
#line 630 "std/cryptography/sha2/module.ae"
    _tuple_ptr_string _ae_tup7 = sha2_new(((const char*)&_ae_slit_31c5f470214e1c5a));
    void* ctx = _ae_tup7._0;
    { const char* _ae_tmp_old = err; err = _ae_tup7._1; aether_heap_str_free(_ae_tmp_old); }
#line 631 "std/cryptography/sha2/module.ae"
if (!string_equals(err, ((const char*)&_ae_slit_cbf29ce484222325))) {
        {
#line 632 "std/cryptography/sha2/module.ae"
            {
                void* _ae_builder_ret = NULL;
#line 632 "std/cryptography/sha2/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 632 "std/cryptography/sha2/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 634 "std/cryptography/sha2/module.ae"
sha2_update(ctx, data);
#line 635 "std/cryptography/sha2/module.ae"
    {
        void* _ae_builder_ret = sha2_final_bytes(ctx);
#line 635 "std/cryptography/sha2/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 635 "std/cryptography/sha2/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
}

#line 115 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_fe_zero(ecc_Fe* a) {
#line 116 "std/cryptography/ecc/module.ae"
int i = 0;
while (i < ae_const_ecc_NMAX) {
        {
#line 118 "std/cryptography/ecc/module.ae"
(a->v[i] = 0);
#line 119 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
}

#line 123 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_fe_copy(ecc_Fe* r, ecc_Fe* a) {
#line 124 "std/cryptography/ecc/module.ae"
int i = 0;
while (i < ae_const_ecc_NMAX) {
        {
#line 126 "std/cryptography/ecc/module.ae"
(r->v[i] = a->v[i]);
#line 127 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
}

#line 131 "std/cryptography/ecc/module.ae"
static inline AETHER_MAYBE_UNUSED int ecc_hexv(int c) {
#line 132 "std/cryptography/ecc/module.ae"
if ((c >= 48) && (c <= 57)) {
        {
            {
                int _ae_builder_ret = (c - 48);
#line 132 "std/cryptography/ecc/module.ae"
#line 132 "std/cryptography/ecc/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 133 "std/cryptography/ecc/module.ae"
if ((c >= 97) && (c <= 102)) {
        {
            {
                int _ae_builder_ret = (c - 87);
#line 133 "std/cryptography/ecc/module.ae"
#line 133 "std/cryptography/ecc/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 134 "std/cryptography/ecc/module.ae"
if ((c >= 65) && (c <= 70)) {
        {
            {
                int _ae_builder_ret = (c - 55);
#line 134 "std/cryptography/ecc/module.ae"
#line 134 "std/cryptography/ecc/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 135 "std/cryptography/ecc/module.ae"
    {
        int _ae_builder_ret = 0;
#line 135 "std/cryptography/ecc/module.ae"
#line 135 "std/cryptography/ecc/module.ae"
        return _ae_builder_ret;
    }
}

#line 139 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_fe_from_hex(ecc_Fe* r, const char* h) {
#line 140 "std/cryptography/ecc/module.ae"
ecc_fe_zero(r);
#line 141 "std/cryptography/ecc/module.ae"
int len = strlen(aether_string_data(h));
#line 142 "std/cryptography/ecc/module.ae"
int d = 0;
    int c = 0;
    int limb = 0;
while (d < len) {
        {
#line 144 "std/cryptography/ecc/module.ae"
c = ecc_hexv(string_char_at_n(h, len, (len - 1 - d)));
#line 145 "std/cryptography/ecc/module.ae"
limb = (d / 8);
#line 146 "std/cryptography/ecc/module.ae"
if (limb < ae_const_ecc_NMAX) {
                {
#line 147 "std/cryptography/ecc/module.ae"
(r->v[aether_array_index((int64_t)(limb), 18, "std/cryptography/ecc/module.ae", 147)] = (r->v[aether_array_index((int64_t)(limb), 18, "std/cryptography/ecc/module.ae", 147)] | (((uint32_t)(((uint32_t)(c)))) << (((d % 8 * 4)) & 31))));
                }
            }
#line 149 "std/cryptography/ecc/module.ae"
d = (d + 1);
        }
    }
}

#line 168 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_fe_from_le(ecc_Fe* r, void* buf, int off, int len) {
#line 169 "std/cryptography/ecc/module.ae"
ecc_fe_zero(r);
#line 170 "std/cryptography/ecc/module.ae"
int i = 0;
    int limb = 0;
    uint32_t bv = 0;
while (i < len) {
        {
#line 172 "std/cryptography/ecc/module.ae"
limb = (i / 4);
#line 173 "std/cryptography/ecc/module.ae"
if (limb < ae_const_ecc_NMAX) {
                {
#line 174 "std/cryptography/ecc/module.ae"
bv = ((uint32_t)((bytes_get(buf, (off + i)) & 255)));
#line 175 "std/cryptography/ecc/module.ae"
(r->v[aether_array_index((int64_t)(limb), 18, "std/cryptography/ecc/module.ae", 175)] = (r->v[aether_array_index((int64_t)(limb), 18, "std/cryptography/ecc/module.ae", 175)] | (((uint32_t)(bv)) << (((i % 4 * 8)) & 31))));
                }
            }
#line 177 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
}

#line 197 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_fe_to_le(ecc_Fe* a, void* out, int off, int len) {
#line 198 "std/cryptography/ecc/module.ae"
int i = (len - 1);
    int limb = 0;
    int bv = 0;
while (i >= 0) {
        {
#line 200 "std/cryptography/ecc/module.ae"
limb = (i / 4);
#line 201 "std/cryptography/ecc/module.ae"
bv = 0;
#line 202 "std/cryptography/ecc/module.ae"
if (limb < ae_const_ecc_NMAX) {
                {
#line 203 "std/cryptography/ecc/module.ae"
bv = ((int)(((((uint32_t)(a->v[aether_array_index((int64_t)(limb), 18, "std/cryptography/ecc/module.ae", 203)])) >> (((i % 4 * 8)) & 31)) & 255)));
                }
            }
#line 205 "std/cryptography/ecc/module.ae"
bytes_set(out, (off + i), bv);
#line 206 "std/cryptography/ecc/module.ae"
i = (i - 1);
        }
    }
}

#line 211 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_fe_shr(ecc_Fe* a, int s) {
#line 212 "std/cryptography/ecc/module.ae"
if (s == 0) {
        {
#line 213 "std/cryptography/ecc/module.ae"
            return;
        }
    }
#line 215 "std/cryptography/ecc/module.ae"
int i = 0;
while (i < (ae_const_ecc_NMAX - 1)) {
        {
#line 217 "std/cryptography/ecc/module.ae"
(a->v[i] = ((((uint32_t)(a->v[i])) >> ((s) & 31)) | (((uint32_t)(a->v[(i + 1)])) << (((32 - s)) & 31))));
#line 218 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
#line 220 "std/cryptography/ecc/module.ae"
(a->v[(ae_const_ecc_NMAX - 1)] = (((uint32_t)(a->v[(ae_const_ecc_NMAX - 1)])) >> ((s) & 31)));
}

#line 226 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_field_init(ecc_Field* F, const char* hex) {
#line 227 "std/cryptography/ecc/module.ae"
ecc_fe_from_hex((&(F->m)), hex);
#line 228 "std/cryptography/ecc/module.ae"
int n = ae_const_ecc_NMAX;
while ((n > 1) && (F->m.v[aether_array_index((int64_t)((n - 1)), 18, "std/cryptography/ecc/module.ae", 229)] == 0)) {
        {
#line 230 "std/cryptography/ecc/module.ae"
n = (n - 1);
        }
    }
#line 232 "std/cryptography/ecc/module.ae"
(F->n = n);
#line 233 "std/cryptography/ecc/module.ae"
uint32_t top = F->m.v[aether_array_index((int64_t)((n - 1)), 18, "std/cryptography/ecc/module.ae", 233)];
#line 234 "std/cryptography/ecc/module.ae"
int tb = 0;
while (top != 0) {
        {
#line 236 "std/cryptography/ecc/module.ae"
tb = (tb + 1);
#line 237 "std/cryptography/ecc/module.ae"
top = (top >> 1);
        }
    }
#line 239 "std/cryptography/ecc/module.ae"
(F->bits = ((32 * (n - 1)) + tb));
#line 241 "std/cryptography/ecc/module.ae"
uint32_t m0 = F->m.v[0];
#line 242 "std/cryptography/ecc/module.ae"
uint32_t x = m0;
#line 243 "std/cryptography/ecc/module.ae"
int it = 0;
while (it < 5) {
        {
#line 245 "std/cryptography/ecc/module.ae"
x = (x * (2 - (m0 * x)));
#line 246 "std/cryptography/ecc/module.ae"
it = (it + 1);
        }
    }
#line 248 "std/cryptography/ecc/module.ae"
(F->m0inv = (0 - x));
#line 250 "std/cryptography/ecc/module.ae"
ecc_fe_zero((&(F->one)));
#line 251 "std/cryptography/ecc/module.ae"
(F->one.v[0] = 1);
#line 252 "std/cryptography/ecc/module.ae"
int k = 0;
while (k < (32 * n)) {
        {
#line 254 "std/cryptography/ecc/module.ae"
ecc_fe_add(F, (&(F->one)), (&(F->one)), (&(F->one)));
#line 255 "std/cryptography/ecc/module.ae"
k = (k + 1);
        }
    }
#line 257 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(F->r2)), (&(F->one)));
#line 258 "std/cryptography/ecc/module.ae"
k = 0;
while (k < (32 * n)) {
        {
#line 260 "std/cryptography/ecc/module.ae"
ecc_fe_add(F, (&(F->r2)), (&(F->r2)), (&(F->r2)));
#line 261 "std/cryptography/ecc/module.ae"
k = (k + 1);
        }
    }
#line 264 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(F->pm2)), (&(F->m)));
#line 265 "std/cryptography/ecc/module.ae"
uint64_t bw = 2;
#line 266 "std/cryptography/ecc/module.ae"
int i = 0;
    uint64_t d = 0;
while (i < n) {
        {
#line 268 "std/cryptography/ecc/module.ae"
d = (((uint64_t)(F->pm2.v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 268)])) - bw);
#line 269 "std/cryptography/ecc/module.ae"
(F->pm2.v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 269)] = ((uint32_t)(d)));
#line 270 "std/cryptography/ecc/module.ae"
bw = (d >> (uint64_t)63);
#line 271 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
}

#line 278 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_fe_add(ecc_Field* F, ecc_Fe* r, ecc_Fe* a, ecc_Fe* b) {
#line 279 "std/cryptography/ecc/module.ae"
uint32_t t[18] = {0};
    (void)t;
#line 280 "std/cryptography/ecc/module.ae"
int n = F->n;
#line 281 "std/cryptography/ecc/module.ae"
uint64_t c = 0;
#line 282 "std/cryptography/ecc/module.ae"
int i = 0;
    uint64_t s = 0;
while (i < n) {
        {
#line 284 "std/cryptography/ecc/module.ae"
s = (((uint64_t)(a->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 284)])) + ((uint64_t)(b->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 284)])) + c);
#line 285 "std/cryptography/ecc/module.ae"
(t[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 285)] = ((uint32_t)(s)));
#line 286 "std/cryptography/ecc/module.ae"
c = (s >> (uint64_t)32);
#line 287 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
#line 289 "std/cryptography/ecc/module.ae"
uint64_t bw = 0;
#line 290 "std/cryptography/ecc/module.ae"
i = 0;
    uint64_t d = 0;
while (i < n) {
        {
#line 292 "std/cryptography/ecc/module.ae"
d = (((uint64_t)(t[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 292)])) - ((uint64_t)(F->m.v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 292)])) - bw);
#line 293 "std/cryptography/ecc/module.ae"
(r->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 293)] = ((uint32_t)(d)));
#line 294 "std/cryptography/ecc/module.ae"
bw = (d >> (uint64_t)63);
#line 295 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
#line 299 "std/cryptography/ecc/module.ae"
uint32_t mask = (0 - ((uint32_t)((((uint64_t)1 - c) & bw))));
#line 300 "std/cryptography/ecc/module.ae"
i = 0;
while (i < n) {
        {
#line 302 "std/cryptography/ecc/module.ae"
(r->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 302)] = (r->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 302)] ^ (mask & (r->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 302)] ^ t[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 302)]))));
#line 303 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
}

#line 308 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_fe_sub(ecc_Field* F, ecc_Fe* r, ecc_Fe* a, ecc_Fe* b) {
#line 309 "std/cryptography/ecc/module.ae"
uint32_t t[18] = {0};
    (void)t;
#line 310 "std/cryptography/ecc/module.ae"
int n = F->n;
#line 311 "std/cryptography/ecc/module.ae"
uint64_t bw = 0;
#line 312 "std/cryptography/ecc/module.ae"
int i = 0;
    uint64_t d = 0;
while (i < n) {
        {
#line 314 "std/cryptography/ecc/module.ae"
d = (((uint64_t)(a->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 314)])) - ((uint64_t)(b->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 314)])) - bw);
#line 315 "std/cryptography/ecc/module.ae"
(t[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 315)] = ((uint32_t)(d)));
#line 316 "std/cryptography/ecc/module.ae"
bw = (d >> (uint64_t)63);
#line 317 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
#line 319 "std/cryptography/ecc/module.ae"
uint32_t mask = (0 - ((uint32_t)(bw)));
#line 320 "std/cryptography/ecc/module.ae"
uint64_t c = 0;
#line 321 "std/cryptography/ecc/module.ae"
i = 0;
    uint64_t s = 0;
while (i < n) {
        {
#line 323 "std/cryptography/ecc/module.ae"
s = (((uint64_t)(t[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 323)])) + ((uint64_t)((F->m.v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 323)] & mask))) + c);
#line 324 "std/cryptography/ecc/module.ae"
(r->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 324)] = ((uint32_t)(s)));
#line 325 "std/cryptography/ecc/module.ae"
c = (s >> (uint64_t)32);
#line 326 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
}

#line 331 "std/cryptography/ecc/module.ae"
static inline AETHER_MAYBE_UNUSED void ecc_fe_neg(ecc_Field* F, ecc_Fe* r, ecc_Fe* a) {
#line 332 "std/cryptography/ecc/module.ae"
ecc_Fe z = (ecc_Fe){_AE_ZERO_INIT};
#line 333 "std/cryptography/ecc/module.ae"
ecc_fe_zero((&(z)));
#line 334 "std/cryptography/ecc/module.ae"
ecc_fe_sub(F, r, (&(z)), a);
}

#line 338 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_fe_mul(ecc_Field* F, ecc_Fe* r, ecc_Fe* a, ecc_Fe* b) {
#line 339 "std/cryptography/ecc/module.ae"
uint32_t t[20] = {0};
    (void)t;
#line 340 "std/cryptography/ecc/module.ae"
int n = F->n;
#line 341 "std/cryptography/ecc/module.ae"
int i = 0;
while (i < (n + 2)) {
        {
#line 343 "std/cryptography/ecc/module.ae"
(t[aether_array_index((int64_t)(i), 20, "std/cryptography/ecc/module.ae", 343)] = 0);
#line 344 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
#line 346 "std/cryptography/ecc/module.ae"
uint32_t m0inv = F->m0inv;
#line 347 "std/cryptography/ecc/module.ae"
i = 0;
    uint64_t bi = 0;
    uint64_t c = 0;
    int j = 0;
    uint64_t s = 0;
    uint64_t s2 = 0;
    uint64_t mm = 0;
    uint64_t s3 = 0;
    uint64_t s4 = 0;
    uint64_t s5 = 0;
while (i < n) {
        {
#line 349 "std/cryptography/ecc/module.ae"
bi = ((uint64_t)(b->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 349)]));
#line 350 "std/cryptography/ecc/module.ae"
c = 0;
#line 351 "std/cryptography/ecc/module.ae"
j = 0;
while (j < n) {
                {
#line 353 "std/cryptography/ecc/module.ae"
s = (((uint64_t)(t[aether_array_index((int64_t)(j), 20, "std/cryptography/ecc/module.ae", 353)])) + (((uint64_t)(a->v[aether_array_index((int64_t)(j), 18, "std/cryptography/ecc/module.ae", 353)])) * bi) + c);
#line 354 "std/cryptography/ecc/module.ae"
(t[aether_array_index((int64_t)(j), 20, "std/cryptography/ecc/module.ae", 354)] = ((uint32_t)(s)));
#line 355 "std/cryptography/ecc/module.ae"
c = (s >> (uint64_t)32);
#line 356 "std/cryptography/ecc/module.ae"
j = (j + 1);
                }
            }
#line 358 "std/cryptography/ecc/module.ae"
s2 = (((uint64_t)(t[aether_array_index((int64_t)(n), 20, "std/cryptography/ecc/module.ae", 358)])) + c);
#line 359 "std/cryptography/ecc/module.ae"
(t[aether_array_index((int64_t)(n), 20, "std/cryptography/ecc/module.ae", 359)] = ((uint32_t)(s2)));
#line 360 "std/cryptography/ecc/module.ae"
(t[aether_array_index((int64_t)((n + 1)), 20, "std/cryptography/ecc/module.ae", 360)] = ((uint32_t)((s2 >> (uint64_t)32))));
#line 361 "std/cryptography/ecc/module.ae"
mm = ((uint64_t)(((uint32_t)((t[0] * m0inv)))));
#line 362 "std/cryptography/ecc/module.ae"
s3 = (((uint64_t)(t[0])) + (mm * ((uint64_t)(F->m.v[0]))));
#line 363 "std/cryptography/ecc/module.ae"
c = (s3 >> (uint64_t)32);
#line 364 "std/cryptography/ecc/module.ae"
j = 1;
while (j < n) {
                {
#line 366 "std/cryptography/ecc/module.ae"
s4 = (((uint64_t)(t[aether_array_index((int64_t)(j), 20, "std/cryptography/ecc/module.ae", 366)])) + (mm * ((uint64_t)(F->m.v[aether_array_index((int64_t)(j), 18, "std/cryptography/ecc/module.ae", 366)]))) + c);
#line 367 "std/cryptography/ecc/module.ae"
(t[aether_array_index((int64_t)((j - 1)), 20, "std/cryptography/ecc/module.ae", 367)] = ((uint32_t)(s4)));
#line 368 "std/cryptography/ecc/module.ae"
c = (s4 >> (uint64_t)32);
#line 369 "std/cryptography/ecc/module.ae"
j = (j + 1);
                }
            }
#line 371 "std/cryptography/ecc/module.ae"
s5 = (((uint64_t)(t[aether_array_index((int64_t)(n), 20, "std/cryptography/ecc/module.ae", 371)])) + c);
#line 372 "std/cryptography/ecc/module.ae"
(t[aether_array_index((int64_t)((n - 1)), 20, "std/cryptography/ecc/module.ae", 372)] = ((uint32_t)(s5)));
#line 373 "std/cryptography/ecc/module.ae"
(t[aether_array_index((int64_t)(n), 20, "std/cryptography/ecc/module.ae", 373)] = (t[aether_array_index((int64_t)((n + 1)), 20, "std/cryptography/ecc/module.ae", 373)] + ((uint32_t)((s5 >> (uint64_t)32)))));
#line 374 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
#line 377 "std/cryptography/ecc/module.ae"
uint64_t bw = 0;
#line 378 "std/cryptography/ecc/module.ae"
i = 0;
    uint64_t d = 0;
while (i < n) {
        {
#line 380 "std/cryptography/ecc/module.ae"
d = (((uint64_t)(t[aether_array_index((int64_t)(i), 20, "std/cryptography/ecc/module.ae", 380)])) - ((uint64_t)(F->m.v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 380)])) - bw);
#line 381 "std/cryptography/ecc/module.ae"
(r->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 381)] = ((uint32_t)(d)));
#line 382 "std/cryptography/ecc/module.ae"
bw = (d >> (uint64_t)63);
#line 383 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
#line 385 "std/cryptography/ecc/module.ae"
uint32_t keep = (((uint32_t)(bw)) & ((uint32_t)(((((uint64_t)(t[aether_array_index((int64_t)(n), 20, "std/cryptography/ecc/module.ae", 385)])) - (uint64_t)1) >> (uint64_t)63))));
#line 386 "std/cryptography/ecc/module.ae"
uint32_t mask = (0 - keep);
#line 387 "std/cryptography/ecc/module.ae"
i = 0;
while (i < n) {
        {
#line 389 "std/cryptography/ecc/module.ae"
(r->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 389)] = (r->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 389)] ^ (mask & (r->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 389)] ^ t[aether_array_index((int64_t)(i), 20, "std/cryptography/ecc/module.ae", 389)]))));
#line 390 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
}

#line 394 "std/cryptography/ecc/module.ae"
static inline AETHER_MAYBE_UNUSED void ecc_fe_sqr(ecc_Field* F, ecc_Fe* r, ecc_Fe* a) {
#line 395 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, r, a, a);
}

#line 400 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_fe_pow(ecc_Field* F, ecc_Fe* r, ecc_Fe* a, ecc_Fe* e, int ebits) {
#line 401 "std/cryptography/ecc/module.ae"
ecc_Fe base = (ecc_Fe){_AE_ZERO_INIT};
#line 402 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(base)), a);
#line 403 "std/cryptography/ecc/module.ae"
ecc_Fe acc = (ecc_Fe){_AE_ZERO_INIT};
#line 404 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(acc)), (&(F->one)));
#line 405 "std/cryptography/ecc/module.ae"
int i = (ebits - 1);
while (i >= 0) {
        {
#line 407 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(acc)), (&(acc)), (&(acc)));
#line 408 "std/cryptography/ecc/module.ae"
if (((((uint32_t)(e->v[aether_array_index((int64_t)((i / 32)), 18, "std/cryptography/ecc/module.ae", 408)])) >> (((i % 32)) & 31)) & 1) == 1) {
                {
#line 409 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(acc)), (&(acc)), (&(base)));
                }
            }
#line 411 "std/cryptography/ecc/module.ae"
i = (i - 1);
        }
    }
#line 413 "std/cryptography/ecc/module.ae"
ecc_fe_copy(r, (&(acc)));
}

#line 417 "std/cryptography/ecc/module.ae"
static inline AETHER_MAYBE_UNUSED void ecc_fe_inv(ecc_Field* F, ecc_Fe* r, ecc_Fe* a) {
#line 418 "std/cryptography/ecc/module.ae"
ecc_fe_pow(F, r, a, (&(F->pm2)), F->bits);
}

#line 427 "std/cryptography/ecc/module.ae"
static inline AETHER_MAYBE_UNUSED void ecc_fe_from_int(ecc_Field* F, ecc_Fe* r, int v) {
#line 428 "std/cryptography/ecc/module.ae"
ecc_Fe t = (ecc_Fe){_AE_ZERO_INIT};
#line 429 "std/cryptography/ecc/module.ae"
ecc_fe_zero((&(t)));
#line 430 "std/cryptography/ecc/module.ae"
(t.v[0] = ((uint32_t)(v)));
#line 431 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, r, (&(t)), (&(F->r2)));
}

#line 435 "std/cryptography/ecc/module.ae"
static inline AETHER_MAYBE_UNUSED void ecc_fe_to_mont(ecc_Field* F, ecc_Fe* r, ecc_Fe* a) {
#line 436 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, r, a, (&(F->r2)));
}

#line 440 "std/cryptography/ecc/module.ae"
static inline AETHER_MAYBE_UNUSED void ecc_fe_from_mont(ecc_Field* F, ecc_Fe* r, ecc_Fe* a) {
#line 441 "std/cryptography/ecc/module.ae"
ecc_Fe t = (ecc_Fe){_AE_ZERO_INIT};
#line 442 "std/cryptography/ecc/module.ae"
ecc_fe_zero((&(t)));
#line 443 "std/cryptography/ecc/module.ae"
(t.v[0] = 1);
#line 444 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, r, a, (&(t)));
}

#line 448 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_fe_cmov(ecc_Field* F, ecc_Fe* r, ecc_Fe* a, uint32_t mask) {
#line 449 "std/cryptography/ecc/module.ae"
int i = 0;
while (i < F->n) {
        {
#line 451 "std/cryptography/ecc/module.ae"
(r->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 451)] = (r->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 451)] ^ (mask & (r->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 451)] ^ a->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 451)]))));
#line 452 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
}

#line 469 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED int ecc_fe_is_zero(ecc_Field* F, ecc_Fe* a) {
#line 470 "std/cryptography/ecc/module.ae"
uint32_t acc = 0;
#line 471 "std/cryptography/ecc/module.ae"
int i = 0;
while (i < F->n) {
        {
#line 473 "std/cryptography/ecc/module.ae"
acc = (acc | a->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 473)]);
#line 474 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
#line 476 "std/cryptography/ecc/module.ae"
    {
        int _ae_builder_ret = ((int)(((((acc | (0 - acc)) >> 31) ^ 1) & 1)));
#line 476 "std/cryptography/ecc/module.ae"
#line 476 "std/cryptography/ecc/module.ae"
        return _ae_builder_ret;
    }
}

#line 480 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED int ecc_fe_eq(ecc_Field* F, ecc_Fe* a, ecc_Fe* b) {
#line 481 "std/cryptography/ecc/module.ae"
uint32_t acc = 0;
#line 482 "std/cryptography/ecc/module.ae"
int i = 0;
while (i < F->n) {
        {
#line 484 "std/cryptography/ecc/module.ae"
acc = (acc | (a->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 484)] ^ b->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 484)]));
#line 485 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
#line 487 "std/cryptography/ecc/module.ae"
    {
        int _ae_builder_ret = ((int)(((((acc | (0 - acc)) >> 31) ^ 1) & 1)));
#line 487 "std/cryptography/ecc/module.ae"
#line 487 "std/cryptography/ecc/module.ae"
        return _ae_builder_ret;
    }
}

#line 491 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED int ecc_fe_lt(ecc_Field* F, ecc_Fe* a, ecc_Fe* b) {
#line 492 "std/cryptography/ecc/module.ae"
uint64_t bw = 0;
#line 493 "std/cryptography/ecc/module.ae"
int i = 0;
    uint64_t d = 0;
while (i < F->n) {
        {
#line 495 "std/cryptography/ecc/module.ae"
d = (((uint64_t)(a->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 495)])) - ((uint64_t)(b->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 495)])) - bw);
#line 496 "std/cryptography/ecc/module.ae"
bw = (d >> (uint64_t)63);
#line 497 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
#line 499 "std/cryptography/ecc/module.ae"
    {
        int _ae_builder_ret = ((int)(bw));
#line 499 "std/cryptography/ecc/module.ae"
#line 499 "std/cryptography/ecc/module.ae"
        return _ae_builder_ret;
    }
}

#line 523 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_fe_dbl_bit(ecc_Field* F, ecc_Fe* a, uint32_t bit) {
#line 524 "std/cryptography/ecc/module.ae"
uint32_t t[18] = {0};
    (void)t;
#line 525 "std/cryptography/ecc/module.ae"
int n = F->n;
#line 526 "std/cryptography/ecc/module.ae"
uint32_t cin = bit;
#line 527 "std/cryptography/ecc/module.ae"
int i = 0;
    uint32_t w = 0;
while (i < n) {
        {
#line 529 "std/cryptography/ecc/module.ae"
w = a->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 529)];
#line 530 "std/cryptography/ecc/module.ae"
(t[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 530)] = ((((uint32_t)(w)) << 1) | cin));
#line 531 "std/cryptography/ecc/module.ae"
cin = (w >> 31);
#line 532 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
#line 534 "std/cryptography/ecc/module.ae"
uint64_t bw = 0;
#line 535 "std/cryptography/ecc/module.ae"
i = 0;
    uint64_t d = 0;
while (i < n) {
        {
#line 537 "std/cryptography/ecc/module.ae"
d = (((uint64_t)(t[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 537)])) - ((uint64_t)(F->m.v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 537)])) - bw);
#line 538 "std/cryptography/ecc/module.ae"
(a->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 538)] = ((uint32_t)(d)));
#line 539 "std/cryptography/ecc/module.ae"
bw = (d >> (uint64_t)63);
#line 540 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
#line 542 "std/cryptography/ecc/module.ae"
uint32_t mask = (0 - (((uint32_t)((1 - cin))) & ((uint32_t)(bw))));
#line 543 "std/cryptography/ecc/module.ae"
i = 0;
while (i < n) {
        {
#line 545 "std/cryptography/ecc/module.ae"
(a->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 545)] = (a->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 545)] ^ (mask & (a->v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 545)] ^ t[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 545)]))));
#line 546 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
}

#line 567 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_fe_reduce_le(ecc_Field* F, ecc_Fe* r, void* buf, int off, int len) {
#line 568 "std/cryptography/ecc/module.ae"
ecc_fe_zero(r);
#line 569 "std/cryptography/ecc/module.ae"
int i = (len - 1);
    uint32_t bv = 0;
    int j = 0;
while (i >= 0) {
        {
#line 571 "std/cryptography/ecc/module.ae"
bv = ((uint32_t)((bytes_get(buf, (off + i)) & 255)));
#line 572 "std/cryptography/ecc/module.ae"
j = 7;
while (j >= 0) {
                {
#line 574 "std/cryptography/ecc/module.ae"
ecc_fe_dbl_bit(F, r, ((((uint32_t)(bv)) >> ((j) & 31)) & 1));
#line 575 "std/cryptography/ecc/module.ae"
j = (j - 1);
                }
            }
#line 577 "std/cryptography/ecc/module.ae"
i = (i - 1);
        }
    }
}

#line 603 "std/cryptography/ecc/module.ae"
static inline AETHER_MAYBE_UNUSED void ecc_set_mont_hex(ecc_Field* F, ecc_Fe* r, const char* h) {
#line 604 "std/cryptography/ecc/module.ae"
ecc_Fe t = (ecc_Fe){_AE_ZERO_INIT};
#line 605 "std/cryptography/ecc/module.ae"
ecc_fe_from_hex((&(t)), h);
#line 606 "std/cryptography/ecc/module.ae"
ecc_fe_to_mont(F, r, (&(t)));
}

#line 658 "std/cryptography/ecc/module.ae"
static inline AETHER_MAYBE_UNUSED void ecc_pt_copy(ecc_Pt* r, ecc_Pt* a) {
#line 659 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(r->x)), (&(a->x)));
#line 660 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(r->y)), (&(a->y)));
#line 661 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(r->z)), (&(a->z)));
}

#line 1047 "std/cryptography/ecc/module.ae"
static inline AETHER_MAYBE_UNUSED void ecc_wipe_free(void* b) {
#line 1048 "std/cryptography/ecc/module.ae"
bytes_wipe_free(b);
}

#line 1438 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_exp_from_p(ecc_Field* F, ecc_Fe* e, int add, int sh) {
#line 1439 "std/cryptography/ecc/module.ae"
ecc_fe_copy(e, (&(F->m)));
#line 1440 "std/cryptography/ecc/module.ae"
uint64_t c = ((uint64_t)(add));
#line 1441 "std/cryptography/ecc/module.ae"
int i = 0;
    uint64_t s = 0;
while (i < ae_const_ecc_NMAX) {
        {
#line 1443 "std/cryptography/ecc/module.ae"
s = (((uint64_t)(e->v[i])) + c);
#line 1444 "std/cryptography/ecc/module.ae"
(e->v[i] = ((uint32_t)(s)));
#line 1445 "std/cryptography/ecc/module.ae"
c = (s >> (uint64_t)32);
#line 1446 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
#line 1448 "std/cryptography/ecc/module.ae"
ecc_fe_shr(e, sh);
}

#line 1451 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED int ecc_ed_init(ecc_EdCurve* c, int id) {
#line 1452 "std/cryptography/ecc/module.ae"
if (id == ae_const_ecc_ED25519) {
        {
#line 1453 "std/cryptography/ecc/module.ae"
ecc_field_init((&(c->p)), ((const char*)&_ae_slit_d9112224b16f2e59));
#line 1454 "std/cryptography/ecc/module.ae"
ecc_field_init((&(c->q)), ((const char*)&_ae_slit_0a96148d21b5e528));
#line 1455 "std/cryptography/ecc/module.ae"
(c->nb = 32);
#line 1456 "std/cryptography/ecc/module.ae"
(c->a_neg = 1);
#line 1457 "std/cryptography/ecc/module.ae"
ecc_set_mont_hex((&(c->p)), (&(c->d)), ((const char*)&_ae_slit_949260d96da6276d));
#line 1458 "std/cryptography/ecc/module.ae"
ecc_set_mont_hex((&(c->p)), (&(c->gx)), ((const char*)&_ae_slit_2fdd26222271b68a));
#line 1459 "std/cryptography/ecc/module.ae"
ecc_set_mont_hex((&(c->p)), (&(c->gy)), ((const char*)&_ae_slit_0f0664cda479ffa0));
#line 1460 "std/cryptography/ecc/module.ae"
ecc_exp_from_p((&(c->p)), (&(c->sqrt_e)), 3, 3);
#line 1462 "std/cryptography/ecc/module.ae"
ecc_Fe e = (ecc_Fe){_AE_ZERO_INIT};
#line 1463 "std/cryptography/ecc/module.ae"
ecc_exp_from_p((&(c->p)), (&(e)), 0, 2);
#line 1464 "std/cryptography/ecc/module.ae"
ecc_Fe two = (ecc_Fe){_AE_ZERO_INIT};
#line 1465 "std/cryptography/ecc/module.ae"
ecc_fe_from_int((&(c->p)), (&(two)), 2);
#line 1466 "std/cryptography/ecc/module.ae"
ecc_fe_pow((&(c->p)), (&(c->sqrt_m1)), (&(two)), (&(e)), c->p.bits);
        }
#line 1467 "std/cryptography/ecc/module.ae"
    } else {
if (id == ae_const_ecc_ED448) {
            {
#line 1468 "std/cryptography/ecc/module.ae"
ecc_field_init((&(c->p)), ((const char*)&_ae_slit_a7699fb8f5915bbc));
#line 1469 "std/cryptography/ecc/module.ae"
ecc_field_init((&(c->q)), ((const char*)&_ae_slit_a4a912f6d636db73));
#line 1470 "std/cryptography/ecc/module.ae"
(c->nb = 57);
#line 1471 "std/cryptography/ecc/module.ae"
(c->a_neg = 0);
#line 1473 "std/cryptography/ecc/module.ae"
ecc_Fe t = (ecc_Fe){_AE_ZERO_INIT};
#line 1474 "std/cryptography/ecc/module.ae"
ecc_fe_from_int((&(c->p)), (&(t)), 39081);
#line 1475 "std/cryptography/ecc/module.ae"
ecc_fe_neg((&(c->p)), (&(c->d)), (&(t)));
#line 1476 "std/cryptography/ecc/module.ae"
ecc_set_mont_hex((&(c->p)), (&(c->gx)), ((const char*)&_ae_slit_a874d09db5b2a3b2));
#line 1477 "std/cryptography/ecc/module.ae"
ecc_set_mont_hex((&(c->p)), (&(c->gy)), ((const char*)&_ae_slit_468627ae865fd23e));
#line 1478 "std/cryptography/ecc/module.ae"
ecc_exp_from_p((&(c->p)), (&(c->sqrt_e)), 1, 2);
#line 1479 "std/cryptography/ecc/module.ae"
ecc_fe_zero((&(c->sqrt_m1)));
            }
#line 1480 "std/cryptography/ecc/module.ae"
        } else {
            {
#line 1481 "std/cryptography/ecc/module.ae"
                {
                    int _ae_builder_ret = 0;
#line 1481 "std/cryptography/ecc/module.ae"
#line 1481 "std/cryptography/ecc/module.ae"
                    return _ae_builder_ret;
                }
            }
        }
    }
#line 1483 "std/cryptography/ecc/module.ae"
    {
        int _ae_builder_ret = 1;
#line 1483 "std/cryptography/ecc/module.ae"
#line 1483 "std/cryptography/ecc/module.ae"
        return _ae_builder_ret;
    }
}

#line 1486 "std/cryptography/ecc/module.ae"
static inline AETHER_MAYBE_UNUSED void ecc_ed_identity(ecc_EdCurve* c, ecc_Pt* r) {
#line 1487 "std/cryptography/ecc/module.ae"
ecc_fe_zero((&(r->x)));
#line 1488 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(r->y)), (&(c->p.one)));
#line 1489 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(r->z)), (&(c->p.one)));
}

#line 1493 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_ed_add(ecc_EdCurve* c, ecc_Pt* r, ecc_Pt* p, ecc_Pt* q) {
#line 1494 "std/cryptography/ecc/module.ae"
ecc_Field* F = (&(c->p));
#line 1495 "std/cryptography/ecc/module.ae"
ecc_Fe a = (ecc_Fe){_AE_ZERO_INIT};
#line 1496 "std/cryptography/ecc/module.ae"
ecc_Fe b = (ecc_Fe){_AE_ZERO_INIT};
#line 1497 "std/cryptography/ecc/module.ae"
ecc_Fe cc = (ecc_Fe){_AE_ZERO_INIT};
#line 1498 "std/cryptography/ecc/module.ae"
ecc_Fe dd = (ecc_Fe){_AE_ZERO_INIT};
#line 1499 "std/cryptography/ecc/module.ae"
ecc_Fe e = (ecc_Fe){_AE_ZERO_INIT};
#line 1500 "std/cryptography/ecc/module.ae"
ecc_Fe f = (ecc_Fe){_AE_ZERO_INIT};
#line 1501 "std/cryptography/ecc/module.ae"
ecc_Fe g = (ecc_Fe){_AE_ZERO_INIT};
#line 1502 "std/cryptography/ecc/module.ae"
ecc_Fe t = (ecc_Fe){_AE_ZERO_INIT};
#line 1503 "std/cryptography/ecc/module.ae"
ecc_Fe u = (ecc_Fe){_AE_ZERO_INIT};
#line 1504 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(a)), (&(p->z)), (&(q->z)));
#line 1505 "std/cryptography/ecc/module.ae"
ecc_fe_sqr(F, (&(b)), (&(a)));
#line 1506 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(cc)), (&(p->x)), (&(q->x)));
#line 1507 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(dd)), (&(p->y)), (&(q->y)));
#line 1508 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(e)), (&(cc)), (&(dd)));
#line 1509 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(e)), (&(e)), (&(c->d)));
#line 1510 "std/cryptography/ecc/module.ae"
ecc_fe_sub(F, (&(f)), (&(b)), (&(e)));
#line 1511 "std/cryptography/ecc/module.ae"
ecc_fe_add(F, (&(g)), (&(b)), (&(e)));
#line 1513 "std/cryptography/ecc/module.ae"
ecc_fe_add(F, (&(t)), (&(p->x)), (&(p->y)));
#line 1514 "std/cryptography/ecc/module.ae"
ecc_fe_add(F, (&(u)), (&(q->x)), (&(q->y)));
#line 1515 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(t)), (&(t)), (&(u)));
#line 1516 "std/cryptography/ecc/module.ae"
ecc_fe_sub(F, (&(t)), (&(t)), (&(cc)));
#line 1517 "std/cryptography/ecc/module.ae"
ecc_fe_sub(F, (&(t)), (&(t)), (&(dd)));
#line 1518 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(t)), (&(t)), (&(f)));
#line 1519 "std/cryptography/ecc/module.ae"
ecc_Fe x3 = (ecc_Fe){_AE_ZERO_INIT};
#line 1520 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(x3)), (&(t)), (&(a)));
#line 1522 "std/cryptography/ecc/module.ae"
if (c->a_neg == 1) {
        {
#line 1523 "std/cryptography/ecc/module.ae"
ecc_fe_add(F, (&(t)), (&(dd)), (&(cc)));
        }
#line 1524 "std/cryptography/ecc/module.ae"
    } else {
        {
#line 1525 "std/cryptography/ecc/module.ae"
ecc_fe_sub(F, (&(t)), (&(dd)), (&(cc)));
        }
    }
#line 1527 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(t)), (&(t)), (&(g)));
#line 1528 "std/cryptography/ecc/module.ae"
ecc_Fe y3 = (ecc_Fe){_AE_ZERO_INIT};
#line 1529 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(y3)), (&(t)), (&(a)));
#line 1531 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(r->z)), (&(f)), (&(g)));
#line 1532 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(r->x)), (&(x3)));
#line 1533 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(r->y)), (&(y3)));
}

#line 1537 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_ed_dbl(ecc_EdCurve* c, ecc_Pt* r, ecc_Pt* p) {
#line 1538 "std/cryptography/ecc/module.ae"
ecc_Field* F = (&(c->p));
#line 1539 "std/cryptography/ecc/module.ae"
ecc_Fe b = (ecc_Fe){_AE_ZERO_INIT};
#line 1540 "std/cryptography/ecc/module.ae"
ecc_Fe cc = (ecc_Fe){_AE_ZERO_INIT};
#line 1541 "std/cryptography/ecc/module.ae"
ecc_Fe dd = (ecc_Fe){_AE_ZERO_INIT};
#line 1542 "std/cryptography/ecc/module.ae"
ecc_Fe e = (ecc_Fe){_AE_ZERO_INIT};
#line 1543 "std/cryptography/ecc/module.ae"
ecc_Fe f = (ecc_Fe){_AE_ZERO_INIT};
#line 1544 "std/cryptography/ecc/module.ae"
ecc_Fe h = (ecc_Fe){_AE_ZERO_INIT};
#line 1545 "std/cryptography/ecc/module.ae"
ecc_Fe j = (ecc_Fe){_AE_ZERO_INIT};
#line 1546 "std/cryptography/ecc/module.ae"
ecc_fe_add(F, (&(b)), (&(p->x)), (&(p->y)));
#line 1547 "std/cryptography/ecc/module.ae"
ecc_fe_sqr(F, (&(b)), (&(b)));
#line 1548 "std/cryptography/ecc/module.ae"
ecc_fe_sqr(F, (&(cc)), (&(p->x)));
#line 1549 "std/cryptography/ecc/module.ae"
ecc_fe_sqr(F, (&(dd)), (&(p->y)));
#line 1550 "std/cryptography/ecc/module.ae"
if (c->a_neg == 1) {
        {
#line 1551 "std/cryptography/ecc/module.ae"
ecc_fe_neg(F, (&(e)), (&(cc)));
        }
#line 1552 "std/cryptography/ecc/module.ae"
    } else {
        {
#line 1553 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(e)), (&(cc)));
        }
    }
#line 1555 "std/cryptography/ecc/module.ae"
ecc_fe_add(F, (&(f)), (&(e)), (&(dd)));
#line 1556 "std/cryptography/ecc/module.ae"
ecc_fe_sqr(F, (&(h)), (&(p->z)));
#line 1557 "std/cryptography/ecc/module.ae"
ecc_fe_add(F, (&(j)), (&(h)), (&(h)));
#line 1558 "std/cryptography/ecc/module.ae"
ecc_fe_sub(F, (&(j)), (&(f)), (&(j)));
#line 1560 "std/cryptography/ecc/module.ae"
ecc_fe_sub(F, (&(b)), (&(b)), (&(cc)));
#line 1561 "std/cryptography/ecc/module.ae"
ecc_fe_sub(F, (&(b)), (&(b)), (&(dd)));
#line 1562 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(r->x)), (&(b)), (&(j)));
#line 1563 "std/cryptography/ecc/module.ae"
ecc_fe_sub(F, (&(e)), (&(e)), (&(dd)));
#line 1564 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(r->y)), (&(f)), (&(e)));
#line 1565 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(r->z)), (&(f)), (&(j)));
}

#line 1568 "std/cryptography/ecc/module.ae"
static inline AETHER_MAYBE_UNUSED void ecc_ed_cmov(ecc_EdCurve* c, ecc_Pt* r, ecc_Pt* a, uint32_t mask) {
#line 1569 "std/cryptography/ecc/module.ae"
ecc_fe_cmov((&(c->p)), (&(r->x)), (&(a->x)), mask);
#line 1570 "std/cryptography/ecc/module.ae"
ecc_fe_cmov((&(c->p)), (&(r->y)), (&(a->y)), mask);
#line 1571 "std/cryptography/ecc/module.ae"
ecc_fe_cmov((&(c->p)), (&(r->z)), (&(a->z)), mask);
}

#line 1574 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_ed_table__aether_view(ecc_EdCurve* c, AetherSlice t, ecc_Pt* p) {
#line 1575 "std/cryptography/ecc/module.ae"
ecc_ed_identity(c, (&((*(ecc_Pt*)aether_slice_view_at(t, (int64_t)(0), sizeof(ecc_Pt))))));
#line 1576 "std/cryptography/ecc/module.ae"
ecc_pt_copy((&((*(ecc_Pt*)aether_slice_view_at(t, (int64_t)(1), sizeof(ecc_Pt))))), p);
#line 1577 "std/cryptography/ecc/module.ae"
int i = 2;
while (i < 16) {
        {
#line 1579 "std/cryptography/ecc/module.ae"
if ((i & 1) == 0) {
                {
#line 1580 "std/cryptography/ecc/module.ae"
ecc_ed_dbl(c, (&((*(ecc_Pt*)aether_slice_view_at(t, (int64_t)(i), sizeof(ecc_Pt))))), (&((*(ecc_Pt*)aether_slice_view_at(t, (int64_t)((i / 2)), sizeof(ecc_Pt))))));
                }
#line 1581 "std/cryptography/ecc/module.ae"
            } else {
                {
#line 1582 "std/cryptography/ecc/module.ae"
ecc_ed_add(c, (&((*(ecc_Pt*)aether_slice_view_at(t, (int64_t)(i), sizeof(ecc_Pt))))), (&((*(ecc_Pt*)aether_slice_view_at(t, (int64_t)((i - 1)), sizeof(ecc_Pt))))), p);
                }
            }
#line 1584 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
}

#line 1574 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_ed_table(ecc_EdCurve* c, AetherSlice t, ecc_Pt* p) {
    if (t.len == AETHER_SLICE_UNBOUNDED) { ecc_ed_table__aether_view(c, t, p); return; }
#line 1575 "std/cryptography/ecc/module.ae"
ecc_ed_identity(c, (&((*(ecc_Pt*)aether_slice_at(t, (int64_t)(0), sizeof(ecc_Pt), "std/cryptography/ecc/module.ae", 1575)))));
#line 1576 "std/cryptography/ecc/module.ae"
ecc_pt_copy((&((*(ecc_Pt*)aether_slice_at(t, (int64_t)(1), sizeof(ecc_Pt), "std/cryptography/ecc/module.ae", 1576)))), p);
#line 1577 "std/cryptography/ecc/module.ae"
int i = 2;
while (i < 16) {
        {
#line 1579 "std/cryptography/ecc/module.ae"
if ((i & 1) == 0) {
                {
#line 1580 "std/cryptography/ecc/module.ae"
ecc_ed_dbl(c, (&((*(ecc_Pt*)aether_slice_at(t, (int64_t)(i), sizeof(ecc_Pt), "std/cryptography/ecc/module.ae", 1580)))), (&((*(ecc_Pt*)aether_slice_at(t, (int64_t)((i / 2)), sizeof(ecc_Pt), "std/cryptography/ecc/module.ae", 1580)))));
                }
#line 1581 "std/cryptography/ecc/module.ae"
            } else {
                {
#line 1582 "std/cryptography/ecc/module.ae"
ecc_ed_add(c, (&((*(ecc_Pt*)aether_slice_at(t, (int64_t)(i), sizeof(ecc_Pt), "std/cryptography/ecc/module.ae", 1582)))), (&((*(ecc_Pt*)aether_slice_at(t, (int64_t)((i - 1)), sizeof(ecc_Pt), "std/cryptography/ecc/module.ae", 1582)))), p);
                }
            }
#line 1584 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
}

#line 1590 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_ed_mul_ct(ecc_EdCurve* c, ecc_Pt* r, ecc_Pt* p, void* kb, int klen) {
#line 1591 "std/cryptography/ecc/module.ae"
ecc_Pt tbl[16] = {0};
    (void)tbl;
#line 1592 "std/cryptography/ecc/module.ae"
ecc_ed_table(c, aether_slice_in_frame(aether_slice_make((void*)(tbl), 16)), p);
#line 1593 "std/cryptography/ecc/module.ae"
ecc_Pt acc = (ecc_Pt){_AE_ZERO_INIT};
#line 1594 "std/cryptography/ecc/module.ae"
ecc_ed_identity(c, (&(acc)));
#line 1595 "std/cryptography/ecc/module.ae"
ecc_Pt sel = (ecc_Pt){_AE_ZERO_INIT};
#line 1596 "std/cryptography/ecc/module.ae"
int bi = (klen - 1);
    int kv = 0;
    int half = 0;
    int digit = 0;
    int j = 0;
    uint32_t mask = 0;
while (bi >= 0) {
        {
#line 1598 "std/cryptography/ecc/module.ae"
kv = (bytes_get(kb, bi) & 255);
#line 1599 "std/cryptography/ecc/module.ae"
half = 0;
while (half < 2) {
                {
#line 1601 "std/cryptography/ecc/module.ae"
digit = ((((int)(kv)) >> (((4 - (4 * half))) & 31)) & 15);
#line 1602 "std/cryptography/ecc/module.ae"
ecc_ed_dbl(c, (&(acc)), (&(acc)));
#line 1603 "std/cryptography/ecc/module.ae"
ecc_ed_dbl(c, (&(acc)), (&(acc)));
#line 1604 "std/cryptography/ecc/module.ae"
ecc_ed_dbl(c, (&(acc)), (&(acc)));
#line 1605 "std/cryptography/ecc/module.ae"
ecc_ed_dbl(c, (&(acc)), (&(acc)));
#line 1606 "std/cryptography/ecc/module.ae"
ecc_pt_copy((&(sel)), (&(tbl[0])));
#line 1607 "std/cryptography/ecc/module.ae"
j = 1;
while (j < 16) {
                        {
#line 1609 "std/cryptography/ecc/module.ae"
mask = (0 - ((uint32_t)(ct_eq(j, digit))));
#line 1610 "std/cryptography/ecc/module.ae"
ecc_ed_cmov(c, (&(sel)), (&(tbl[j])), mask);
#line 1611 "std/cryptography/ecc/module.ae"
j = (j + 1);
                        }
                    }
#line 1613 "std/cryptography/ecc/module.ae"
ecc_ed_add(c, (&(acc)), (&(acc)), (&(sel)));
#line 1614 "std/cryptography/ecc/module.ae"
half = (half + 1);
                }
            }
#line 1616 "std/cryptography/ecc/module.ae"
bi = (bi - 1);
        }
    }
#line 1618 "std/cryptography/ecc/module.ae"
ecc_pt_copy(r, (&(acc)));
}

#line 1622 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED void ecc_ed_mul2_vt(ecc_EdCurve* c, ecc_Pt* r, void* u1, ecc_Pt* p1, void* u2, ecc_Pt* p2, int klen) {
#line 1623 "std/cryptography/ecc/module.ae"
ecc_Pt t1[16] = {0};
    (void)t1;
#line 1624 "std/cryptography/ecc/module.ae"
ecc_Pt t2[16] = {0};
    (void)t2;
#line 1625 "std/cryptography/ecc/module.ae"
ecc_ed_table(c, aether_slice_in_frame(aether_slice_make((void*)(t1), 16)), p1);
#line 1626 "std/cryptography/ecc/module.ae"
ecc_ed_table(c, aether_slice_in_frame(aether_slice_make((void*)(t2), 16)), p2);
#line 1627 "std/cryptography/ecc/module.ae"
ecc_Pt acc = (ecc_Pt){_AE_ZERO_INIT};
#line 1628 "std/cryptography/ecc/module.ae"
ecc_ed_identity(c, (&(acc)));
#line 1629 "std/cryptography/ecc/module.ae"
int started = 0;
#line 1630 "std/cryptography/ecc/module.ae"
int bi = (klen - 1);
    int a = 0;
    int b = 0;
    int half = 0;
    int sh = 0;
    int d1 = 0;
    int d2 = 0;
while (bi >= 0) {
        {
#line 1632 "std/cryptography/ecc/module.ae"
a = (bytes_get(u1, bi) & 255);
#line 1633 "std/cryptography/ecc/module.ae"
b = (bytes_get(u2, bi) & 255);
#line 1634 "std/cryptography/ecc/module.ae"
half = 0;
while (half < 2) {
                {
#line 1636 "std/cryptography/ecc/module.ae"
sh = (4 - (4 * half));
#line 1637 "std/cryptography/ecc/module.ae"
d1 = ((((int)(a)) >> ((sh) & 31)) & 15);
#line 1638 "std/cryptography/ecc/module.ae"
d2 = ((((int)(b)) >> ((sh) & 31)) & 15);
#line 1639 "std/cryptography/ecc/module.ae"
if (started == 1) {
                        {
#line 1640 "std/cryptography/ecc/module.ae"
ecc_ed_dbl(c, (&(acc)), (&(acc)));
#line 1641 "std/cryptography/ecc/module.ae"
ecc_ed_dbl(c, (&(acc)), (&(acc)));
#line 1642 "std/cryptography/ecc/module.ae"
ecc_ed_dbl(c, (&(acc)), (&(acc)));
#line 1643 "std/cryptography/ecc/module.ae"
ecc_ed_dbl(c, (&(acc)), (&(acc)));
                        }
                    }
#line 1645 "std/cryptography/ecc/module.ae"
if (d1 != 0) {
                        {
#line 1646 "std/cryptography/ecc/module.ae"
ecc_ed_add(c, (&(acc)), (&(acc)), (&(t1[aether_array_index((int64_t)(d1), 16, "std/cryptography/ecc/module.ae", 1646)])));
#line 1647 "std/cryptography/ecc/module.ae"
started = 1;
                        }
                    }
#line 1649 "std/cryptography/ecc/module.ae"
if (d2 != 0) {
                        {
#line 1650 "std/cryptography/ecc/module.ae"
ecc_ed_add(c, (&(acc)), (&(acc)), (&(t2[aether_array_index((int64_t)(d2), 16, "std/cryptography/ecc/module.ae", 1650)])));
#line 1651 "std/cryptography/ecc/module.ae"
started = 1;
                        }
                    }
#line 1653 "std/cryptography/ecc/module.ae"
half = (half + 1);
                }
            }
#line 1655 "std/cryptography/ecc/module.ae"
bi = (bi - 1);
        }
    }
#line 1657 "std/cryptography/ecc/module.ae"
ecc_pt_copy(r, (&(acc)));
}

#line 1662 "std/cryptography/ecc/module.ae"
static inline AETHER_MAYBE_UNUSED void* ecc_ed_encode(ecc_EdCurve* c, ecc_Pt* p) {
#line 1663 "std/cryptography/ecc/module.ae"
ecc_Field* F = (&(c->p));
#line 1664 "std/cryptography/ecc/module.ae"
ecc_Fe zi = (ecc_Fe){_AE_ZERO_INIT};
#line 1665 "std/cryptography/ecc/module.ae"
ecc_fe_inv(F, (&(zi)), (&(p->z)));
#line 1666 "std/cryptography/ecc/module.ae"
ecc_Fe x = (ecc_Fe){_AE_ZERO_INIT};
#line 1667 "std/cryptography/ecc/module.ae"
ecc_Fe y = (ecc_Fe){_AE_ZERO_INIT};
#line 1668 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(x)), (&(p->x)), (&(zi)));
#line 1669 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(y)), (&(p->y)), (&(zi)));
#line 1670 "std/cryptography/ecc/module.ae"
ecc_fe_from_mont(F, (&(x)), (&(x)));
#line 1671 "std/cryptography/ecc/module.ae"
ecc_fe_from_mont(F, (&(y)), (&(y)));
#line 1672 "std/cryptography/ecc/module.ae"
int nb = c->nb;
#line 1673 "std/cryptography/ecc/module.ae"
void* out = bytes_new(nb);
#line 1674 "std/cryptography/ecc/module.ae"
ecc_fe_to_le((&(y)), out, 0, nb);
_AE_C11_ONLY(int _ae_eo24;) 
#line 1675 "std/cryptography/ecc/module.ae"
int top = _AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo24) (bytes_get(out, (nb - 1))) _AE_SEQ_NEXT (_ae_eo24 | ((int)(((unsigned int)(((int)((x.v[0] & 1))))) << 7))) _AE_SEQ_CLOSE;
#line 1676 "std/cryptography/ecc/module.ae"
bytes_set(out, (nb - 1), top);
#line 1677 "std/cryptography/ecc/module.ae"
    {
        void* _ae_builder_ret = out;
#line 1677 "std/cryptography/ecc/module.ae"
#line 1677 "std/cryptography/ecc/module.ae"
        return _ae_builder_ret;
    }
}

#line 1683 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED int ecc_ed_decode(ecc_EdCurve* c, ecc_Pt* r, void* enc) {
#line 1684 "std/cryptography/ecc/module.ae"
if (enc == NULL) {
        {
#line 1685 "std/cryptography/ecc/module.ae"
            {
                int _ae_builder_ret = 0;
#line 1685 "std/cryptography/ecc/module.ae"
#line 1685 "std/cryptography/ecc/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1687 "std/cryptography/ecc/module.ae"
int nb = c->nb;
#line 1688 "std/cryptography/ecc/module.ae"
if (bytes_length(enc) != nb) {
        {
#line 1689 "std/cryptography/ecc/module.ae"
            {
                int _ae_builder_ret = 0;
#line 1689 "std/cryptography/ecc/module.ae"
#line 1689 "std/cryptography/ecc/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1691 "std/cryptography/ecc/module.ae"
ecc_Field* F = (&(c->p));
#line 1692 "std/cryptography/ecc/module.ae"
int sign = ((bytes_get(enc, (nb - 1)) >> 7) & 1);
#line 1693 "std/cryptography/ecc/module.ae"
ecc_Fe y = (ecc_Fe){_AE_ZERO_INIT};
#line 1694 "std/cryptography/ecc/module.ae"
ecc_fe_from_le((&(y)), enc, 0, nb);
#line 1695 "std/cryptography/ecc/module.ae"
int top = ((8 * nb) - 1);
#line 1696 "std/cryptography/ecc/module.ae"
(y.v[aether_array_index((int64_t)((top / 32)), 18, "std/cryptography/ecc/module.ae", 1696)] = (y.v[aether_array_index((int64_t)((top / 32)), 18, "std/cryptography/ecc/module.ae", 1696)] & (~((((uint32_t)(((uint32_t)(1)))) << (((top % 32)) & 31))))));
#line 1697 "std/cryptography/ecc/module.ae"
int i = F->n;
while (i < ae_const_ecc_NMAX) {
        {
#line 1699 "std/cryptography/ecc/module.ae"
if (y.v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 1699)] != 0) {
                {
#line 1700 "std/cryptography/ecc/module.ae"
                    {
                        int _ae_builder_ret = 0;
#line 1700 "std/cryptography/ecc/module.ae"
#line 1700 "std/cryptography/ecc/module.ae"
                        return _ae_builder_ret;
                    }
                }
            }
#line 1702 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
#line 1704 "std/cryptography/ecc/module.ae"
if (ecc_fe_lt(F, (&(y)), (&(F->m))) == 0) {
        {
#line 1705 "std/cryptography/ecc/module.ae"
            {
                int _ae_builder_ret = 0;
#line 1705 "std/cryptography/ecc/module.ae"
#line 1705 "std/cryptography/ecc/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1707 "std/cryptography/ecc/module.ae"
ecc_Fe ym = (ecc_Fe){_AE_ZERO_INIT};
#line 1708 "std/cryptography/ecc/module.ae"
ecc_fe_to_mont(F, (&(ym)), (&(y)));
#line 1710 "std/cryptography/ecc/module.ae"
ecc_Fe u = (ecc_Fe){_AE_ZERO_INIT};
#line 1711 "std/cryptography/ecc/module.ae"
ecc_Fe v = (ecc_Fe){_AE_ZERO_INIT};
#line 1712 "std/cryptography/ecc/module.ae"
ecc_fe_sqr(F, (&(u)), (&(ym)));
#line 1713 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(v)), (&(u)), (&(c->d)));
#line 1714 "std/cryptography/ecc/module.ae"
ecc_fe_sub(F, (&(u)), (&(u)), (&(F->one)));
#line 1715 "std/cryptography/ecc/module.ae"
if (c->a_neg == 1) {
        {
#line 1716 "std/cryptography/ecc/module.ae"
ecc_fe_add(F, (&(v)), (&(v)), (&(F->one)));
        }
#line 1717 "std/cryptography/ecc/module.ae"
    } else {
        {
#line 1718 "std/cryptography/ecc/module.ae"
ecc_fe_sub(F, (&(v)), (&(v)), (&(F->one)));
        }
    }
#line 1720 "std/cryptography/ecc/module.ae"
ecc_Fe w = (ecc_Fe){_AE_ZERO_INIT};
#line 1721 "std/cryptography/ecc/module.ae"
ecc_fe_inv(F, (&(w)), (&(v)));
#line 1722 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(w)), (&(w)), (&(u)));
#line 1723 "std/cryptography/ecc/module.ae"
ecc_Fe x = (ecc_Fe){_AE_ZERO_INIT};
#line 1724 "std/cryptography/ecc/module.ae"
ecc_fe_pow(F, (&(x)), (&(w)), (&(c->sqrt_e)), F->bits);
#line 1725 "std/cryptography/ecc/module.ae"
ecc_Fe x2 = (ecc_Fe){_AE_ZERO_INIT};
#line 1726 "std/cryptography/ecc/module.ae"
ecc_fe_sqr(F, (&(x2)), (&(x)));
#line 1727 "std/cryptography/ecc/module.ae"
if (ecc_fe_eq(F, (&(x2)), (&(w))) == 0) {
        {
#line 1728 "std/cryptography/ecc/module.ae"
if (c->a_neg == 0) {
                {
#line 1729 "std/cryptography/ecc/module.ae"
                    {
                        int _ae_builder_ret = 0;
#line 1729 "std/cryptography/ecc/module.ae"
#line 1729 "std/cryptography/ecc/module.ae"
                        return _ae_builder_ret;
                    }
                }
            }
#line 1731 "std/cryptography/ecc/module.ae"
ecc_Fe nw = (ecc_Fe){_AE_ZERO_INIT};
#line 1732 "std/cryptography/ecc/module.ae"
ecc_fe_neg(F, (&(nw)), (&(w)));
#line 1733 "std/cryptography/ecc/module.ae"
if (ecc_fe_eq(F, (&(x2)), (&(nw))) == 0) {
                {
#line 1734 "std/cryptography/ecc/module.ae"
                    {
                        int _ae_builder_ret = 0;
#line 1734 "std/cryptography/ecc/module.ae"
#line 1734 "std/cryptography/ecc/module.ae"
                        return _ae_builder_ret;
                    }
                }
            }
#line 1736 "std/cryptography/ecc/module.ae"
ecc_fe_mul(F, (&(x)), (&(x)), (&(c->sqrt_m1)));
        }
    }
#line 1738 "std/cryptography/ecc/module.ae"
ecc_Fe xn = (ecc_Fe){_AE_ZERO_INIT};
#line 1739 "std/cryptography/ecc/module.ae"
ecc_fe_from_mont(F, (&(xn)), (&(x)));
#line 1740 "std/cryptography/ecc/module.ae"
if ((ecc_fe_is_zero(F, (&(xn))) == 1) && (sign == 1)) {
        {
#line 1741 "std/cryptography/ecc/module.ae"
            {
                int _ae_builder_ret = 0;
#line 1741 "std/cryptography/ecc/module.ae"
#line 1741 "std/cryptography/ecc/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1743 "std/cryptography/ecc/module.ae"
if (((int)((xn.v[0] & 1))) != sign) {
        {
#line 1744 "std/cryptography/ecc/module.ae"
ecc_fe_neg(F, (&(x)), (&(x)));
        }
    }
#line 1746 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(r->x)), (&(x)));
#line 1747 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(r->y)), (&(ym)));
#line 1748 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(r->z)), (&(F->one)));
#line 1749 "std/cryptography/ecc/module.ae"
    {
        int _ae_builder_ret = 1;
#line 1749 "std/cryptography/ecc/module.ae"
#line 1749 "std/cryptography/ecc/module.ae"
        return _ae_builder_ret;
    }
}

#line 1752 "std/cryptography/ecc/module.ae"
static inline AETHER_MAYBE_UNUSED void* ecc_ed_scalar_mult_base(int curve, void* k) {
#line 1753 "std/cryptography/ecc/module.ae"
ecc_EdCurve c = (ecc_EdCurve){_AE_ZERO_INIT};
_AE_C11_ONLY(int _ae_eo25;) 
#line 1754 "std/cryptography/ecc/module.ae"
if ((ecc_ed_init((&(c)), curve) == 0) || (k == NULL) || _AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo25) (bytes_length(k)) _AE_SEQ_NEXT (_ae_eo25 > c.nb) _AE_SEQ_CLOSE) {
        {
#line 1755 "std/cryptography/ecc/module.ae"
            {
                void* _ae_builder_ret = NULL;
#line 1755 "std/cryptography/ecc/module.ae"
#line 1755 "std/cryptography/ecc/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1757 "std/cryptography/ecc/module.ae"
ecc_Pt g = (ecc_Pt){_AE_ZERO_INIT};
#line 1758 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(g.x)), (&(c.gx)));
#line 1759 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(g.y)), (&(c.gy)));
#line 1760 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(g.z)), (&(c.p.one)));
#line 1761 "std/cryptography/ecc/module.ae"
ecc_Pt q = (ecc_Pt){_AE_ZERO_INIT};
#line 1762 "std/cryptography/ecc/module.ae"
ecc_ed_mul_ct((&(c)), (&(q)), (&(g)), k, bytes_length(k));
#line 1763 "std/cryptography/ecc/module.ae"
    {
        void* _ae_builder_ret = ecc_ed_encode((&(c)), (&(q)));
#line 1763 "std/cryptography/ecc/module.ae"
#line 1763 "std/cryptography/ecc/module.ae"
        return _ae_builder_ret;
    }
}

#line 1767 "std/cryptography/ecc/module.ae"
static inline AETHER_MAYBE_UNUSED void* ecc_ed_reduce(int curve, void* h) {
#line 1768 "std/cryptography/ecc/module.ae"
ecc_EdCurve c = (ecc_EdCurve){_AE_ZERO_INIT};
#line 1769 "std/cryptography/ecc/module.ae"
if ((ecc_ed_init((&(c)), curve) == 0) || (h == NULL)) {
        {
#line 1770 "std/cryptography/ecc/module.ae"
            {
                void* _ae_builder_ret = NULL;
#line 1770 "std/cryptography/ecc/module.ae"
#line 1770 "std/cryptography/ecc/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1772 "std/cryptography/ecc/module.ae"
ecc_Fe s = (ecc_Fe){_AE_ZERO_INIT};
_AE_C11_ONLY(ecc_Field* _ae_eo26;) 
#line 1773 "std/cryptography/ecc/module.ae"
_AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo26) ((&(c.q))) _AE_SEQ_NEXT ecc_fe_reduce_le(_ae_eo26, (&(s)), h, 0, bytes_length(h)) _AE_SEQ_CLOSE;
#line 1774 "std/cryptography/ecc/module.ae"
void* out = bytes_new(c.nb);
#line 1775 "std/cryptography/ecc/module.ae"
ecc_fe_to_le((&(s)), out, 0, c.nb);
#line 1776 "std/cryptography/ecc/module.ae"
    {
        void* _ae_builder_ret = out;
#line 1776 "std/cryptography/ecc/module.ae"
#line 1776 "std/cryptography/ecc/module.ae"
        return _ae_builder_ret;
    }
}

#line 1781 "std/cryptography/ecc/module.ae"
static inline AETHER_MAYBE_UNUSED void* ecc_ed_sign_s(int curve, void* r, void* k, void* a) {
#line 1782 "std/cryptography/ecc/module.ae"
ecc_EdCurve c = (ecc_EdCurve){_AE_ZERO_INIT};
#line 1783 "std/cryptography/ecc/module.ae"
if ((ecc_ed_init((&(c)), curve) == 0) || (r == NULL) || (k == NULL) || (a == NULL)) {
        {
#line 1784 "std/cryptography/ecc/module.ae"
            {
                void* _ae_builder_ret = NULL;
#line 1784 "std/cryptography/ecc/module.ae"
#line 1784 "std/cryptography/ecc/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1786 "std/cryptography/ecc/module.ae"
ecc_Field* Q = (&(c.q));
#line 1787 "std/cryptography/ecc/module.ae"
ecc_Fe rr = (ecc_Fe){_AE_ZERO_INIT};
#line 1788 "std/cryptography/ecc/module.ae"
ecc_Fe kk = (ecc_Fe){_AE_ZERO_INIT};
#line 1789 "std/cryptography/ecc/module.ae"
ecc_Fe aa = (ecc_Fe){_AE_ZERO_INIT};
#line 1790 "std/cryptography/ecc/module.ae"
ecc_fe_reduce_le(Q, (&(rr)), r, 0, bytes_length(r));
#line 1791 "std/cryptography/ecc/module.ae"
ecc_fe_reduce_le(Q, (&(kk)), k, 0, bytes_length(k));
#line 1792 "std/cryptography/ecc/module.ae"
ecc_fe_reduce_le(Q, (&(aa)), a, 0, bytes_length(a));
#line 1793 "std/cryptography/ecc/module.ae"
ecc_fe_to_mont(Q, (&(rr)), (&(rr)));
#line 1794 "std/cryptography/ecc/module.ae"
ecc_fe_to_mont(Q, (&(kk)), (&(kk)));
#line 1795 "std/cryptography/ecc/module.ae"
ecc_fe_to_mont(Q, (&(aa)), (&(aa)));
#line 1796 "std/cryptography/ecc/module.ae"
ecc_Fe s = (ecc_Fe){_AE_ZERO_INIT};
#line 1797 "std/cryptography/ecc/module.ae"
ecc_fe_mul(Q, (&(s)), (&(kk)), (&(aa)));
#line 1798 "std/cryptography/ecc/module.ae"
ecc_fe_add(Q, (&(s)), (&(s)), (&(rr)));
#line 1799 "std/cryptography/ecc/module.ae"
ecc_fe_from_mont(Q, (&(s)), (&(s)));
#line 1800 "std/cryptography/ecc/module.ae"
void* out = bytes_new(c.nb);
#line 1801 "std/cryptography/ecc/module.ae"
ecc_fe_to_le((&(s)), out, 0, c.nb);
#line 1802 "std/cryptography/ecc/module.ae"
ecc_fe_zero((&(aa)));
#line 1803 "std/cryptography/ecc/module.ae"
ecc_fe_zero((&(rr)));
#line 1804 "std/cryptography/ecc/module.ae"
    {
        void* _ae_builder_ret = out;
#line 1804 "std/cryptography/ecc/module.ae"
#line 1804 "std/cryptography/ecc/module.ae"
        return _ae_builder_ret;
    }
}

#line 1809 "std/cryptography/ecc/module.ae"
static AETHER_MAYBE_UNUSED int ecc_ed_verify(int curve, void* pub, void* r_enc, void* s, void* k) {
#line 1810 "std/cryptography/ecc/module.ae"
ecc_EdCurve c = (ecc_EdCurve){_AE_ZERO_INIT};
#line 1811 "std/cryptography/ecc/module.ae"
if ((ecc_ed_init((&(c)), curve) == 0) || (r_enc == NULL) || (s == NULL) || (k == NULL)) {
        {
#line 1812 "std/cryptography/ecc/module.ae"
            {
                int _ae_builder_ret = 0;
#line 1812 "std/cryptography/ecc/module.ae"
#line 1812 "std/cryptography/ecc/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1814 "std/cryptography/ecc/module.ae"
int nb = c.nb;
#line 1815 "std/cryptography/ecc/module.ae"
if ((bytes_length(r_enc) != nb) || (bytes_length(s) != nb) || (bytes_length(k) != nb)) {
        {
#line 1816 "std/cryptography/ecc/module.ae"
            {
                int _ae_builder_ret = 0;
#line 1816 "std/cryptography/ecc/module.ae"
#line 1816 "std/cryptography/ecc/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1818 "std/cryptography/ecc/module.ae"
ecc_Fe sv = (ecc_Fe){_AE_ZERO_INIT};
#line 1819 "std/cryptography/ecc/module.ae"
ecc_fe_from_le((&(sv)), s, 0, nb);
#line 1820 "std/cryptography/ecc/module.ae"
int i = c.q.n;
while (i < ae_const_ecc_NMAX) {
        {
#line 1822 "std/cryptography/ecc/module.ae"
if (sv.v[aether_array_index((int64_t)(i), 18, "std/cryptography/ecc/module.ae", 1822)] != 0) {
                {
#line 1823 "std/cryptography/ecc/module.ae"
                    {
                        int _ae_builder_ret = 0;
#line 1823 "std/cryptography/ecc/module.ae"
#line 1823 "std/cryptography/ecc/module.ae"
                        return _ae_builder_ret;
                    }
                }
            }
#line 1825 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
#line 1827 "std/cryptography/ecc/module.ae"
if (ecc_fe_lt((&(c.q)), (&(sv)), (&(c.q.m))) == 0) {
        {
#line 1828 "std/cryptography/ecc/module.ae"
            {
                int _ae_builder_ret = 0;
#line 1828 "std/cryptography/ecc/module.ae"
#line 1828 "std/cryptography/ecc/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1830 "std/cryptography/ecc/module.ae"
ecc_Pt a = (ecc_Pt){_AE_ZERO_INIT};
#line 1831 "std/cryptography/ecc/module.ae"
if (ecc_ed_decode((&(c)), (&(a)), pub) == 0) {
        {
#line 1832 "std/cryptography/ecc/module.ae"
            {
                int _ae_builder_ret = 0;
#line 1832 "std/cryptography/ecc/module.ae"
#line 1832 "std/cryptography/ecc/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 1834 "std/cryptography/ecc/module.ae"
ecc_fe_neg((&(c.p)), (&(a.x)), (&(a.x)));
#line 1835 "std/cryptography/ecc/module.ae"
ecc_Pt g = (ecc_Pt){_AE_ZERO_INIT};
#line 1836 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(g.x)), (&(c.gx)));
#line 1837 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(g.y)), (&(c.gy)));
#line 1838 "std/cryptography/ecc/module.ae"
ecc_fe_copy((&(g.z)), (&(c.p.one)));
#line 1839 "std/cryptography/ecc/module.ae"
ecc_Pt q = (ecc_Pt){_AE_ZERO_INIT};
#line 1840 "std/cryptography/ecc/module.ae"
ecc_ed_mul2_vt((&(c)), (&(q)), s, (&(g)), k, (&(a)), nb);
#line 1841 "std/cryptography/ecc/module.ae"
void* enc = ecc_ed_encode((&(c)), (&(q)));
#line 1842 "std/cryptography/ecc/module.ae"
int ok = 1;
#line 1843 "std/cryptography/ecc/module.ae"
i = 0;
_AE_C11_ONLY(int _ae_eo27;) while (i < nb) {
        {
#line 1845 "std/cryptography/ecc/module.ae"
if (_AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo27) (bytes_get(enc, i)) _AE_SEQ_NEXT _ae_eo27 != bytes_get(r_enc, i) _AE_SEQ_CLOSE) {
                {
#line 1846 "std/cryptography/ecc/module.ae"
ok = 0;
                }
            }
#line 1848 "std/cryptography/ecc/module.ae"
i = (i + 1);
        }
    }
#line 1850 "std/cryptography/ecc/module.ae"
bytes_wipe_free(enc);
#line 1851 "std/cryptography/ecc/module.ae"
    {
        int _ae_builder_ret = ok;
#line 1851 "std/cryptography/ecc/module.ae"
#line 1851 "std/cryptography/ecc/module.ae"
        return _ae_builder_ret;
    }
}

#line 53 "std/bits/module.ae"
static inline AETHER_MAYBE_UNUSED int bits_lsr32(int x, int n) {
#line 54 "std/bits/module.ae"
    {
        int _ae_builder_ret = aether_bits_lsr32(x, n);
#line 54 "std/bits/module.ae"
#line 54 "std/bits/module.ae"
        return _ae_builder_ret;
    }
}

#line 56 "std/bits/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t bits_lsr64(int64_t x, int n) {
#line 57 "std/bits/module.ae"
    {
        int64_t _ae_builder_ret = aether_bits_lsr64(x, n);
#line 57 "std/bits/module.ae"
#line 57 "std/bits/module.ae"
        return _ae_builder_ret;
    }
}

#line 61 "std/bits/module.ae"
static inline AETHER_MAYBE_UNUSED int bits_rotr32(int x, int n) {
#line 62 "std/bits/module.ae"
    {
        int _ae_builder_ret = aether_bits_rotr32(x, n);
#line 62 "std/bits/module.ae"
#line 62 "std/bits/module.ae"
        return _ae_builder_ret;
    }
}

#line 67 "std/bits/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t bits_rotr64(int64_t x, int n) {
#line 68 "std/bits/module.ae"
    {
        int64_t _ae_builder_ret = aether_bits_rotr64(x, n);
#line 68 "std/bits/module.ae"
#line 68 "std/bits/module.ae"
        return _ae_builder_ret;
    }
}

#line 106 "std/bits/module.ae"
static inline AETHER_MAYBE_UNUSED int bits_ucmp64(int64_t a, int64_t b) {
#line 107 "std/bits/module.ae"
    {
        int _ae_builder_ret = aether_bits_ucmp64(a, b);
#line 107 "std/bits/module.ae"
#line 107 "std/bits/module.ae"
        return _ae_builder_ret;
    }
}

#line 329 "std/mem/module.ae"
static inline AETHER_MAYBE_UNUSED void mem_wipe(void* dst, int64_t n) {
aether_mem_wipe(dst, n);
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
    
    const char* msg = NULL;
    const char* forged = NULL;
    aether_unwind_track_str_place((const void*)&msg, NULL);
    aether_unwind_track_str_place((const void*)&forged, NULL);
AetherSlice _ae_ad_13; int _ae_ad_13_j; const char* _ae_ad_r8; _AE_C11_ONLY(AetherSlice _ae_eo28;) AetherSlice _ae_ad_14; int _ae_ad_14_j; AetherSlice _ae_ad_15; int _ae_ad_15_j; void* _ae_ad_r9; AetherSlice _ae_ad_18; int _ae_ad_18_j; void* _ae_ad_r10; AetherSlice _ae_ad_19; int _ae_ad_19_j; void* _ae_ad_r11; AetherSlice _ae_ad_21; int _ae_ad_21_j; const char* _ae_ad_r12; _AE_C11_ONLY(AetherSlice _ae_eo29;) AetherSlice _ae_ad_22; int _ae_ad_22_j; AetherSlice _ae_ad_23; int _ae_ad_23_j; int _ae_ad_r13; _AE_C11_ONLY(AetherSlice _ae_eo30;) AetherSlice _ae_ad_24; int _ae_ad_24_j; AetherSlice _ae_ad_25; int _ae_ad_25_j; int _ae_ad_r14;     {
#line 37 "examples/03-std/11-cryptography.ae"
{ const char* _ae_ad_12 = (const char*)((_ae_ad_13 = string_bytes(((const char*)&_ae_slit_e71fa2190541574b)), _ae_ad_13_j = aether_slice_journal((const void*)&_ae_ad_13, _ae_ad_13, aether_slice_release_at), _ae_ad_r8 = sha2_sha256_hex(_ae_ad_13), aether_unwind_forget_tok(_ae_ad_13_j, (const void*)&_ae_ad_13), aether_slice_release_at((const void*)&_ae_ad_13), _ae_ad_r8)); _aether_interp_print("sha256(abc) = %s\n", (const void*)(_ae_ad_12)); aether_heap_str_free(_ae_ad_12); };
#line 40 "examples/03-std/11-cryptography.ae"
{ const char* _ae_new = ((const char*)&_ae_slit_1344c053f5ffd653); const char* _ae_tmp_old = msg; msg = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 41 "examples/03-std/11-cryptography.ae"
void* tag = _AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo28) (string_bytes(((const char*)&_ae_slit_d4067fcc16f8936b))) _AE_SEQ_NEXT (_ae_ad_14 = _ae_eo28, _ae_ad_14_j = aether_slice_journal((const void*)&_ae_ad_14, _ae_ad_14, aether_slice_release_at), _ae_ad_15 = string_bytes(msg), _ae_ad_15_j = aether_slice_journal((const void*)&_ae_ad_15, _ae_ad_15, aether_slice_release_at), _ae_ad_r9 = hmac_hmac_sha256(_ae_eo28, _ae_ad_15), aether_unwind_forget_tok(_ae_ad_14_j, (const void*)&_ae_ad_14), aether_slice_release_at((const void*)&_ae_ad_14), aether_unwind_forget_tok(_ae_ad_15_j, (const void*)&_ae_ad_15), aether_slice_release_at((const void*)&_ae_ad_15), _ae_ad_r9) _AE_SEQ_CLOSE;
#line 42 "examples/03-std/11-cryptography.ae"
{ int _ae_ad_16 = (int)(tag_ok(((const char*)&_ae_slit_d4067fcc16f8936b), msg, tag)); int _ae_ad_17 = (int)(tag_ok(((const char*)&_ae_slit_70c86e2eb7bbdee9), msg, tag)); _aether_interp_print("hmac checks with the key: %s, with another key: %s\n", _ae_ad_16 ? "true" : "false", _ae_ad_17 ? "true" : "false"); };
#line 43 "examples/03-std/11-cryptography.ae"
bytes_free(tag);
#line 48 "examples/03-std/11-cryptography.ae"
void* seed = (_ae_ad_18 = string_bytes(((const char*)&_ae_slit_2dcdea4028408f26)), _ae_ad_18_j = aether_slice_journal((const void*)&_ae_ad_18, _ae_ad_18, aether_slice_release_at), _ae_ad_r10 = sha2_sha256_bytes(_ae_ad_18), aether_unwind_forget_tok(_ae_ad_18_j, (const void*)&_ae_ad_18), aether_slice_release_at((const void*)&_ae_ad_18), _ae_ad_r10);
#line 49 "examples/03-std/11-cryptography.ae"
void* public = ed25519_publickey(seed);
#line 50 "examples/03-std/11-cryptography.ae"
void* sig = (_ae_ad_19 = string_bytes(msg), _ae_ad_19_j = aether_slice_journal((const void*)&_ae_ad_19, _ae_ad_19, aether_slice_release_at), _ae_ad_r11 = ed25519_sign(seed, _ae_ad_19), aether_unwind_forget_tok(_ae_ad_19_j, (const void*)&_ae_ad_19), aether_slice_release_at((const void*)&_ae_ad_19), _ae_ad_r11);
#line 51 "examples/03-std/11-cryptography.ae"
{ const char* _ae_ad_20 = (const char*)((_ae_ad_21 = bytes_view(public), _ae_ad_21_j = aether_slice_journal((const void*)&_ae_ad_21, _ae_ad_21, aether_slice_release_at), _ae_ad_r12 = encoding_hex_encode(_ae_ad_21), aether_unwind_forget_tok(_ae_ad_21_j, (const void*)&_ae_ad_21), aether_slice_release_at((const void*)&_ae_ad_21), _ae_ad_r12)); _aether_interp_print("public key: %s\n", (const void*)(_ae_ad_20)); aether_heap_str_free(_ae_ad_20); };
#line 52 "examples/03-std/11-cryptography.ae"
_aether_interp_print("signature verifies: %s\n", (_AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo29) (string_bytes(msg)) _AE_SEQ_NEXT (_ae_ad_22 = _ae_eo29, _ae_ad_22_j = aether_slice_journal((const void*)&_ae_ad_22, _ae_ad_22, aether_slice_release_at), _ae_ad_23 = bytes_view(sig), _ae_ad_23_j = aether_slice_journal((const void*)&_ae_ad_23, _ae_ad_23, aether_slice_release_at), _ae_ad_r13 = ed25519_verify(public, _ae_eo29, _ae_ad_23), aether_unwind_forget_tok(_ae_ad_22_j, (const void*)&_ae_ad_22), aether_slice_release_at((const void*)&_ae_ad_22), aether_unwind_forget_tok(_ae_ad_23_j, (const void*)&_ae_ad_23), aether_slice_release_at((const void*)&_ae_ad_23), _ae_ad_r13) _AE_SEQ_CLOSE == 1) ? "true" : "false");
#line 53 "examples/03-std/11-cryptography.ae"
{ const char* _ae_new = ((const char*)&_ae_slit_e8bd8c6122eee41e); const char* _ae_tmp_old = forged; forged = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 54 "examples/03-std/11-cryptography.ae"
_aether_interp_print("on a changed message: %s\n", (_AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo30) (string_bytes(forged)) _AE_SEQ_NEXT (_ae_ad_24 = _ae_eo30, _ae_ad_24_j = aether_slice_journal((const void*)&_ae_ad_24, _ae_ad_24, aether_slice_release_at), _ae_ad_25 = bytes_view(sig), _ae_ad_25_j = aether_slice_journal((const void*)&_ae_ad_25, _ae_ad_25, aether_slice_release_at), _ae_ad_r14 = ed25519_verify(public, _ae_eo30, _ae_ad_25), aether_unwind_forget_tok(_ae_ad_24_j, (const void*)&_ae_ad_24), aether_slice_release_at((const void*)&_ae_ad_24), aether_unwind_forget_tok(_ae_ad_25_j, (const void*)&_ae_ad_25), aether_slice_release_at((const void*)&_ae_ad_25), _ae_ad_r14) _AE_SEQ_CLOSE == 1) ? "true" : "false");
#line 56 "examples/03-std/11-cryptography.ae"
bytes_wipe_free(seed);
#line 57 "examples/03-std/11-cryptography.ae"
bytes_free(public);
#line 58 "examples/03-std/11-cryptography.ae"
bytes_free(sig);
    }
    /* deferred */ aether_unwind_forget((const void*)&forged); aether_heap_str_free(forged); forged = NULL;
    /* deferred */ aether_unwind_forget((const void*)&msg); aether_heap_str_free(msg); msg = NULL;
    return aether_main_status(0);
}
