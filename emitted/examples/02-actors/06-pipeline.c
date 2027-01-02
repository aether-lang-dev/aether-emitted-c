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

#include <stdatomic.h>

// Aether runtime libraries
#include "actor_state_machine.h"
#include "aether_send_message.h"
#include "aether_actor_thread.h"
#include "multicore_scheduler.h"
#include "aether_cpu_detect.h"
#include "aether_optimization_config.h"
#include "aether_bounds_check.h"
#include "aether_runtime_types.h"
#include "aether_compiler.h"

#define AETHER_STATE_LOAD(f) atomic_load_explicit(&(f), memory_order_relaxed)
static inline AETHER_MAYBE_UNUSED void aether_state_store32(atomic_int* f, int v) {
    atomic_store_explicit(f, v, memory_order_release);
}
static inline AETHER_MAYBE_UNUSED void aether_state_store64(_Atomic int64_t* f, int64_t v) {
    atomic_store_explicit(f, v, memory_order_release);
}
static inline AETHER_MAYBE_UNUSED int aether_state_step32(atomic_int* f, int d, int post) {
    int o = atomic_load_explicit(f, memory_order_relaxed);
    int n = (int)((unsigned int)o + (unsigned int)d);
    atomic_store_explicit(f, n, memory_order_release);
    return post ? o : n;
}
static inline AETHER_MAYBE_UNUSED int64_t aether_state_step64(_Atomic int64_t* f, int64_t d, int post) {
    int64_t o = atomic_load_explicit(f, memory_order_relaxed);
    int64_t n = (int64_t)((uint64_t)o + (uint64_t)d);
    atomic_store_explicit(f, n, memory_order_release);
    return post ? o : n;
}

/* current_core_id and friends are reached through calls, never named:
   the TLS model differs between the shipped archive and the user's
   compiler on MinGW, and a call has one ABI either way (#1751). */

// Benchmark timing function
static inline AETHER_MAYBE_UNUSED uint64_t rdtsc() {
#if defined(_MSC_VER) && (defined(_M_X64) || defined(_M_IX86))
    return __rdtsc();
#elif defined(__x86_64__) || defined(__i386__)
    unsigned int lo, hi;
    __asm__ __volatile__ ("rdtsc" : "=a" (lo), "=d" (hi));
    return ((uint64_t)hi << 32) | lo;
#elif (defined(__aarch64__) || defined(__arm__)) && defined(__unix__)
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + ts.tv_nsec;
#elif defined(__EMSCRIPTEN__)
    return (uint64_t)(emscripten_get_now() * 1000000.0);
#else
    return 0;
#endif
}
#include <stddef.h>
static AETHER_MAYBE_UNUSED void _aether_release_closure_buf(void* p) { if (p) _aether_closure_env_release(((_AeClosure*)p)->env); }
static AETHER_MAYBE_UNUSED void _aether_release_string_buf(void* p) { if (p && *(const char**)p) aether_heap_str_free(*(const char**)p); }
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
static const char _ae_slit_61074bca51aa180a_bytes[] = "invalid integer";
static const _AeStaticStr _ae_slit_61074bca51aa180a = { 0xAE57C0DEu, 0x7FFFFFFF, 15, 16, (char*)_ae_slit_61074bca51aa180a_bytes };
static const char _ae_slit_af63ae4c86019e62_bytes[] = "3";
static const _AeStaticStr _ae_slit_af63ae4c86019e62 = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63ae4c86019e62_bytes };
static const char _ae_slit_07c59407b48eb271_bytes[] = " 4";
static const _AeStaticStr _ae_slit_07c59407b48eb271 = { 0xAE57C0DEu, 0x7FFFFFFF, 2, 3, (char*)_ae_slit_07c59407b48eb271_bytes };
static const char _ae_slit_af63f54c86021707_bytes[] = "x";
static const _AeStaticStr _ae_slit_af63f54c86021707 = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63f54c86021707_bytes };
static const char _ae_slit_07eb0a07b4ae9730_bytes[] = "5 ";
static const _AeStaticStr _ae_slit_07eb0a07b4ae9730 = { 0xAE57C0DEu, 0x7FFFFFFF, 2, 3, (char*)_ae_slit_07eb0a07b4ae9730_bytes };
static const char _ae_slit_07f89207b4ba08a4_bytes[] = "10";
static const _AeStaticStr _ae_slit_07f89207b4ba08a4 = { 0xAE57C0DEu, 0x7FFFFFFF, 2, 3, (char*)_ae_slit_07f89207b4ba08a4_bytes };
typedef struct Parser Parser;
typedef struct Squarer Squarer;
typedef struct Collector Collector;
typedef struct { int _0; const char* _1; } _tuple_int_string;

/* Ownership of composite values (#2921): retain and drop every part. */
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_int_string(_tuple_int_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_int_string(_tuple_int_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_int_string(_tuple_int_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_retain_arr5_str(const char** p);
static inline AETHER_MAYBE_UNUSED void _ae_drop_arr5_str(const char** p);
static inline AETHER_MAYBE_UNUSED void _ae_publish_arr5_str(const char** p);
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_int_string(_tuple_int_string* p) {
    p->_1 = aether_uniform_heap_str(p->_1, 0);
}
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_int_string(_tuple_int_string* p) {
    aether_heap_str_free(p->_1); p->_1 = (const char*)0;
}
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_int_string(_tuple_int_string* p) {
    aether_string_publish(p->_1);
}
static AETHER_MAYBE_UNUSED void _ae_drop_unwind__tuple_int_string(const void* p) {
    _ae_drop__tuple_int_string((_tuple_int_string*)(void*)p);
}
static AETHER_MAYBE_UNUSED void _ae_cell_release__tuple_int_string(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _ae_drop__tuple_int_string((_tuple_int_string*)(void*)cell); free(h); }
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
// Forward declarations
static inline AETHER_MAYBE_UNUSED _tuple_int_string string_to_int(const char*);
struct Parser* spawn_Parser(int preferred_core);
struct Squarer* spawn_Squarer(int preferred_core);
struct Collector* spawn_Collector(int preferred_core);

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


static void _aether_release_message(int type, void* payload);
// Message: Connect (1 fields)
typedef struct Connect {
    int _message_id;
    void* next;
} Connect;

// Type-specific memory pool for Connect
// DECLARE_TYPE_POOL(Connect)
// DECLARE_TLS_POOL(Connect)

// Message: Line (1 fields)
typedef struct Line {
    int _message_id;
    const char* text;
} Line;

extern void string_release(const char*);
static inline void _aether_msg_release_Line(Line* m) {
    if (!m) return;
    aether_heap_str_free(m->text); m->text = (const char*)0;
}

// Type-specific memory pool for Line
// DECLARE_TYPE_POOL(Line)
// DECLARE_TLS_POOL(Line)

// Message: Number (1 fields)
typedef struct Number {
    int _message_id;
    intptr_t value;
} Number;

// Type-specific memory pool for Number
// DECLARE_TYPE_POOL(Number)
// DECLARE_TLS_POOL(Number)

// Message: Total (0 fields)
typedef struct Total {
    int _message_id;
} Total;

// Type-specific memory pool for Total
// DECLARE_TYPE_POOL(Total)
// DECLARE_TLS_POOL(Total)

// Message: Rejected (0 fields)
typedef struct Rejected {
    int _message_id;
} Rejected;

// Type-specific memory pool for Rejected
// DECLARE_TYPE_POOL(Rejected)
// DECLARE_TLS_POOL(Rejected)

// Import: std.string
#ifdef _MSC_VER
__declspec(align(64))
#endif
typedef struct
#if defined(__GNUC__) || defined(__clang__)
__attribute__((aligned(64)))
#endif
Parser {
    ActorBase _aether_base;
    
    void* next;
    atomic_int rejected;
    AetherMsgInline _aether_step_inline;
} Parser;
static void _aether_state_drop_Parser(void* _ae_p) {
    Parser* self = (Parser*)_ae_p;
    (void)self;
}

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(offsetof(Parser, _aether_base) == 0,
               "Parser's ActorBase must be its first member");
#endif

static AETHER_HOT void Parser_handle_Connect(Parser* self, void* _ae_msg_data) {
    Connect* _ae_pattern = (Connect*)_ae_msg_data;
    void* n = _ae_pattern->next;
#line 44 "examples/02-actors/06-pipeline.ae"
self->next = n;
}

static AETHER_HOT void Parser_handle_Line(Parser* self, void* _ae_msg_data) {
    Line* _ae_pattern = (Line*)_ae_msg_data;
    const char* text = _ae_pattern->text;
    const char* err = NULL;
    aether_unwind_track_str_place((const void*)&err, NULL);
char* _ae_ad_0; int _ae_ad_0_j; _tuple_int_string _ae_ad_r0; 
#line 47 "examples/02-actors/06-pipeline.ae"
    _tuple_int_string _ae_tup0 = (_ae_ad_0 = (char*)(aether_string_adopt(string_trim(text))), _ae_ad_0_j = aether_unwind_track_str_place((const void*)&_ae_ad_0, NULL), _ae_ad_r0 = string_to_int(_ae_ad_0), aether_unwind_forget_tok(_ae_ad_0_j, (const void*)&_ae_ad_0), aether_heap_str_free(_ae_ad_0), _ae_ad_r0);
    int v = _ae_tup0._0; (void)v;
    { const char* _ae_tmp_old = err; err = _ae_tup0._1; aether_heap_str_free(_ae_tmp_old); }
#line 48 "examples/02-actors/06-pipeline.ae"
if (string_equals(err, ((const char*)&_ae_slit_cbf29ce484222325))) {
        {
#line 49 "examples/02-actors/06-pipeline.ae"
{ void* _ae_to = (void*)(self->next); Message _ae_imsg = {2, 0, v, NULL, {NULL, 0, 0}}; ActorBase* _ae_send_target = (ActorBase*)_aether_send_target(_ae_to, "null_actor_send: send to a null actor reference at " "examples/02-actors/06-pipeline.ae" ":49:17"); { int _ae_cid = aether_core_id_get(); if (_ae_cid >= 0 && _ae_cid == _ae_send_target->assigned_core) { scheduler_send_local(_ae_send_target, _ae_imsg); } else { scheduler_send_remote(_ae_send_target, _ae_imsg, _ae_cid); } } };
        }
#line 50 "examples/02-actors/06-pipeline.ae"
    } else {
        {
#line 51 "examples/02-actors/06-pipeline.ae"
aether_state_store32(&self->rejected, (AETHER_STATE_LOAD(self->rejected) + 1));
        }
    }
    /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
}

static AETHER_HOT void Parser_handle_Rejected(Parser* self, void* _ae_msg_data) {
    Rejected* _ae_pattern = (Rejected*)_ae_msg_data; (void)_ae_pattern;
#line 55 "examples/02-actors/06-pipeline.ae"
    { int _ae_reply_val = (int)(AETHER_STATE_LOAD(self->rejected)); scheduler_reply_value((ActorBase*)self, &_ae_reply_val, sizeof(_ae_reply_val), NULL, AETHER_REPLY_NUMBER(int), 0); }
}

typedef void (*Parser_MessageHandler)(Parser*, void*);
static Parser_MessageHandler Parser_handlers[256] = {0};
static int Parser_handlers_initialized = 0;

static AETHER_MAYBE_UNUSED void _aether_init_handlers_Parser(Parser* self) {
    if (Parser_handlers_initialized) return;
    Parser_handlers[0] = Parser_handle_Connect;
    Parser_handlers[1] = Parser_handle_Line;
    Parser_handlers[4] = Parser_handle_Rejected;
    Parser_handlers_initialized = 1;
}

void _aether_step_Parser(Parser* self) {
    aether_step_actor_set(self);
    Message msg;
    
    if (unlikely(!mailbox_receive(&self->_aether_base.mailbox, &msg))) {
        atomic_store_explicit(&self->_aether_base.active, 0, memory_order_relaxed);
        return;
    }
    if (msg._reply_slot) aether_reply_slot_set(msg._reply_slot);
    
    void* _ae_msg_data = aether_message_take_payload(&self->_aether_base, &msg, &self->_aether_step_inline);
    int _ae_msg_id = msg.type;
    
    #if AETHER_GCC_COMPAT && !defined(__EMSCRIPTEN__) && \
        !defined(__wasi__) && !defined(__wasm__)
    // COMPUTED GOTO DISPATCH - 15-30% faster than switch
    static void* dispatch_table[256] = {
        [0] = &&handle_Connect,
        [1] = &&handle_Line,
        [4] = &&handle_Rejected,
    };
    if (likely(_ae_msg_id >= 0 && _ae_msg_id < 256 && dispatch_table[_ae_msg_id])) {
        goto *dispatch_table[_ae_msg_id];
    }
    #else
    // MSVC: switch-case dispatch fallback
    switch (_ae_msg_id) {
    case 0: goto handle_Connect;
    case 1: goto handle_Line;
    case 4: goto handle_Rejected;
    default: break;
    }
    #endif
    aether_message_drop(&self->_aether_base, &msg);
    return;  // Unknown message type
    
    handle_Connect:
        self->_aether_base.step_payload = _ae_msg_data;
        self->_aether_base.step_type = _ae_msg_id;
        Parser_handle_Connect(self, _ae_msg_data);
        self->_aether_base.step_payload = NULL;
        aether_message_payload_done(_ae_msg_data, &self->_aether_step_inline);
        return;
    
    handle_Line:
        self->_aether_base.step_payload = _ae_msg_data;
        self->_aether_base.step_type = _ae_msg_id;
        Parser_handle_Line(self, _ae_msg_data);
        self->_aether_base.step_payload = NULL;
        _aether_msg_release_Line((Line*)_ae_msg_data);
        aether_message_payload_done(_ae_msg_data, &self->_aether_step_inline);
        return;
    
    handle_Rejected:
        if (unlikely(_ae_msg_data != NULL)) {
            self->_aether_base.step_payload = _ae_msg_data;
            self->_aether_base.step_type = _ae_msg_id;
            Parser_handle_Rejected(self, _ae_msg_data);
            self->_aether_base.step_payload = NULL;
        } else {
            Parser_handle_Rejected(self, _ae_msg_data);
        }
        aether_message_payload_done(_ae_msg_data, &self->_aether_step_inline);
        return;
    
}

Parser* spawn_Parser(int preferred_core) {
    // AETHER_SINGLE_CORE=1 forces all actors to core 0 (eliminates cross-core overhead)
    static _Atomic int _ae_single_core_cached = -1;
    int _ae_single_core = atomic_load_explicit(&_ae_single_core_cached, memory_order_relaxed);
    if (_ae_single_core < 0) {
        _ae_single_core = (getenv("AETHER_SINGLE_CORE") != NULL);
        atomic_store_explicit(&_ae_single_core_cached, _ae_single_core, memory_order_relaxed);
    }
    int core = (preferred_core >= 0) ? preferred_core : (_ae_single_core ? 0 : -1);
    Parser* actor = (Parser*)scheduler_spawn_actor(core, (void (*)(void*))_aether_step_Parser, sizeof(Parser));
    if (!actor) return NULL;
    
    actor->next = NULL;
    actor->rejected = 0;
    if (actor->_aether_base.destroy_state != _aether_state_drop_Parser)
        actor->_aether_base.destroy_state = _aether_state_drop_Parser;   /* #2528 */
    if (actor->_aether_base.release_message != _aether_release_message)
        actor->_aether_base.release_message = _aether_release_message;   /* #3142 */
    
    #if AETHER_HAS_THREADS
    if (actor->_aether_base.auto_process) {
        if (aether_actor_thread_start(&actor->_aether_base.thread, actor) != 0) {
            actor->_aether_base.thread = 0;
            actor->_aether_base.auto_process = 0;
        }
    }
    #endif
    scheduler_spawn_ready(&actor->_aether_base);
    
    return actor;
}

void _aether_send_Parser(Parser* actor, int type, int payload) {
    Message msg = {type, 0, payload, NULL};
    if (atomic_load_explicit(&actor->_aether_base.assigned_core, memory_order_relaxed) == aether_core_id_get()) {
        scheduler_send_local((ActorBase*)actor, msg);
    } else {
        scheduler_send_remote((ActorBase*)actor, msg, aether_core_id_get());
    }
}

#ifdef _MSC_VER
__declspec(align(64))
#endif
typedef struct
#if defined(__GNUC__) || defined(__clang__)
__attribute__((aligned(64)))
#endif
Squarer {
    ActorBase _aether_base;
    
    void* next;
    AetherMsgInline _aether_step_inline;
} Squarer;
static void _aether_state_drop_Squarer(void* _ae_p) {
    Squarer* self = (Squarer*)_ae_p;
    (void)self;
}

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(offsetof(Squarer, _aether_base) == 0,
               "Squarer's ActorBase must be its first member");
#endif

static AETHER_HOT void Squarer_handle_Connect(Squarer* self, void* _ae_msg_data) {
    Connect* _ae_pattern = (Connect*)_ae_msg_data;
    void* n = _ae_pattern->next;
#line 66 "examples/02-actors/06-pipeline.ae"
self->next = n;
}

static AETHER_HOT void Squarer_handle_Number(Squarer* self, void* _ae_msg_data) {
    Number* _ae_pattern = (Number*)_ae_msg_data;
    intptr_t value = _ae_pattern->value;
#line 69 "examples/02-actors/06-pipeline.ae"
{ void* _ae_to = (void*)(self->next); Message _ae_imsg = {2, 0, (value * value), NULL, {NULL, 0, 0}}; ActorBase* _ae_send_target = (ActorBase*)_aether_send_target(_ae_to, "null_actor_send: send to a null actor reference at " "examples/02-actors/06-pipeline.ae" ":69:13"); { int _ae_cid = aether_core_id_get(); if (_ae_cid >= 0 && _ae_cid == _ae_send_target->assigned_core) { scheduler_send_local(_ae_send_target, _ae_imsg); } else { scheduler_send_remote(_ae_send_target, _ae_imsg, _ae_cid); } } };
}

typedef void (*Squarer_MessageHandler)(Squarer*, void*);
static Squarer_MessageHandler Squarer_handlers[256] = {0};
static int Squarer_handlers_initialized = 0;

static AETHER_MAYBE_UNUSED void _aether_init_handlers_Squarer(Squarer* self) {
    if (Squarer_handlers_initialized) return;
    Squarer_handlers[0] = Squarer_handle_Connect;
    Squarer_handlers[2] = Squarer_handle_Number;
    Squarer_handlers_initialized = 1;
}

void _aether_step_Squarer(Squarer* self) {
    aether_step_actor_set(self);
    Message msg;
    
    if (unlikely(!mailbox_receive(&self->_aether_base.mailbox, &msg))) {
        atomic_store_explicit(&self->_aether_base.active, 0, memory_order_relaxed);
        return;
    }
    if (msg._reply_slot) aether_reply_slot_set(msg._reply_slot);
    
    void* _ae_msg_data = aether_message_take_payload(&self->_aether_base, &msg, &self->_aether_step_inline);
    int _ae_msg_id = msg.type;
    
    #if AETHER_GCC_COMPAT && !defined(__EMSCRIPTEN__) && \
        !defined(__wasi__) && !defined(__wasm__)
    // COMPUTED GOTO DISPATCH - 15-30% faster than switch
    static void* dispatch_table[256] = {
        [0] = &&handle_Connect,
        [2] = &&handle_Number,
    };
    if (likely(_ae_msg_id >= 0 && _ae_msg_id < 256 && dispatch_table[_ae_msg_id])) {
        goto *dispatch_table[_ae_msg_id];
    }
    #else
    // MSVC: switch-case dispatch fallback
    switch (_ae_msg_id) {
    case 0: goto handle_Connect;
    case 2: goto handle_Number;
    default: break;
    }
    #endif
    aether_message_drop(&self->_aether_base, &msg);
    return;  // Unknown message type
    
    handle_Connect:
        self->_aether_base.step_payload = _ae_msg_data;
        self->_aether_base.step_type = _ae_msg_id;
        Squarer_handle_Connect(self, _ae_msg_data);
        self->_aether_base.step_payload = NULL;
        aether_message_payload_done(_ae_msg_data, &self->_aether_step_inline);
        return;
    
    handle_Number:
        if (_ae_msg_data) {
            self->_aether_base.step_payload = _ae_msg_data;
            self->_aether_base.step_type = _ae_msg_id;
            Squarer_handle_Number(self, _ae_msg_data);
            self->_aether_base.step_payload = NULL;
            aether_message_payload_done(_ae_msg_data, &self->_aether_step_inline);
        } else {
            Number _ae_msg_val = { ._message_id = msg.type, .value = msg.payload_int };
            Squarer_handle_Number(self, &_ae_msg_val);
        }
        return;
    
}

Squarer* spawn_Squarer(int preferred_core) {
    // AETHER_SINGLE_CORE=1 forces all actors to core 0 (eliminates cross-core overhead)
    static _Atomic int _ae_single_core_cached = -1;
    int _ae_single_core = atomic_load_explicit(&_ae_single_core_cached, memory_order_relaxed);
    if (_ae_single_core < 0) {
        _ae_single_core = (getenv("AETHER_SINGLE_CORE") != NULL);
        atomic_store_explicit(&_ae_single_core_cached, _ae_single_core, memory_order_relaxed);
    }
    int core = (preferred_core >= 0) ? preferred_core : (_ae_single_core ? 0 : -1);
    Squarer* actor = (Squarer*)scheduler_spawn_actor(core, (void (*)(void*))_aether_step_Squarer, sizeof(Squarer));
    if (!actor) return NULL;
    
    actor->next = NULL;
    if (actor->_aether_base.destroy_state != _aether_state_drop_Squarer)
        actor->_aether_base.destroy_state = _aether_state_drop_Squarer;   /* #2528 */
    if (actor->_aether_base.release_message != _aether_release_message)
        actor->_aether_base.release_message = _aether_release_message;   /* #3142 */
    
    #if AETHER_HAS_THREADS
    if (actor->_aether_base.auto_process) {
        if (aether_actor_thread_start(&actor->_aether_base.thread, actor) != 0) {
            actor->_aether_base.thread = 0;
            actor->_aether_base.auto_process = 0;
        }
    }
    #endif
    scheduler_spawn_ready(&actor->_aether_base);
    
    return actor;
}

void _aether_send_Squarer(Squarer* actor, int type, int payload) {
    Message msg = {type, 0, payload, NULL};
    if (atomic_load_explicit(&actor->_aether_base.assigned_core, memory_order_relaxed) == aether_core_id_get()) {
        scheduler_send_local((ActorBase*)actor, msg);
    } else {
        scheduler_send_remote((ActorBase*)actor, msg, aether_core_id_get());
    }
}

#ifdef _MSC_VER
__declspec(align(64))
#endif
typedef struct
#if defined(__GNUC__) || defined(__clang__)
__attribute__((aligned(64)))
#endif
Collector {
    ActorBase _aether_base;
    
    atomic_int count;
    atomic_int sum;
    AetherMsgInline _aether_step_inline;
} Collector;
static void _aether_state_drop_Collector(void* _ae_p) {
    Collector* self = (Collector*)_ae_p;
    (void)self;
}

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(offsetof(Collector, _aether_base) == 0,
               "Collector's ActorBase must be its first member");
#endif

static AETHER_HOT void Collector_handle_Number(Collector* self, void* _ae_msg_data) {
    Number* _ae_pattern = (Number*)_ae_msg_data;
    intptr_t value = _ae_pattern->value;
#line 81 "examples/02-actors/06-pipeline.ae"
aether_state_store32(&self->count, (AETHER_STATE_LOAD(self->count) + 1));
#line 82 "examples/02-actors/06-pipeline.ae"
aether_state_store32(&self->sum, (AETHER_STATE_LOAD(self->sum) + value));
#line 83 "examples/02-actors/06-pipeline.ae"
_aether_interp_print("item %d: %d\n", (int)AETHER_STATE_LOAD(self->count), (int)value);
}

static AETHER_HOT void Collector_handle_Total(Collector* self, void* _ae_msg_data) {
    Total* _ae_pattern = (Total*)_ae_msg_data; (void)_ae_pattern;
#line 86 "examples/02-actors/06-pipeline.ae"
    { int _ae_reply_val = (int)(AETHER_STATE_LOAD(self->sum)); scheduler_reply_value((ActorBase*)self, &_ae_reply_val, sizeof(_ae_reply_val), NULL, AETHER_REPLY_NUMBER(int), 0); }
}

typedef void (*Collector_MessageHandler)(Collector*, void*);
static Collector_MessageHandler Collector_handlers[256] = {0};
static int Collector_handlers_initialized = 0;

static AETHER_MAYBE_UNUSED void _aether_init_handlers_Collector(Collector* self) {
    if (Collector_handlers_initialized) return;
    Collector_handlers[2] = Collector_handle_Number;
    Collector_handlers[3] = Collector_handle_Total;
    Collector_handlers_initialized = 1;
}

void _aether_step_Collector(Collector* self) {
    aether_step_actor_set(self);
    Message msg;
    
    if (unlikely(!mailbox_receive(&self->_aether_base.mailbox, &msg))) {
        atomic_store_explicit(&self->_aether_base.active, 0, memory_order_relaxed);
        return;
    }
    if (msg._reply_slot) aether_reply_slot_set(msg._reply_slot);
    
    void* _ae_msg_data = aether_message_take_payload(&self->_aether_base, &msg, &self->_aether_step_inline);
    int _ae_msg_id = msg.type;
    
    #if AETHER_GCC_COMPAT && !defined(__EMSCRIPTEN__) && \
        !defined(__wasi__) && !defined(__wasm__)
    // COMPUTED GOTO DISPATCH - 15-30% faster than switch
    static void* dispatch_table[256] = {
        [2] = &&handle_Number,
        [3] = &&handle_Total,
    };
    if (likely(_ae_msg_id >= 0 && _ae_msg_id < 256 && dispatch_table[_ae_msg_id])) {
        goto *dispatch_table[_ae_msg_id];
    }
    #else
    // MSVC: switch-case dispatch fallback
    switch (_ae_msg_id) {
    case 2: goto handle_Number;
    case 3: goto handle_Total;
    default: break;
    }
    #endif
    aether_message_drop(&self->_aether_base, &msg);
    return;  // Unknown message type
    
    handle_Number:
        if (_ae_msg_data) {
            self->_aether_base.step_payload = _ae_msg_data;
            self->_aether_base.step_type = _ae_msg_id;
            Collector_handle_Number(self, _ae_msg_data);
            self->_aether_base.step_payload = NULL;
            aether_message_payload_done(_ae_msg_data, &self->_aether_step_inline);
        } else {
            Number _ae_msg_val = { ._message_id = msg.type, .value = msg.payload_int };
            Collector_handle_Number(self, &_ae_msg_val);
        }
        return;
    
    handle_Total:
        if (unlikely(_ae_msg_data != NULL)) {
            self->_aether_base.step_payload = _ae_msg_data;
            self->_aether_base.step_type = _ae_msg_id;
            Collector_handle_Total(self, _ae_msg_data);
            self->_aether_base.step_payload = NULL;
        } else {
            Collector_handle_Total(self, _ae_msg_data);
        }
        aether_message_payload_done(_ae_msg_data, &self->_aether_step_inline);
        return;
    
}

Collector* spawn_Collector(int preferred_core) {
    // AETHER_SINGLE_CORE=1 forces all actors to core 0 (eliminates cross-core overhead)
    static _Atomic int _ae_single_core_cached = -1;
    int _ae_single_core = atomic_load_explicit(&_ae_single_core_cached, memory_order_relaxed);
    if (_ae_single_core < 0) {
        _ae_single_core = (getenv("AETHER_SINGLE_CORE") != NULL);
        atomic_store_explicit(&_ae_single_core_cached, _ae_single_core, memory_order_relaxed);
    }
    int core = (preferred_core >= 0) ? preferred_core : (_ae_single_core ? 0 : -1);
    Collector* actor = (Collector*)scheduler_spawn_actor(core, (void (*)(void*))_aether_step_Collector, sizeof(Collector));
    if (!actor) return NULL;
    
    actor->count = 0;
    actor->sum = 0;
    if (actor->_aether_base.destroy_state != _aether_state_drop_Collector)
        actor->_aether_base.destroy_state = _aether_state_drop_Collector;   /* #2528 */
    if (actor->_aether_base.release_message != _aether_release_message)
        actor->_aether_base.release_message = _aether_release_message;   /* #3142 */
    
    #if AETHER_HAS_THREADS
    if (actor->_aether_base.auto_process) {
        if (aether_actor_thread_start(&actor->_aether_base.thread, actor) != 0) {
            actor->_aether_base.thread = 0;
            actor->_aether_base.auto_process = 0;
        }
    }
    #endif
    scheduler_spawn_ready(&actor->_aether_base);
    
    return actor;
}

void _aether_send_Collector(Collector* actor, int type, int payload) {
    Message msg = {type, 0, payload, NULL};
    if (atomic_load_explicit(&actor->_aether_base.assigned_core, memory_order_relaxed) == aether_core_id_get()) {
        scheduler_send_local((ActorBase*)actor, msg);
    } else {
        scheduler_send_remote((ActorBase*)actor, msg, aether_core_id_get());
    }
}

#line 413 "std/string/module.ae"
static inline AETHER_MAYBE_UNUSED _tuple_int_string string_to_int(const char* s) {
#line 414 "std/string/module.ae"
int ok = string_try_int(s);
#line 415 "std/string/module.ae"
if (ok == 0) {
        {
#line 416 "std/string/module.ae"
            {
                _tuple_int_string _ae_builder_ret = (_tuple_int_string){0, ((const char*)&_ae_slit_61074bca51aa180a)};
#line 416 "std/string/module.ae"
#line 416 "std/string/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 418 "std/string/module.ae"
    {
        _tuple_int_string _ae_builder_ret = (_tuple_int_string){string_get_int(s), ((const char*)&_ae_slit_cbf29ce484222325)};
#line 418 "std/string/module.ae"
#line 418 "std/string/module.ae"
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
    
    // Initialize Aether runtime with auto-detected optimizations
    // TIER 1 (always-on): Actor pooling, Direct send, Adaptive batching
    // TIER 2 (auto-detect): SIMD (if AVX2/NEON), MWAIT (if supported)
    int num_cores = cpu_recommend_cores();
    scheduler_init(num_cores);  // Auto-detects hardware capabilities
    #ifdef AETHER_TRACE
    extern void aether_trace_register_message_names(const char* const*, int, int);
static const char* const _aether_trace_msg_names[5] = {
    [0] = "Connect",
    [1] = "Line",
    [2] = "Number",
    [3] = "Total",
    [4] = "Rejected",
};
    aether_trace_register_message_names(_aether_trace_msg_names, 5, 0);
    #endif
    
    
    #ifdef AETHER_VERBOSE
    aether_print_config_once();
    #endif
    
    scheduler_start();
    aether_core_id_set(-1);  // Main thread is not a scheduler thread
    
_AE_C11_ONLY(void* _ae_at1;) _AE_C11_ONLY(void* _ae_at2;)     {
#line 92 "examples/02-actors/06-pipeline.ae"
Parser* parser = spawn_Parser(-1);
#line 93 "examples/02-actors/06-pipeline.ae"
Squarer* squarer = spawn_Squarer(-1);
#line 94 "examples/02-actors/06-pipeline.ae"
Collector* collector = spawn_Collector(-1);
#line 95 "examples/02-actors/06-pipeline.ae"
{ void* _ae_to = (void*)(parser); Connect _ae_msg = { ._message_id = 0, .next = squarer }; aether_send_message((ActorBase*)_aether_send_target(_ae_to, "null_actor_send: send to a null actor reference at " "examples/02-actors/06-pipeline.ae" ":95:5"), &_ae_msg, sizeof(Connect)); };
#line 96 "examples/02-actors/06-pipeline.ae"
{ void* _ae_to = (void*)(squarer); Connect _ae_msg = { ._message_id = 0, .next = collector }; aether_send_message((ActorBase*)_aether_send_target(_ae_to, "null_actor_send: send to a null actor reference at " "examples/02-actors/06-pipeline.ae" ":96:5"), &_ae_msg, sizeof(Connect)); };
#line 97 "examples/02-actors/06-pipeline.ae"
scheduler_wait();
#line 99 "examples/02-actors/06-pipeline.ae"
const char* inputs[5] = {((const char*)&_ae_slit_af63ae4c86019e62), ((const char*)&_ae_slit_07c59407b48eb271), ((const char*)&_ae_slit_af63f54c86021707), ((const char*)&_ae_slit_07eb0a07b4ae9730), ((const char*)&_ae_slit_07f89207b4ba08a4)};
        (void)inputs;
#line 100 "examples/02-actors/06-pipeline.ae"
        scheduler_send_batch_start();
        {
#line 100 "examples/02-actors/06-pipeline.ae"
int i = 0;
#line 100 "examples/02-actors/06-pipeline.ae"
            for (; (i < (5)); (++(i))) {
                {
#line 101 "examples/02-actors/06-pipeline.ae"
{ void* _ae_to = (void*)(parser); Line _ae_msg = { ._message_id = 1, .text = inputs[i] }; _ae_msg.text = _aether_msg_str(_ae_msg.text, 0); if (!_ae_to) (void)(_aether_msg_release_Line(&_ae_msg)); aether_send_message_batch((ActorBase*)_aether_send_target(_ae_to, "null_actor_send: send to a null actor reference at " "examples/02-actors/06-pipeline.ae" ":101:9"), &_ae_msg, sizeof(Line)); };
                }
            }
            scheduler_send_batch_flush();
        }
#line 103 "examples/02-actors/06-pipeline.ae"
scheduler_wait();
#line 104 "examples/02-actors/06-pipeline.ae"
{ int _ae_ad_1 = (int)(
#if AETHER_GCC_COMPAT
({ void* _ae_ask_to = (void*)(collector); Total _ae_msg = { ._message_id = 3 }; int _ae_ask_val = {0}; (void)scheduler_ask_value((ActorBase*)_aether_send_target(_ae_ask_to, "null_actor_ask: ask to a null actor reference at " "examples/02-actors/06-pipeline.ae" ":104:32"), &_ae_msg, sizeof(Total), 5000, NULL, AETHER_REPLY_NUMBER(int), (void*)&_ae_ask_val, sizeof(_ae_ask_val)); _ae_ask_val; })
#else
_AE_SEQ_OPEN _AE_SEQ_LET(_ae_at1) (void*)(collector) _AE_SEQ_NEXT (*(int*)scheduler_ask_value((ActorBase*)_aether_send_target(_ae_at1, "null_actor_ask: ask to a null actor reference at " "examples/02-actors/06-pipeline.ae" ":104:32"), &(Total){ ._message_id = 3 }, sizeof(Total), 5000, NULL, AETHER_REPLY_NUMBER(int), (void*)&(int){0}, sizeof(int))) _AE_SEQ_CLOSE
#endif
); int _ae_ad_2 = (int)(
#if AETHER_GCC_COMPAT
({ void* _ae_ask_to = (void*)(parser); Rejected _ae_msg = { ._message_id = 4 }; int _ae_ask_val = {0}; (void)scheduler_ask_value((ActorBase*)_aether_send_target(_ae_ask_to, "null_actor_ask: ask to a null actor reference at " "examples/02-actors/06-pipeline.ae" ":104:73"), &_ae_msg, sizeof(Rejected), 5000, NULL, AETHER_REPLY_NUMBER(int), (void*)&_ae_ask_val, sizeof(_ae_ask_val)); _ae_ask_val; })
#else
_AE_SEQ_OPEN _AE_SEQ_LET(_ae_at2) (void*)(parser) _AE_SEQ_NEXT (*(int*)scheduler_ask_value((ActorBase*)_aether_send_target(_ae_at2, "null_actor_ask: ask to a null actor reference at " "examples/02-actors/06-pipeline.ae" ":104:73"), &(Rejected){ ._message_id = 4 }, sizeof(Rejected), 5000, NULL, AETHER_REPLY_NUMBER(int), (void*)&(int){0}, sizeof(int))) _AE_SEQ_CLOSE
#endif
); _aether_interp_print("sum of squares: %d, lines rejected: %d\n", (int)_ae_ad_1, (int)_ae_ad_2); };
    }
    
    // Wait for quiescence, stop scheduler threads, and join them
    scheduler_shutdown();
    
    return aether_main_status(main_exit_ret);
}
/* A dropped message's owned fields, by type (#3142). */
static void _aether_release_message(int type, void* payload) {
    switch (type) {
    case 1: _aether_msg_release_Line((Line*)payload); break;
    default: break;
    }
}

