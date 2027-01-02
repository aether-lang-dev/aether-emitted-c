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
static const char _ae_slit_987b3535d2076c14_bytes[] = "null list";
static const _AeStaticStr _ae_slit_987b3535d2076c14 = { 0xAE57C0DEu, 0x7FFFFFFF, 9, 10, (char*)_ae_slit_987b3535d2076c14_bytes };
static const char _ae_slit_a8e0aadbc74149a1_bytes[] = "index out of range";
static const _AeStaticStr _ae_slit_a8e0aadbc74149a1 = { 0xAE57C0DEu, 0x7FFFFFFF, 18, 19, (char*)_ae_slit_a8e0aadbc74149a1_bytes };
static const char _ae_slit_cbf29ce484222325_bytes[] = "";
static const _AeStaticStr _ae_slit_cbf29ce484222325 = { 0xAE57C0DEu, 0x7FFFFFFF, 0, 1, (char*)_ae_slit_cbf29ce484222325_bytes };
static const char _ae_slit_07605f1c8d2c9d62_bytes[] = "not a string";
static const _AeStaticStr _ae_slit_07605f1c8d2c9d62 = { 0xAE57C0DEu, 0x7FFFFFFF, 12, 13, (char*)_ae_slit_07605f1c8d2c9d62_bytes };
static const char _ae_slit_0b26e6e9c6c16f32_bytes[] = "null map";
static const _AeStaticStr _ae_slit_0b26e6e9c6c16f32 = { 0xAE57C0DEu, 0x7FFFFFFF, 8, 9, (char*)_ae_slit_0b26e6e9c6c16f32_bytes };
static const char _ae_slit_b9e086e32551d9d4_bytes[] = "allocation failed";
static const _AeStaticStr _ae_slit_b9e086e32551d9d4 = { 0xAE57C0DEu, 0x7FFFFFFF, 17, 18, (char*)_ae_slit_b9e086e32551d9d4_bytes };
static const char _ae_slit_80eb3bb1f9097d11_bytes[] = "strings";
static const _AeStaticStr _ae_slit_80eb3bb1f9097d11 = { 0xAE57C0DEu, 0x7FFFFFFF, 7, 8, (char*)_ae_slit_80eb3bb1f9097d11_bytes };
static const char _ae_slit_b93a12b0d06caefc_bytes[] = "write";
static const _AeStaticStr _ae_slit_b93a12b0d06caefc = { 0xAE57C0DEu, 0x7FFFFFFF, 5, 6, (char*)_ae_slit_b93a12b0d06caefc_bytes };
static const char _ae_slit_f9e6e6ef197c2b25_bytes[] = "test";
static const _AeStaticStr _ae_slit_f9e6e6ef197c2b25 = { 0xAE57C0DEu, 0x7FFFFFFF, 4, 5, (char*)_ae_slit_f9e6e6ef197c2b25_bytes };
static const char _ae_slit_46f06218e29ed3df_bytes[] = "ship";
static const _AeStaticStr _ae_slit_46f06218e29ed3df = { 0xAE57C0DEu, 0x7FFFFFFF, 4, 5, (char*)_ae_slit_46f06218e29ed3df_bytes };
static const char _ae_slit_197fa224d16dfb3a_bytes[] = "France";
static const _AeStaticStr _ae_slit_197fa224d16dfb3a = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_197fa224d16dfb3a_bytes };
static const char _ae_slit_cbb57d0e13c03ee0_bytes[] = "Paris";
static const _AeStaticStr _ae_slit_cbb57d0e13c03ee0 = { 0xAE57C0DEu, 0x7FFFFFFF, 5, 6, (char*)_ae_slit_cbb57d0e13c03ee0_bytes };
static const char _ae_slit_79314939aba9dabb_bytes[] = "Japan";
static const _AeStaticStr _ae_slit_79314939aba9dabb = { 0xAE57C0DEu, 0x7FFFFFFF, 5, 6, (char*)_ae_slit_79314939aba9dabb_bytes };
static const char _ae_slit_e63f99e3c28d9599_bytes[] = "Tokyo";
static const _AeStaticStr _ae_slit_e63f99e3c28d9599 = { 0xAE57C0DEu, 0x7FFFFFFF, 5, 6, (char*)_ae_slit_e63f99e3c28d9599_bytes };
static const char _ae_slit_0a527319d880b443_bytes[] = "Peru";
static const _AeStaticStr _ae_slit_0a527319d880b443 = { 0xAE57C0DEu, 0x7FFFFFFF, 4, 5, (char*)_ae_slit_0a527319d880b443_bytes };
static const char _ae_slit_3d0292b47fe62b70_bytes[] = "Lima";
static const _AeStaticStr _ae_slit_3d0292b47fe62b70 = { 0xAE57C0DEu, 0x7FFFFFFF, 4, 5, (char*)_ae_slit_3d0292b47fe62b70_bytes };
static const char _ae_slit_21e31adc9713e64a_bytes[] = "Chile";
static const _AeStaticStr _ae_slit_21e31adc9713e64a = { 0xAE57C0DEu, 0x7FFFFFFF, 5, 6, (char*)_ae_slit_21e31adc9713e64a_bytes };
static const char _ae_slit_b17eeef9480d2491_bytes[] = "/home";
static const _AeStaticStr _ae_slit_b17eeef9480d2491 = { 0xAE57C0DEu, 0x7FFFFFFF, 5, 6, (char*)_ae_slit_b17eeef9480d2491_bytes };
static const char _ae_slit_d3a650f26a3c0517_bytes[] = "/about";
static const _AeStaticStr _ae_slit_d3a650f26a3c0517 = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_d3a650f26a3c0517_bytes };
static const char _ae_slit_b3a2e91c9ce83659_bytes[] = "/docs";
static const _AeStaticStr _ae_slit_b3a2e91c9ce83659 = { 0xAE57C0DEu, 0x7FFFFFFF, 5, 6, (char*)_ae_slit_b3a2e91c9ce83659_bytes };
typedef struct { const char* _0; const char* _1; } _tuple_string_string;
typedef struct { void* _0; const char* _1; } _tuple_ptr_string;

/* Ownership of composite values (#2921): retain and drop every part. */
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_string_string(_tuple_string_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_string_string(_tuple_string_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_string_string(_tuple_string_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_ptr_string(_tuple_ptr_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_ptr_string(_tuple_ptr_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_ptr_string(_tuple_ptr_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_retain_arr5_str(const char** p);
static inline AETHER_MAYBE_UNUSED void _ae_drop_arr5_str(const char** p);
static inline AETHER_MAYBE_UNUSED void _ae_publish_arr5_str(const char** p);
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
static inline AETHER_MAYBE_UNUSED void _ae_retain_arr5_str(const char** p) {
  for (int _i = 0; _i < 5; _i++) {
    p[_i] = aether_uniform_heap_str(p[_i], 0);
  }
}
static inline AETHER_MAYBE_UNUSED void _ae_drop_arr5_str(const char** p) {
  for (int _i = 0; _i < 5; _i++) {
    aether_heap_str_free(p[_i]); p[_i] = (const char*)0;
  }
}
static inline AETHER_MAYBE_UNUSED void _ae_publish_arr5_str(const char** p) {
  for (int _i = 0; _i < 5; _i++) {
    aether_string_publish(p[_i]);
  }
}
static AETHER_MAYBE_UNUSED void _ae_drop_unwind_arr5_str(const void* p) {
    _ae_drop_arr5_str((const char**)(void*)p);
}
static AETHER_MAYBE_UNUSED void _ae_cell_release_arr5_str(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _ae_drop_arr5_str((const char**)(void*)cell); free(h); }
}

/* Counted slice buffers (#3568): each element type's drop and copy. */
static AETHER_MAYBE_UNUSED void _ae_scopy_str(void* p) {
    (*(const char**)p) = aether_uniform_heap_str((*(const char**)p), 0);
}
static AETHER_MAYBE_UNUSED void _ae_spub_str(void* p) {
    (void)p;
    aether_string_publish((*(const char**)p));
}
static AETHER_MAYBE_UNUSED const AetherSliceOps _ae_sops_str = {_aether_string_drop_unwind, _ae_scopy_str, _ae_spub_str};
static const int ae_const_sort_CIURA[] = {1, 4, 10, 23, 57, 132, 301, 701};
// Forward declarations
static inline AETHER_MAYBE_UNUSED _tuple_string_string list_get_string(void*, int);
static inline AETHER_MAYBE_UNUSED _tuple_string_string map_get_string(void*, const char*);
static inline AETHER_MAYBE_UNUSED _tuple_ptr_string map_keys(void*);
static inline AETHER_MAYBE_UNUSED int map_keys_size(void*);
static inline AETHER_MAYBE_UNUSED const char* map_keys_get(void*, int);
static inline AETHER_MAYBE_UNUSED void* set_new(void);
static inline AETHER_MAYBE_UNUSED int set_add(void*, const char*);
static inline AETHER_MAYBE_UNUSED int set_size(void*);
static inline AETHER_MAYBE_UNUSED void set_free(void*);
static AETHER_MAYBE_UNUSED int sort_first_gap(int);
static inline AETHER_MAYBE_UNUSED int sort_next_gap(int);
static inline AETHER_MAYBE_UNUSED void sort_unbounded(const char*);
static AETHER_MAYBE_UNUSED void sort_strings(AetherSlice);
static inline AETHER_MAYBE_UNUSED void mem_swap_ptrs(void*, int, int);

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

// Extern C function: aether_set_new
void* aether_set_new(void);

// Extern C function: aether_set_add
int aether_set_add(void*, const char*);

// Extern C function: aether_set_has
int aether_set_has(void*, const char*);

// Extern C function: aether_set_remove
void aether_set_remove(void*, const char*);

// Extern C function: aether_set_size
int aether_set_size(void*);

// Extern C function: aether_set_clear
void aether_set_clear(void*);

// Extern C function: aether_set_free
void aether_set_free(void*);

// Extern C function: aether_set_items_raw
void* aether_set_items_raw(void*);

// Extern C function: aether_set_items_free
void aether_set_items_free(void*);

// Extern C function: map_keys_size_raw
int map_keys_size_raw(void*);

// Extern C function: map_keys_get_raw
const char* map_keys_get_raw(void*, int);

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
static void _ae_defer_2(const void* _ae_p);
static void _ae_defer_3(const void* _ae_p);
// Import: std.list
// Import: std.map
// Import: std.set
// Import: std.sort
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

#line 93 "std/map/module.ae"
static inline AETHER_MAYBE_UNUSED _tuple_ptr_string map_keys(void* map) {
#line 94 "std/map/module.ae"
if (map == NULL) {
        {
#line 95 "std/map/module.ae"
            {
                _tuple_ptr_string _ae_builder_ret = (_tuple_ptr_string){NULL, ((const char*)&_ae_slit_0b26e6e9c6c16f32)};
#line 95 "std/map/module.ae"
#line 95 "std/map/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 97 "std/map/module.ae"
void* k = map_keys_raw(map);
#line 98 "std/map/module.ae"
if (k == NULL) {
        {
#line 99 "std/map/module.ae"
            {
                _tuple_ptr_string _ae_builder_ret = (_tuple_ptr_string){NULL, ((const char*)&_ae_slit_b9e086e32551d9d4)};
#line 99 "std/map/module.ae"
#line 99 "std/map/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 101 "std/map/module.ae"
    {
        _tuple_ptr_string _ae_builder_ret = (_tuple_ptr_string){k, ((const char*)&_ae_slit_cbf29ce484222325)};
#line 101 "std/map/module.ae"
#line 101 "std/map/module.ae"
        return _ae_builder_ret;
    }
}

#line 119 "std/map/module.ae"
static inline AETHER_MAYBE_UNUSED int map_keys_size(void* keys) {
#line 120 "std/map/module.ae"
if (keys == NULL) {
        {
#line 121 "std/map/module.ae"
            {
                int _ae_builder_ret = 0;
#line 121 "std/map/module.ae"
#line 121 "std/map/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 123 "std/map/module.ae"
    {
        int _ae_builder_ret = map_keys_size_raw(keys);
#line 123 "std/map/module.ae"
#line 123 "std/map/module.ae"
        return _ae_builder_ret;
    }
}

#line 129 "std/map/module.ae"
static inline AETHER_MAYBE_UNUSED const char* map_keys_get(void* keys, int index) {
#line 130 "std/map/module.ae"
if (keys == NULL) {
        {
#line 131 "std/map/module.ae"
            {
                const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 131 "std/map/module.ae"
#line 131 "std/map/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 133 "std/map/module.ae"
if ((index < 0) || (index >= map_keys_size_raw(keys))) {
        {
#line 134 "std/map/module.ae"
            {
                const char* _ae_builder_ret = ((const char*)&_ae_slit_cbf29ce484222325);
#line 134 "std/map/module.ae"
#line 134 "std/map/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 136 "std/map/module.ae"
    {
        const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(map_keys_get_raw(keys, index)), 0);
#line 136 "std/map/module.ae"
#line 136 "std/map/module.ae"
        return _ae_builder_ret;
    }
}

#line 52 "std/set/module.ae"
static inline AETHER_MAYBE_UNUSED void* set_new(void) {
#line 53 "std/set/module.ae"
    {
        void* _ae_builder_ret = aether_set_new();
#line 53 "std/set/module.ae"
#line 53 "std/set/module.ae"
        return _ae_builder_ret;
    }
}

#line 60 "std/set/module.ae"
static inline AETHER_MAYBE_UNUSED int set_add(void* set, const char* item) {
#line 61 "std/set/module.ae"
    {
        int _ae_builder_ret = (aether_set_add(set, item) == 1);
#line 61 "std/set/module.ae"
#line 61 "std/set/module.ae"
        return _ae_builder_ret;
    }
}

#line 97 "std/set/module.ae"
static inline AETHER_MAYBE_UNUSED int set_size(void* set) {
#line 98 "std/set/module.ae"
    {
        int _ae_builder_ret = aether_set_size(set);
#line 98 "std/set/module.ae"
#line 98 "std/set/module.ae"
        return _ae_builder_ret;
    }
}

#line 107 "std/set/module.ae"
static inline AETHER_MAYBE_UNUSED void set_free(void* set) {
#line 108 "std/set/module.ae"
aether_set_free(set);
}

// Import: std.string
// Import: std.mem
#line 46 "std/sort/module.ae"
static AETHER_MAYBE_UNUSED int sort_first_gap(int n) {
#line 47 "std/sort/module.ae"
int gap = 1;
#line 48 "std/sort/module.ae"
int idx = 0;
while ((idx < 8) && (ae_const_sort_CIURA[aether_array_index((int64_t)(idx), 8, "std/sort/module.ae", 49)] < n)) {
        {
#line 50 "std/sort/module.ae"
gap = ae_const_sort_CIURA[aether_array_index((int64_t)(idx), 8, "std/sort/module.ae", 50)];
#line 51 "std/sort/module.ae"
idx = (idx + 1);
        }
    }
while (gap < (n / 2)) {
        {
#line 54 "std/sort/module.ae"
gap = (gap * 9 / 4);
        }
    }
#line 56 "std/sort/module.ae"
    {
        int _ae_builder_ret = gap;
#line 56 "std/sort/module.ae"
#line 56 "std/sort/module.ae"
        return _ae_builder_ret;
    }
}

#line 60 "std/sort/module.ae"
static inline AETHER_MAYBE_UNUSED int sort_next_gap(int gap) {
#line 61 "std/sort/module.ae"
if (gap == 1) {
        {
#line 62 "std/sort/module.ae"
            {
                int _ae_builder_ret = 0;
#line 62 "std/sort/module.ae"
#line 62 "std/sort/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 64 "std/sort/module.ae"
int next = (gap * 4 / 9);
#line 65 "std/sort/module.ae"
if (next < 1) {
        {
#line 66 "std/sort/module.ae"
            {
                int _ae_builder_ret = 1;
#line 66 "std/sort/module.ae"
#line 66 "std/sort/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 68 "std/sort/module.ae"
    {
        int _ae_builder_ret = next;
#line 68 "std/sort/module.ae"
#line 68 "std/sort/module.ae"
        return _ae_builder_ret;
    }
}

#line 72 "std/sort/module.ae"
static inline AETHER_MAYBE_UNUSED void sort_unbounded(const char* fname) {
#line 73 "std/sort/module.ae"
    aether_panic_capture_stack();
    aether_panic_owned(_aether_interp("sort.%s: the slice has no bound (.len -1); give it one, as `(p as T[])[0..n]`", (const void*)(fname)), aether_unwind_free_str);
}

#line 324 "std/sort/module.ae"
static AETHER_MAYBE_UNUSED void sort_strings__aether_view(AetherSlice xs) {
#line 325 "std/sort/module.ae"
int n = (aether_slice_len_int(xs));
#line 326 "std/sort/module.ae"
if (n < 0) {
        {
#line 327 "std/sort/module.ae"
sort_unbounded(((const char*)&_ae_slit_80eb3bb1f9097d11));
        }
    }
#line 329 "std/sort/module.ae"
if (n < 2) {
        {
#line 330 "std/sort/module.ae"
            return;
        }
    }
#line 334 "std/sort/module.ae"
void* base = ((void*)(((const char**)(xs).ptr)));
#line 335 "std/sort/module.ae"
int gap = sort_first_gap(n);
    int i = 0;
    int j = 0;
while (gap >= 1) {
        {
#line 337 "std/sort/module.ae"
i = gap;
while (i < n) {
                {
#line 339 "std/sort/module.ae"
j = i;
while ((j >= gap) && (string_compare((*(const char**)aether_slice_view_at(xs, (int64_t)((j - gap)), sizeof(const char*))), (*(const char**)aether_slice_view_at(xs, (int64_t)(j), sizeof(const char*)))) > 0)) {
                        {
#line 341 "std/sort/module.ae"
mem_swap_ptrs(base, (j - gap), j);
#line 342 "std/sort/module.ae"
j = (j - gap);
                        }
                    }
#line 344 "std/sort/module.ae"
i = (i + 1);
                }
            }
#line 346 "std/sort/module.ae"
gap = sort_next_gap(gap);
        }
    }
}

#line 324 "std/sort/module.ae"
static AETHER_MAYBE_UNUSED void sort_strings(AetherSlice xs) {
    if (xs.len == AETHER_SLICE_UNBOUNDED) { sort_strings__aether_view(xs); return; }
#line 325 "std/sort/module.ae"
int n = (aether_slice_len_int(xs));
#line 326 "std/sort/module.ae"
if (n < 0) {
        {
#line 327 "std/sort/module.ae"
sort_unbounded(((const char*)&_ae_slit_80eb3bb1f9097d11));
        }
    }
#line 329 "std/sort/module.ae"
if (n < 2) {
        {
#line 330 "std/sort/module.ae"
            return;
        }
    }
#line 334 "std/sort/module.ae"
void* base = ((void*)(((const char**)(xs).ptr)));
#line 335 "std/sort/module.ae"
int gap = sort_first_gap(n);
    int i = 0;
    int j = 0;
while (gap >= 1) {
        {
#line 337 "std/sort/module.ae"
i = gap;
while (i < n) {
                {
#line 339 "std/sort/module.ae"
j = i;
while ((j >= gap) && (string_compare((*(const char**)aether_slice_at(xs, (int64_t)((j - gap)), sizeof(const char*), "std/sort/module.ae", 340)), (*(const char**)aether_slice_at(xs, (int64_t)(j), sizeof(const char*), "std/sort/module.ae", 340))) > 0)) {
                        {
#line 341 "std/sort/module.ae"
mem_swap_ptrs(base, (j - gap), j);
#line 342 "std/sort/module.ae"
j = (j - gap);
                        }
                    }
#line 344 "std/sort/module.ae"
i = (i + 1);
                }
            }
#line 346 "std/sort/module.ae"
gap = sort_next_gap(gap);
        }
    }
}

#line 287 "std/mem/module.ae"
static inline AETHER_MAYBE_UNUSED void mem_swap_ptrs(void* p, int i, int j) {
aether_mem_swap_ptrs(p, i, j);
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
    
    const char* t = NULL;
    const char* city = NULL;
    const char* c = NULL;
    aether_unwind_track_str_place((const void*)&t, NULL);
    aether_unwind_track_str_place((const void*)&city, NULL);
    aether_unwind_track_str_place((const void*)&c, NULL);
void* _ae_cc0; const char* _ae_ck1; void* _ae_cv2; void* _ae_cc3; const char* _ae_ck4; void* _ae_cv5; void* _ae_cc6; const char* _ae_ck7; void* _ae_cv8; char* _ae_ad_3; int _ae_ad_3_j; _tuple_string_string _ae_ad_r9; char* _ae_ad_4; int _ae_ad_4_j; int _ae_ad_r10;     {
#line 23 "examples/01-language/12-collections.ae"
void* tasks = list_new();
#line 24 "examples/01-language/12-collections.ae"
        void* _ae_dfc0[1] = { (void*)&tasks }; int _ae_dt0 = aether_unwind_track((const void*)_ae_dfc0, _ae_defer_0);
        (void)_ae_dt0;
#line 25 "examples/01-language/12-collections.ae"
list_add((void*)(tasks), (void*)((const char*)&_ae_slit_b93a12b0d06caefc));
#line 26 "examples/01-language/12-collections.ae"
list_add((void*)(tasks), (void*)((const char*)&_ae_slit_f9e6e6ef197c2b25));
#line 27 "examples/01-language/12-collections.ae"
list_add((void*)(tasks), (void*)((const char*)&_ae_slit_46f06218e29ed3df));
#line 28 "examples/01-language/12-collections.ae"
list_remove(tasks, 1);
#line 29 "examples/01-language/12-collections.ae"
        {
#line 29 "examples/01-language/12-collections.ae"
int i = 0;
#line 29 "examples/01-language/12-collections.ae"
            for (; (i < list_size(tasks)); (++(i))) {
                {
#line 30 "examples/01-language/12-collections.ae"
                    _tuple_string_string _ae_tup0 = list_get_string(tasks, i);
                    { const char* _ae_tmp_old = t; t = _ae_tup0._0; aether_heap_str_free(_ae_tmp_old); }
                    if (_ae_tup0._1) aether_heap_str_free(_ae_tup0._1);
#line 31 "examples/01-language/12-collections.ae"
_aether_interp_print("task %d: %s\n", (int)i, (const void*)(t));
                }
            }
        }
#line 35 "examples/01-language/12-collections.ae"
void* capitals = map_new();
#line 36 "examples/01-language/12-collections.ae"
        void* _ae_dfc1[1] = { (void*)&capitals }; int _ae_dt1 = aether_unwind_track((const void*)_ae_dfc1, _ae_defer_1);
        (void)_ae_dt1;
#line 37 "examples/01-language/12-collections.ae"
(_ae_cc0 = (void*)(capitals), _ae_ck1 = (const char*)(((const char*)&_ae_slit_197fa224d16dfb3a)), _ae_cv2 = (void*)((const char*)&_ae_slit_cbb57d0e13c03ee0), _aether_map_put_adopted(_ae_cc0, _ae_ck1, _ae_cv2));
#line 38 "examples/01-language/12-collections.ae"
(_ae_cc3 = (void*)(capitals), _ae_ck4 = (const char*)(((const char*)&_ae_slit_79314939aba9dabb)), _ae_cv5 = (void*)((const char*)&_ae_slit_e63f99e3c28d9599), _aether_map_put_adopted(_ae_cc3, _ae_ck4, _ae_cv5));
#line 39 "examples/01-language/12-collections.ae"
(_ae_cc6 = (void*)(capitals), _ae_ck7 = (const char*)(((const char*)&_ae_slit_0a527319d880b443)), _ae_cv8 = (void*)((const char*)&_ae_slit_3d0292b47fe62b70), _aether_map_put_adopted(_ae_cc6, _ae_ck7, _ae_cv8));
#line 40 "examples/01-language/12-collections.ae"
        _tuple_string_string _ae_tup1 = map_get_string(capitals, ((const char*)&_ae_slit_79314939aba9dabb));
        { const char* _ae_tmp_old = city; city = _ae_tup1._0; aether_heap_str_free(_ae_tmp_old); }
        if (_ae_tup1._1) aether_heap_str_free(_ae_tup1._1);
#line 41 "examples/01-language/12-collections.ae"
{ const char* _ae_ad_0 = (const char*)(city); int _ae_ad_1 = (int)(map_has(capitals, ((const char*)&_ae_slit_21e31adc9713e64a))); int _ae_ad_2 = (int)(map_size(capitals)); _aether_interp_print("Japan: %s, has Chile: %d, size %d\n", (const void*)(_ae_ad_0), (int)_ae_ad_1, (int)_ae_ad_2); };
#line 43 "examples/01-language/12-collections.ae"
        _tuple_ptr_string _ae_tup2 = map_keys(capitals);
        void* keys = _ae_tup2._0;
        if (_ae_tup2._1) aether_heap_str_free(_ae_tup2._1);
#line 44 "examples/01-language/12-collections.ae"
AetherSlice countries = aether_slice_alloc((int64_t)(map_keys_size(keys)), sizeof(const char*), &_ae_sops_str);
        (void)countries;
        void* _ae_dfc2[1] = { (void*)&countries }; int _ae_dt2 = aether_slice_journal((const void*)_ae_dfc2, *(AetherSlice*)&countries, _ae_defer_2);
        (void)_ae_dt2;
#line 45 "examples/01-language/12-collections.ae"
        {
#line 45 "examples/01-language/12-collections.ae"
int i = 0;
#line 45 "examples/01-language/12-collections.ae"
            for (; (i < (aether_slice_len_int(countries))); (++(i))) {
                {
#line 46 "examples/01-language/12-collections.ae"
                    { const char** _ae_ep = &((*(const char**)aether_slice_at(countries, (int64_t)(i), sizeof(const char*), "examples/01-language/12-collections.ae", 46)));
                    { const char* _ae_old = (*_ae_ep); (*_ae_ep) = (const char*)(map_keys_get(keys, i));
    aether_string_publish((*_ae_ep));
    aether_heap_str_free(_ae_old); _ae_old = (const char*)0;
                    }
                    }
                }
            }
        }
#line 48 "examples/01-language/12-collections.ae"
map_keys_free(keys);
#line 49 "examples/01-language/12-collections.ae"
sort_strings(countries);
#line 50 "examples/01-language/12-collections.ae"
        {
#line 50 "examples/01-language/12-collections.ae"
int i = 0;
#line 50 "examples/01-language/12-collections.ae"
            for (; (i < (aether_slice_len_int(countries))); (++(i))) {
                {
#line 51 "examples/01-language/12-collections.ae"
                    _tuple_string_string _ae_tup3 = (_ae_ad_3 = (char*)aether_uniform_heap_str((const char*)((*(const char**)aether_slice_at(countries, (int64_t)(i), sizeof(const char*), "examples/01-language/12-collections.ae", 51))), 0), _ae_ad_3_j = aether_unwind_track_str_place((const void*)&_ae_ad_3, NULL), _ae_ad_r9 = map_get_string(capitals, _ae_ad_3), aether_unwind_forget_tok(_ae_ad_3_j, (const void*)&_ae_ad_3), aether_heap_str_free(_ae_ad_3), _ae_ad_r9);
                    { const char* _ae_tmp_old = c; c = _ae_tup3._0; aether_heap_str_free(_ae_tmp_old); }
                    if (_ae_tup3._1) aether_heap_str_free(_ae_tup3._1);
#line 52 "examples/01-language/12-collections.ae"
_aether_interp_print("%s -> %s\n", (const void*)((*(const char**)aether_slice_at(countries, (int64_t)(i), sizeof(const char*), "examples/01-language/12-collections.ae", 52))), (const void*)(c));
                }
            }
        }
#line 56 "examples/01-language/12-collections.ae"
void* seen = set_new();
#line 57 "examples/01-language/12-collections.ae"
        void* _ae_dfc3[1] = { (void*)&seen }; int _ae_dt3 = aether_unwind_track((const void*)_ae_dfc3, _ae_defer_3);
        (void)_ae_dt3;
#line 58 "examples/01-language/12-collections.ae"
const char* visits[5] = {((const char*)&_ae_slit_b17eeef9480d2491), ((const char*)&_ae_slit_d3a650f26a3c0517), ((const char*)&_ae_slit_b17eeef9480d2491), ((const char*)&_ae_slit_b3a2e91c9ce83659), ((const char*)&_ae_slit_d3a650f26a3c0517)};
        (void)visits;
#line 59 "examples/01-language/12-collections.ae"
        {
#line 59 "examples/01-language/12-collections.ae"
int i = 0;
#line 59 "examples/01-language/12-collections.ae"
            for (; (i < (5)); (++(i))) {
                {
#line 60 "examples/01-language/12-collections.ae"
if ((_ae_ad_4 = (char*)aether_uniform_heap_str((const char*)(visits[aether_array_index((int64_t)(i), 5, "examples/01-language/12-collections.ae", 60)]), 0), _ae_ad_4_j = aether_unwind_track_str_place((const void*)&_ae_ad_4, NULL), _ae_ad_r10 = set_add(seen, _ae_ad_4), aether_unwind_forget_tok(_ae_ad_4_j, (const void*)&_ae_ad_4), aether_heap_str_free(_ae_ad_4), _ae_ad_r10)) {
                        {
#line 61 "examples/01-language/12-collections.ae"
_aether_interp_print("first visit to %s\n", (const void*)(visits[aether_array_index((int64_t)(i), 5, "examples/01-language/12-collections.ae", 61)]));
                        }
                    }
                }
            }
        }
#line 64 "examples/01-language/12-collections.ae"
_aether_interp_print("%d distinct pages\n", (int)set_size(seen));
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt3, (const void*)_ae_dfc3);
#line 57 "examples/01-language/12-collections.ae"
set_free(seen);
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt2, (const void*)_ae_dfc2);
#line 44 "examples/01-language/12-collections.ae"
aether_slice_release((AetherSlice*)&(countries));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt1, (const void*)_ae_dfc1);
#line 36 "examples/01-language/12-collections.ae"
map_free(capitals);
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt0, (const void*)_ae_dfc0);
#line 24 "examples/01-language/12-collections.ae"
list_free(tasks);
        }
    }
    /* deferred */ aether_unwind_forget((const void*)&c); aether_heap_str_free(c); c = NULL;
    /* deferred */ aether_unwind_forget((const void*)&city); aether_heap_str_free(city); city = NULL;
    /* deferred */ aether_unwind_forget((const void*)&t); aether_heap_str_free(t); t = NULL;
    return aether_main_status(0);
}

// Deferred statements a panic runs (#2923)
static void _ae_defer_0(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* tasks; memcpy(&tasks, _ae_c[0], sizeof(tasks));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&tasks, sizeof(tasks) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 24 "examples/01-language/12-collections.ae"
list_free(tasks);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
static void _ae_defer_1(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* capitals; memcpy(&capitals, _ae_c[0], sizeof(capitals));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&capitals, sizeof(capitals) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 36 "examples/01-language/12-collections.ae"
map_free(capitals);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
static void _ae_defer_2(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    AetherSlice countries; memcpy(&countries, _ae_c[0], sizeof(countries));
#line 44 "examples/01-language/12-collections.ae"
aether_slice_release((AetherSlice*)&(countries));
    memcpy(_ae_c[0], &countries, sizeof(countries));
}
static void _ae_defer_3(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* seen; memcpy(&seen, _ae_c[0], sizeof(seen));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&seen, sizeof(seen) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 57 "examples/01-language/12-collections.ae"
set_free(seen);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
