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
static const char _ae_slit_2229e8613760a383_bytes[] = "zero";
static const _AeStaticStr _ae_slit_2229e8613760a383 = { 0xAE57C0DEu, 0x7FFFFFFF, 4, 5, (char*)_ae_slit_2229e8613760a383_bytes };
static const char _ae_slit_2c6ce74500c86827_bytes[] = "the limit";
static const _AeStaticStr _ae_slit_2c6ce74500c86827 = { 0xAE57C0DEu, 0x7FFFFFFF, 9, 10, (char*)_ae_slit_2c6ce74500c86827_bytes };
static const char _ae_slit_bbb7aa62d99daa99_bytes[] = "a digit";
static const _AeStaticStr _ae_slit_bbb7aa62d99daa99 = { 0xAE57C0DEu, 0x7FFFFFFF, 7, 8, (char*)_ae_slit_bbb7aa62d99daa99_bytes };
static const char _ae_slit_04d4ea1d9b5c3acb_bytes[] = "a round ten";
static const _AeStaticStr _ae_slit_04d4ea1d9b5c3acb = { 0xAE57C0DEu, 0x7FFFFFFF, 11, 12, (char*)_ae_slit_04d4ea1d9b5c3acb_bytes };
static const char _ae_slit_29d9db6841dce175_bytes[] = "two digits";
static const _AeStaticStr _ae_slit_29d9db6841dce175 = { 0xAE57C0DEu, 0x7FFFFFFF, 10, 11, (char*)_ae_slit_29d9db6841dce175_bytes };
static const char _ae_slit_00541119134fd259_bytes[] = "big";
static const _AeStaticStr _ae_slit_00541119134fd259 = { 0xAE57C0DEu, 0x7FFFFFFF, 3, 4, (char*)_ae_slit_00541119134fd259_bytes };
static const char _ae_slit_ee5d97ad45ad251f_bytes[] = "start";
static const _AeStaticStr _ae_slit_ee5d97ad45ad251f = { 0xAE57C0DEu, 0x7FFFFFFF, 5, 6, (char*)_ae_slit_ee5d97ad45ad251f_bytes };
static const char _ae_slit_89b2a81960c55a4a_bytes[] = "run";
static const _AeStaticStr _ae_slit_89b2a81960c55a4a = { 0xAE57C0DEu, 0x7FFFFFFF, 3, 4, (char*)_ae_slit_89b2a81960c55a4a_bytes };
static const char _ae_slit_44c11cb1fc7fca39_bytes[] = "starting";
static const _AeStaticStr _ae_slit_44c11cb1fc7fca39 = { 0xAE57C0DEu, 0x7FFFFFFF, 8, 9, (char*)_ae_slit_44c11cb1fc7fca39_bytes };
static const char _ae_slit_af1f52191db2bcc5_bytes[] = "stop";
static const _AeStaticStr _ae_slit_af1f52191db2bcc5 = { 0xAE57C0DEu, 0x7FFFFFFF, 4, 5, (char*)_ae_slit_af1f52191db2bcc5_bytes };
static const char _ae_slit_49a44d189ee23049_bytes[] = "stopping";
static const _AeStaticStr _ae_slit_49a44d189ee23049 = { 0xAE57C0DEu, 0x7FFFFFFF, 8, 9, (char*)_ae_slit_49a44d189ee23049_bytes };
static const char _ae_slit_1c4b98deef5e330a_bytes[] = "nothing";
static const _AeStaticStr _ae_slit_1c4b98deef5e330a = { 0xAE57C0DEu, 0x7FFFFFFF, 7, 8, (char*)_ae_slit_1c4b98deef5e330a_bytes };
static const char _ae_slit_ea7e631998067e17_bytes[] = "GET";
static const _AeStaticStr _ae_slit_ea7e631998067e17 = { 0xAE57C0DEu, 0x7FFFFFFF, 3, 4, (char*)_ae_slit_ea7e631998067e17_bytes };
static const char _ae_slit_af63a24c860189fe_bytes[] = "/";
static const _AeStaticStr _ae_slit_af63a24c860189fe = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63a24c860189fe_bytes };
static const char _ae_slit_274ab320dc645951_bytes[] = "home page";
static const _AeStaticStr _ae_slit_274ab320dc645951 = { 0xAE57C0DEu, 0x7FFFFFFF, 9, 10, (char*)_ae_slit_274ab320dc645951_bytes };
static const char _ae_slit_2e33b8cc74124fba_bytes[] = "halt";
static const _AeStaticStr _ae_slit_2e33b8cc74124fba = { 0xAE57C0DEu, 0x7FFFFFFF, 4, 5, (char*)_ae_slit_2e33b8cc74124fba_bytes };
static const char _ae_slit_b3a2e91c9ce83659_bytes[] = "/docs";
static const _AeStaticStr _ae_slit_b3a2e91c9ce83659 = { 0xAE57C0DEu, 0x7FFFFFFF, 5, 6, (char*)_ae_slit_b3a2e91c9ce83659_bytes };
static const char _ae_slit_5cd15819e278608a_bytes[] = "DELETE";
static const _AeStaticStr _ae_slit_5cd15819e278608a = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_5cd15819e278608a_bytes };
typedef struct Request Request;
typedef struct Request {
    const char* method;
    const char* path;
} Request;
static inline AETHER_MAYBE_UNUSED void _aether_drop_Request(Request* s) {
    if (!s) return;
    aether_heap_str_free(s->method); s->method = (const char*)0;
    aether_heap_str_free(s->path); s->path = (const char*)0;
}
static inline AETHER_MAYBE_UNUSED void Request_publish(Request* s) {
    aether_string_publish(s->method);
    aether_string_publish(s->path);
}
static inline AETHER_MAYBE_UNUSED void _aether_heap_free_Request(Request* s) {
    if (!s) return;
    _aether_drop_Request(s);
    free(s);
}
static inline AETHER_MAYBE_UNUSED void _aether_store_Request(Request* dst, Request src) {
    Request old = *dst;
    *dst = src;
    _aether_drop_Request(&old);
}
static inline AETHER_MAYBE_UNUSED void _aether_vdrop_Request(Request volatile* s) {
    Request _ae_v = *s; _aether_drop_Request(&_ae_v); *s = _ae_v;
}
static inline AETHER_MAYBE_UNUSED void _aether_udrop_Request(const void* p) {
    _aether_vdrop_Request((Request volatile*)p);
}
static inline AETHER_MAYBE_UNUSED void _aether_vstore_Request(Request volatile* dst, Request src) {
    Request _ae_v = *dst; _aether_store_Request(&_ae_v, src); *dst = _ae_v;
}
static inline AETHER_MAYBE_UNUSED Request _aether_copy_Request(Request src) {
    src.method = aether_uniform_heap_str(src.method, 0);
    src.path = aether_uniform_heap_str(src.path, 0);
    return src;
}
static inline AETHER_MAYBE_UNUSED void _aether_dup_each_Request(Request* into, Request const volatile* src, int n) {
    for (int _ae_g_k = 0; _ae_g_k < n; _ae_g_k++) into[_ae_g_k] = _aether_copy_Request(src[_ae_g_k]);
}
static inline AETHER_MAYBE_UNUSED Request _aether_move_Request(Request* s) {
    Request v = *s;
    s->method = (const char*)0;
    s->path = (const char*)0;
    return v;
}
static inline AETHER_MAYBE_UNUSED Request _aether_volatile_move_Request(Request volatile* s) {
    Request v = *s; Request w = v; (void)_aether_move_Request(&w); *s = w; return v;
}
static inline AETHER_MAYBE_UNUSED void _aether_cell_drop_Request(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _aether_drop_Request((Request*)(void*)cell); free(h); }
}

static const int ae_const_LIMIT = (100);
// Forward declarations
const char* classify(int);
const char* command(const char*);
const char* summary(AetherSlice);
#ifndef AETHER_OWN_BODIES
#define total__aether_body total
#else
AETHER_OWN_BODY int total__aether_body(AetherSlice);
#endif
int total(AetherSlice);
const char* route(Request);


#line 15 "examples/01-language/08-match.ae"
const char* classify(int n) {
const char* _ae_mv0; 
#line 16 "examples/01-language/08-match.ae"
    const char* _ae_ret_match0 = NULL;
    {
        int _ae_match_val = n;
        if (_ae_match_val == 0) {
            { const char* _ae_new = ((const char*)&_ae_slit_2229e8613760a383); const char* _ae_tmp_old = _ae_ret_match0; _ae_ret_match0 = _ae_new; aether_heap_str_free(_ae_tmp_old); }
        }
        else if (_ae_match_val == ae_const_LIMIT) {
            { const char* _ae_new = ((const char*)&_ae_slit_2c6ce74500c86827); const char* _ae_tmp_old = _ae_ret_match0; _ae_ret_match0 = _ae_new; aether_heap_str_free(_ae_tmp_old); }
        }
        else if ((_ae_match_val >= 1 && _ae_match_val <= 9)) {
            { const char* _ae_new = ((const char*)&_ae_slit_bbb7aa62d99daa99); const char* _ae_tmp_old = _ae_ret_match0; _ae_ret_match0 = _ae_new; aether_heap_str_free(_ae_tmp_old); }
        }
        else if ((_ae_match_val == 10 || _ae_match_val == 20 || _ae_match_val == 30)) {
            { const char* _ae_new = ((const char*)&_ae_slit_04d4ea1d9b5c3acb); const char* _ae_tmp_old = _ae_ret_match0; _ae_ret_match0 = _ae_new; aether_heap_str_free(_ae_tmp_old); }
        }
        else if ((_ae_match_val >= 11 && _ae_match_val < 100)) {
            { const char* _ae_new = ((const char*)&_ae_slit_29d9db6841dce175); const char* _ae_tmp_old = _ae_ret_match0; _ae_ret_match0 = _ae_new; aether_heap_str_free(_ae_tmp_old); }
        }
        else {
            { const char* _ae_new = ((const char*)&_ae_slit_00541119134fd259); const char* _ae_tmp_old = _ae_ret_match0; _ae_ret_match0 = _ae_new; aether_heap_str_free(_ae_tmp_old); }
        }
    }
    {
        const char* _ae_builder_ret = (_ae_mv0 = _ae_ret_match0, _ae_ret_match0 = NULL, _ae_mv0);
        return _ae_builder_ret;
    }
}

#line 26 "examples/01-language/08-match.ae"
const char* command(const char* word) {
const char* _ae_mv1; 
#line 27 "examples/01-language/08-match.ae"
    const char* _ae_ret_match1 = NULL;
    {
        const char* _ae_match_val = word;
        if (((_ae_match_val && string_equals(_ae_match_val, ((const char*)&_ae_slit_ee5d97ad45ad251f))) || (_ae_match_val && string_equals(_ae_match_val, ((const char*)&_ae_slit_89b2a81960c55a4a))))) {
            { const char* _ae_new = ((const char*)&_ae_slit_44c11cb1fc7fca39); const char* _ae_tmp_old = _ae_ret_match1; _ae_ret_match1 = _ae_new; aether_heap_str_free(_ae_tmp_old); }
        }
        else if ((_ae_match_val && string_equals(_ae_match_val, ((const char*)&_ae_slit_af1f52191db2bcc5)))) {
            { const char* _ae_new = ((const char*)&_ae_slit_49a44d189ee23049); const char* _ae_tmp_old = _ae_ret_match1; _ae_ret_match1 = _ae_new; aether_heap_str_free(_ae_tmp_old); }
        }
        else {
            { const char* _ae_new = (const char*)(_aether_interp("unknown command '%s'", (const void*)(word))); const char* _ae_tmp_old = _ae_ret_match1; _ae_ret_match1 = _ae_new; aether_heap_str_free(_ae_tmp_old); }
        }
    }
    {
        const char* _ae_builder_ret = (_ae_mv1 = _ae_ret_match1, _ae_ret_match1 = NULL, _ae_mv1);
        return _ae_builder_ret;
    }
}

#line 35 "examples/01-language/08-match.ae"
const char* summary(AetherSlice xs) {
const char* _ae_mv2; 
#line 36 "examples/01-language/08-match.ae"
    const char* _ae_ret_match2 = NULL;
    {
        AetherSlice _ae_match_subj = xs;
        int64_t _ae_match_len = aether_slice_len(_ae_match_subj);   /* #3843: no cut to int */
        if (_ae_match_len == 0) {
            { const char* _ae_new = ((const char*)&_ae_slit_1c4b98deef5e330a); const char* _ae_tmp_old = _ae_ret_match2; _ae_ret_match2 = _ae_new; aether_heap_str_free(_ae_tmp_old); }
        }
        else if (_ae_match_len == 1) {
            int* _ae_match_arr = (int*)(((int*)(_ae_match_subj).ptr));
            int x = _ae_match_arr[0];
            { const char* _ae_new = (const char*)(_aether_interp("just %d", (int)x)); const char* _ae_tmp_old = _ae_ret_match2; _ae_ret_match2 = _ae_new; aether_heap_str_free(_ae_tmp_old); }
        }
        else if (_ae_match_len == 2) {
            int* _ae_match_arr = (int*)(((int*)(_ae_match_subj).ptr));
            int a = _ae_match_arr[0];
            int b = _ae_match_arr[1];
            { const char* _ae_new = (const char*)(_aether_interp("%d and %d", (int)a, (int)b)); const char* _ae_tmp_old = _ae_ret_match2; _ae_ret_match2 = _ae_new; aether_heap_str_free(_ae_tmp_old); }
        }
        else if (_ae_match_len >= 1) {
            int* _ae_match_arr = (int*)(((int*)(_ae_match_subj).ptr));
            int first = _ae_match_arr[0];
            AetherSlice rest = aether_slice_borrowed(aether_slice_derive(_ae_match_subj, &_ae_match_arr[1], (uint64_t)(_ae_match_len - 1)));
            { const char* _ae_new = (const char*)(_aether_interp("%d and %d more", (int)first, (int)(aether_slice_len_int(rest)))); const char* _ae_tmp_old = _ae_ret_match2; _ae_ret_match2 = _ae_new; aether_heap_str_free(_ae_tmp_old); }
        }
    }
    {
        const char* _ae_builder_ret = (_ae_mv2 = _ae_ret_match2, _ae_ret_match2 = NULL, _ae_mv2);
        return _ae_builder_ret;
    }
}

#line 45 "examples/01-language/08-match.ae"
AETHER_OWN_BODY int total__aether_body(AetherSlice xs) {
#line 46 "examples/01-language/08-match.ae"
    int _ae_ret_match3 = 0;
    {
        AetherSlice _ae_match_subj = xs;
        int64_t _ae_match_len = aether_slice_len(_ae_match_subj);   /* #3843: no cut to int */
        if (_ae_match_len == 0) {
            _ae_ret_match3 = 0;
        }
        else if (_ae_match_len >= 1) {
            int* _ae_match_arr = (int*)(((int*)(_ae_match_subj).ptr));
            int h = _ae_match_arr[0];
            AetherSlice t = aether_slice_borrowed(aether_slice_derive(_ae_match_subj, &_ae_match_arr[1], (uint64_t)(_ae_match_len - 1)));
            _ae_ret_match3 = (h + total__aether_body(t));
        }
    }
    {
        int _ae_builder_ret = _ae_ret_match3;
        return _ae_builder_ret;
    }
}

#ifdef AETHER_OWN_BODIES
int total(AetherSlice _ae_arg0) {
    return total__aether_body(_ae_arg0);
}
#endif

#line 57 "examples/01-language/08-match.ae"
const char* route(Request r) {
const char* _ae_mv3; 
#line 58 "examples/01-language/08-match.ae"
    const char* _ae_ret_match4 = NULL;
    {
        Request _ae_match_val = r; (void)_ae_match_val;
        if (((_ae_match_val.method && string_equals(_ae_match_val.method, ((const char*)&_ae_slit_ea7e631998067e17)))) && ((_ae_match_val.path && string_equals(_ae_match_val.path, ((const char*)&_ae_slit_af63a24c860189fe))))) {
            { const char* _ae_new = ((const char*)&_ae_slit_274ab320dc645951); const char* _ae_tmp_old = _ae_ret_match4; _ae_ret_match4 = _ae_new; aether_heap_str_free(_ae_tmp_old); }
        }
        else if (((_ae_match_val.method && string_equals(_ae_match_val.method, ((const char*)&_ae_slit_ea7e631998067e17))))) {
            const char* p = _ae_match_val.path;
            { const char* _ae_new = (const char*)(_aether_interp("file %s", (const void*)(p))); const char* _ae_tmp_old = _ae_ret_match4; _ae_ret_match4 = _ae_new; aether_heap_str_free(_ae_tmp_old); }
        }
        else if (1) {
            const char* m = _ae_match_val.method;
            { const char* _ae_new = (const char*)(_aether_interp("%s not allowed", (const void*)(m))); const char* _ae_tmp_old = _ae_ret_match4; _ae_ret_match4 = _ae_new; aether_heap_str_free(_ae_tmp_old); }
        }
    }
    {
        const char* _ae_builder_ret = (_ae_mv3 = _ae_ret_match4, _ae_ret_match4 = NULL, _ae_mv3);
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
    
char* _ae_ad_4; int _ae_ad_4_j; char* _ae_ad_5; int _ae_ad_5_j; char* _ae_ad_6; int _ae_ad_6_j; char* _ae_ad_9; int _ae_ad_9_j; char* _ae_ad_10; int _ae_ad_10_j; char* _ae_ad_11; int _ae_ad_11_j;     {
#line 66 "examples/01-language/08-match.ae"
int samples[6] = {0, 7, 20, 42, 100, 512};
        (void)samples;
#line 67 "examples/01-language/08-match.ae"
        {
#line 67 "examples/01-language/08-match.ae"
int i = 0;
#line 67 "examples/01-language/08-match.ae"
            for (; (i < (6)); (++(i))) {
                {
#line 68 "examples/01-language/08-match.ae"
{ int _ae_ad_0 = (int)(samples[i]); const char* _ae_ad_1 = (const char*)(classify(samples[i])); _aether_interp_print("%d: %s\n", (int)_ae_ad_0, (const void*)(_ae_ad_1)); aether_heap_str_free(_ae_ad_1); };
                }
            }
        }
#line 70 "examples/01-language/08-match.ae"
{ const char* _ae_ad_2 = (const char*)(command(((const char*)&_ae_slit_89b2a81960c55a4a))); const char* _ae_ad_3 = (const char*)(command(((const char*)&_ae_slit_2e33b8cc74124fba))); _aether_interp_print("%s, %s\n", (const void*)(_ae_ad_2), (const void*)(_ae_ad_3)); aether_heap_str_free(_ae_ad_2); aether_heap_str_free(_ae_ad_3); };
#line 72 "examples/01-language/08-match.ae"
int nums[6] = {4, 8, 15, 16, 23, 42};
        (void)nums;
#line 73 "examples/01-language/08-match.ae"
(_ae_ad_4 = (char*)(summary(aether_slice_sub(aether_slice_in_frame(aether_slice_make((void*)(nums), 6)), (int64_t)(0), (int64_t)(0), sizeof(int), "examples/01-language/08-match.ae", 73))), _ae_ad_4_j = aether_unwind_track_str_place((const void*)&_ae_ad_4, NULL), _aether_println_str(_ae_ad_4), aether_unwind_forget_tok(_ae_ad_4_j, (const void*)&_ae_ad_4), aether_heap_str_free(_ae_ad_4));
#line 74 "examples/01-language/08-match.ae"
(_ae_ad_5 = (char*)(summary(aether_slice_sub(aether_slice_in_frame(aether_slice_make((void*)(nums), 6)), (int64_t)(0), (int64_t)(1), sizeof(int), "examples/01-language/08-match.ae", 74))), _ae_ad_5_j = aether_unwind_track_str_place((const void*)&_ae_ad_5, NULL), _aether_println_str(_ae_ad_5), aether_unwind_forget_tok(_ae_ad_5_j, (const void*)&_ae_ad_5), aether_heap_str_free(_ae_ad_5));
#line 75 "examples/01-language/08-match.ae"
(_ae_ad_6 = (char*)(summary(aether_slice_sub(aether_slice_in_frame(aether_slice_make((void*)(nums), 6)), (int64_t)(0), (int64_t)(2), sizeof(int), "examples/01-language/08-match.ae", 75))), _ae_ad_6_j = aether_unwind_track_str_place((const void*)&_ae_ad_6, NULL), _aether_println_str(_ae_ad_6), aether_unwind_forget_tok(_ae_ad_6_j, (const void*)&_ae_ad_6), aether_heap_str_free(_ae_ad_6));
#line 76 "examples/01-language/08-match.ae"
{ const char* _ae_ad_7 = (const char*)(summary(aether_slice_in_frame(aether_slice_make((void*)(nums), 6)))); int _ae_ad_8 = (int)(total__aether_body(aether_slice_in_frame(aether_slice_make((void*)(nums), 6)))); _aether_interp_print("%s, total %d\n", (const void*)(_ae_ad_7), (int)_ae_ad_8); aether_heap_str_free(_ae_ad_7); };
#line 78 "examples/01-language/08-match.ae"
{ Request _ae_stmp0 = {0}; (_ae_ad_9 = (char*)(route((_ae_stmp0 = (Request){.method = ((const char*)&_ae_slit_ea7e631998067e17), .path = ((const char*)&_ae_slit_af63a24c860189fe)}))), _ae_ad_9_j = aether_unwind_track_str_place((const void*)&_ae_ad_9, NULL), _aether_println_str(_ae_ad_9), aether_unwind_forget_tok(_ae_ad_9_j, (const void*)&_ae_ad_9), aether_heap_str_free(_ae_ad_9)); _aether_drop_Request(&_ae_stmp0); }
#line 79 "examples/01-language/08-match.ae"
{ Request _ae_stmp1 = {0}; (_ae_ad_10 = (char*)(route((_ae_stmp1 = (Request){.method = ((const char*)&_ae_slit_ea7e631998067e17), .path = ((const char*)&_ae_slit_b3a2e91c9ce83659)}))), _ae_ad_10_j = aether_unwind_track_str_place((const void*)&_ae_ad_10, NULL), _aether_println_str(_ae_ad_10), aether_unwind_forget_tok(_ae_ad_10_j, (const void*)&_ae_ad_10), aether_heap_str_free(_ae_ad_10)); _aether_drop_Request(&_ae_stmp1); }
#line 80 "examples/01-language/08-match.ae"
{ Request _ae_stmp2 = {0}; (_ae_ad_11 = (char*)(route((_ae_stmp2 = (Request){.method = ((const char*)&_ae_slit_5cd15819e278608a), .path = ((const char*)&_ae_slit_af63a24c860189fe)}))), _ae_ad_11_j = aether_unwind_track_str_place((const void*)&_ae_ad_11, NULL), _aether_println_str(_ae_ad_11), aether_unwind_forget_tok(_ae_ad_11_j, (const void*)&_ae_ad_11), aether_heap_str_free(_ae_ad_11)); _aether_drop_Request(&_ae_stmp2); }
    }
    return aether_main_status(0);
}
