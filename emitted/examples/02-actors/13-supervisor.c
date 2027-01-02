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
static const char _ae_slit_da5fa56ba74549ff_bytes[] = "division by zero";
static const _AeStaticStr _ae_slit_da5fa56ba74549ff = { 0xAE57C0DEu, 0x7FFFFFFF, 16, 17, (char*)_ae_slit_da5fa56ba74549ff_bytes };
static const char _ae_slit_61053f0e3ebbd272_bytes[] = "normal";
static const _AeStaticStr _ae_slit_61053f0e3ebbd272 = { 0xAE57C0DEu, 0x7FFFFFFF, 6, 7, (char*)_ae_slit_61053f0e3ebbd272_bytes };
static const char _ae_slit_202770c0cfc27fc4_bytes[] = "one_for_one";
static const _AeStaticStr _ae_slit_202770c0cfc27fc4 = { 0xAE57C0DEu, 0x7FFFFFFF, 11, 12, (char*)_ae_slit_202770c0cfc27fc4_bytes };
static const char _ae_slit_a8e02bc08cc32633_bytes[] = "one_for_all";
static const _AeStaticStr _ae_slit_a8e02bc08cc32633 = { 0xAE57C0DEu, 0x7FFFFFFF, 11, 12, (char*)_ae_slit_a8e02bc08cc32633_bytes };
static const char _ae_slit_9c2f29d3a751eb3c_bytes[] = "rest_for_one";
static const _AeStaticStr _ae_slit_9c2f29d3a751eb3c = { 0xAE57C0DEu, 0x7FFFFFFF, 12, 13, (char*)_ae_slit_9c2f29d3a751eb3c_bytes };
static const char _ae_slit_117eb089f60f5085_bytes[] = "permanent";
static const _AeStaticStr _ae_slit_117eb089f60f5085 = { 0xAE57C0DEu, 0x7FFFFFFF, 9, 10, (char*)_ae_slit_117eb089f60f5085_bytes };
static const char _ae_slit_0e7d26541441cb9d_bytes[] = "transient";
static const _AeStaticStr _ae_slit_0e7d26541441cb9d = { 0xAE57C0DEu, 0x7FFFFFFF, 9, 10, (char*)_ae_slit_0e7d26541441cb9d_bytes };
static const char _ae_slit_05bd39f06f76d6bc_bytes[] = "temporary";
static const _AeStaticStr _ae_slit_05bd39f06f76d6bc = { 0xAE57C0DEu, 0x7FFFFFFF, 9, 10, (char*)_ae_slit_05bd39f06f76d6bc_bytes };
static const char _ae_slit_2ea3a3998f4333ad_bytes[] = "calculator";
static const _AeStaticStr _ae_slit_2ea3a3998f4333ad = { 0xAE57C0DEu, 0x7FFFFFFF, 10, 11, (char*)_ae_slit_2ea3a3998f4333ad_bytes };
typedef struct Calculator Calculator;
typedef struct Watcher Watcher;
typedef struct supervise_SuperviseChild supervise_SuperviseChild;
typedef struct supervise_SuperviseSpec supervise_SuperviseSpec;
typedef struct Supervisor Supervisor;
typedef struct supervise_SuperviseChild {
    const char* name;
    _AeClosure factory;
    int restart;
    void* ref;
    int phase;
} supervise_SuperviseChild;
static inline AETHER_MAYBE_UNUSED void _aether_drop_supervise_SuperviseChild(supervise_SuperviseChild* s) {
    if (!s) return;
    aether_heap_str_free(s->name); s->name = (const char*)0;
    _aether_closure_env_release(s->factory.env); s->factory.env = (void*)0;
}
static inline AETHER_MAYBE_UNUSED void supervise_SuperviseChild_publish(supervise_SuperviseChild* s) {
    aether_string_publish(s->name);
}
static inline AETHER_MAYBE_UNUSED void _aether_heap_free_supervise_SuperviseChild(supervise_SuperviseChild* s) {
    if (!s) return;
    _aether_drop_supervise_SuperviseChild(s);
    free(s);
}
static inline AETHER_MAYBE_UNUSED void _aether_store_supervise_SuperviseChild(supervise_SuperviseChild* dst, supervise_SuperviseChild src) {
    supervise_SuperviseChild old = *dst;
    *dst = src;
    _aether_drop_supervise_SuperviseChild(&old);
}
static inline AETHER_MAYBE_UNUSED void _aether_vdrop_supervise_SuperviseChild(supervise_SuperviseChild volatile* s) {
    supervise_SuperviseChild _ae_v = *s; _aether_drop_supervise_SuperviseChild(&_ae_v); *s = _ae_v;
}
static inline AETHER_MAYBE_UNUSED void _aether_udrop_supervise_SuperviseChild(const void* p) {
    _aether_vdrop_supervise_SuperviseChild((supervise_SuperviseChild volatile*)p);
}
static inline AETHER_MAYBE_UNUSED void _aether_vstore_supervise_SuperviseChild(supervise_SuperviseChild volatile* dst, supervise_SuperviseChild src) {
    supervise_SuperviseChild _ae_v = *dst; _aether_store_supervise_SuperviseChild(&_ae_v, src); *dst = _ae_v;
}
static inline AETHER_MAYBE_UNUSED supervise_SuperviseChild _aether_copy_supervise_SuperviseChild(supervise_SuperviseChild src) {
    src.name = aether_uniform_heap_str(src.name, 0);
    _aether_closure_env_retain(src.factory.env);
    return src;
}
static inline AETHER_MAYBE_UNUSED void _aether_dup_each_supervise_SuperviseChild(supervise_SuperviseChild* into, supervise_SuperviseChild const volatile* src, int n) {
    for (int _ae_g_k = 0; _ae_g_k < n; _ae_g_k++) into[_ae_g_k] = _aether_copy_supervise_SuperviseChild(src[_ae_g_k]);
}
static inline AETHER_MAYBE_UNUSED supervise_SuperviseChild _aether_move_supervise_SuperviseChild(supervise_SuperviseChild* s) {
    supervise_SuperviseChild v = *s;
    s->name = (const char*)0;
    s->factory.env = (void*)0;
    return v;
}
static inline AETHER_MAYBE_UNUSED supervise_SuperviseChild _aether_volatile_move_supervise_SuperviseChild(supervise_SuperviseChild volatile* s) {
    supervise_SuperviseChild v = *s; supervise_SuperviseChild w = v; (void)_aether_move_supervise_SuperviseChild(&w); *s = w; return v;
}
static inline AETHER_MAYBE_UNUSED void _aether_cell_drop_supervise_SuperviseChild(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _aether_drop_supervise_SuperviseChild((supervise_SuperviseChild*)(void*)cell); free(h); }
}

typedef struct supervise_SuperviseSpec {
    int count;
    supervise_SuperviseChild kids[32];
} supervise_SuperviseSpec;
static inline AETHER_MAYBE_UNUSED void _ae_retain_arr32_supervise_SuperviseChild(supervise_SuperviseChild* p);
static inline AETHER_MAYBE_UNUSED void _ae_drop_arr32_supervise_SuperviseChild(supervise_SuperviseChild* p);
static inline AETHER_MAYBE_UNUSED void _ae_publish_arr32_supervise_SuperviseChild(supervise_SuperviseChild* p);
static inline AETHER_MAYBE_UNUSED void _aether_drop_supervise_SuperviseSpec(supervise_SuperviseSpec* s) {
    if (!s) return;
    _ae_drop_arr32_supervise_SuperviseChild(s->kids);
}
static inline AETHER_MAYBE_UNUSED void supervise_SuperviseSpec_publish(supervise_SuperviseSpec* s) {
    _ae_publish_arr32_supervise_SuperviseChild(s->kids);
}
static inline AETHER_MAYBE_UNUSED void _aether_heap_free_supervise_SuperviseSpec(supervise_SuperviseSpec* s) {
    if (!s) return;
    _aether_drop_supervise_SuperviseSpec(s);
    free(s);
}
static inline AETHER_MAYBE_UNUSED void _aether_store_supervise_SuperviseSpec(supervise_SuperviseSpec* dst, supervise_SuperviseSpec src) {
    supervise_SuperviseSpec old = *dst;
    *dst = src;
    _aether_drop_supervise_SuperviseSpec(&old);
}
static inline AETHER_MAYBE_UNUSED void _aether_vdrop_supervise_SuperviseSpec(supervise_SuperviseSpec volatile* s) {
    supervise_SuperviseSpec _ae_v = *s; _aether_drop_supervise_SuperviseSpec(&_ae_v); *s = _ae_v;
}
static inline AETHER_MAYBE_UNUSED void _aether_udrop_supervise_SuperviseSpec(const void* p) {
    _aether_vdrop_supervise_SuperviseSpec((supervise_SuperviseSpec volatile*)p);
}
static inline AETHER_MAYBE_UNUSED void _aether_vstore_supervise_SuperviseSpec(supervise_SuperviseSpec volatile* dst, supervise_SuperviseSpec src) {
    supervise_SuperviseSpec _ae_v = *dst; _aether_store_supervise_SuperviseSpec(&_ae_v, src); *dst = _ae_v;
}
static inline AETHER_MAYBE_UNUSED supervise_SuperviseSpec _aether_copy_supervise_SuperviseSpec(supervise_SuperviseSpec src) {
    _ae_retain_arr32_supervise_SuperviseChild(src.kids);
    return src;
}
static inline AETHER_MAYBE_UNUSED void _aether_dup_each_supervise_SuperviseSpec(supervise_SuperviseSpec* into, supervise_SuperviseSpec const volatile* src, int n) {
    for (int _ae_g_k = 0; _ae_g_k < n; _ae_g_k++) into[_ae_g_k] = _aether_copy_supervise_SuperviseSpec(src[_ae_g_k]);
}
static inline AETHER_MAYBE_UNUSED supervise_SuperviseSpec _aether_move_supervise_SuperviseSpec(supervise_SuperviseSpec* s) {
    supervise_SuperviseSpec v = *s;
    memset((void*)&s->kids, 0, sizeof(s->kids));
    return v;
}
static inline AETHER_MAYBE_UNUSED supervise_SuperviseSpec _aether_volatile_move_supervise_SuperviseSpec(supervise_SuperviseSpec volatile* s) {
    supervise_SuperviseSpec v = *s; supervise_SuperviseSpec w = v; (void)_aether_move_supervise_SuperviseSpec(&w); *s = w; return v;
}
static inline AETHER_MAYBE_UNUSED void _aether_cell_drop_supervise_SuperviseSpec(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _aether_drop_supervise_SuperviseSpec((supervise_SuperviseSpec*)(void*)cell); free(h); }
}


/* Ownership of composite values (#2921): retain and drop every part. */
static inline AETHER_MAYBE_UNUSED void _ae_retain_arr32_supervise_SuperviseChild(supervise_SuperviseChild* p);
static inline AETHER_MAYBE_UNUSED void _ae_drop_arr32_supervise_SuperviseChild(supervise_SuperviseChild* p);
static inline AETHER_MAYBE_UNUSED void _ae_publish_arr32_supervise_SuperviseChild(supervise_SuperviseChild* p);
static inline AETHER_MAYBE_UNUSED void _ae_retain_arr32_supervise_SuperviseChild(supervise_SuperviseChild* p) {
  for (int _i = 0; _i < 32; _i++) {
    p[_i] = _aether_copy_supervise_SuperviseChild(p[_i]);
  }
}
static inline AETHER_MAYBE_UNUSED void _ae_drop_arr32_supervise_SuperviseChild(supervise_SuperviseChild* p) {
  for (int _i = 0; _i < 32; _i++) {
    _aether_drop_supervise_SuperviseChild(&p[_i]);
  }
}
static inline AETHER_MAYBE_UNUSED void _ae_publish_arr32_supervise_SuperviseChild(supervise_SuperviseChild* p) {
  for (int _i = 0; _i < 32; _i++) {
    supervise_SuperviseChild_publish(&p[_i]);
  }
}
static AETHER_MAYBE_UNUSED void _ae_drop_unwind_arr32_supervise_SuperviseChild(const void* p) {
    _ae_drop_arr32_supervise_SuperviseChild((supervise_SuperviseChild*)(void*)p);
}
static AETHER_MAYBE_UNUSED void _ae_cell_release_arr32_supervise_SuperviseChild(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _ae_drop_arr32_supervise_SuperviseChild((supervise_SuperviseChild*)(void*)cell); free(h); }
}
static const int ae_const_supervise_MAX_CHILDREN = (31);
// Forward declarations
int divide(int, int);
static inline AETHER_MAYBE_UNUSED int actors_monitor(void*);
static inline AETHER_MAYBE_UNUSED void actors_kill(void*);
static inline AETHER_MAYBE_UNUSED void actors_stop(void);
static inline AETHER_MAYBE_UNUSED void actors_link(void*);
static inline AETHER_MAYBE_UNUSED void actors_trap_exits(int);
static inline AETHER_MAYBE_UNUSED int actors_rebirth_begin(void*);
static inline AETHER_MAYBE_UNUSED int actors_rebirth_end(void*);
static inline AETHER_MAYBE_UNUSED supervise_SuperviseSpec* supervise_spec_new(void);
static inline AETHER_MAYBE_UNUSED void supervise_spec_free(void*);
static AETHER_MAYBE_UNUSED Supervisor* supervise_start(const char*, int, int, void*);
static inline AETHER_MAYBE_UNUSED void supervise_child(void*, const char*, _AeClosure);
static inline AETHER_MAYBE_UNUSED void supervise_add_child(void*, const char*, _AeClosure, const char*);
static AETHER_MAYBE_UNUSED void* supervise_which(Supervisor*, const char*);
static inline AETHER_MAYBE_UNUSED int supervise_restarts(Supervisor*);
struct Calculator* spawn_Calculator(int preferred_core);
struct Watcher* spawn_Watcher(int preferred_core);
struct Supervisor* spawn_Supervisor(int preferred_core);

// Extern C function: aether_actor_register
void aether_actor_register(const char*, void*);

// Extern C function: aether_actor_whereis
void* aether_actor_whereis(const char*);

// Extern C function: aether_actor_unregister
int aether_actor_unregister(const char*);

// Extern C function: aether_actor_is_registered
int aether_actor_is_registered(const char*);

// Extern C function: aether_actor_registry_size
int aether_actor_registry_size(void);

// Extern C function: aether_actor_registry_clear
void aether_actor_registry_clear(void);

// Extern C function: aether_actor_monitor
int aether_actor_monitor(void*);

// Extern C function: aether_actor_demonitor
void aether_actor_demonitor(int);

// Extern C function: aether_actor_kill
void aether_actor_kill(void*);

// Extern C function: aether_actor_stop
void aether_actor_stop(void);

// Extern C function: aether_actor_dead_sends
int64_t aether_actor_dead_sends(void);

// Extern C function: aether_actor_full_drops
int64_t aether_actor_full_drops(void*);

// Extern C function: aether_actor_link
void aether_actor_link(void*);

// Extern C function: aether_actor_unlink
void aether_actor_unlink(void*);

// Extern C function: aether_actor_trap_exits
void aether_actor_trap_exits(int);

// Extern C function: aether_actor_rebirth_begin
int aether_actor_rebirth_begin(void*);

// Extern C function: aether_actor_rebirth_end
int aether_actor_rebirth_end(void*);

// Extern C function: aether_actor_incarnation
int aether_actor_incarnation(void*);

// Extern C function: aether_actor_capture_begin
void aether_actor_capture_begin(void);

// Extern C function: aether_actor_capture_end
void* aether_actor_capture_end(void);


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

static Calculator* _closure_fn_0(void* _ae_env_p);

static void _aether_release_message(int type, void* payload);
// Message: Down (2 fields)
typedef struct Down {
    int _message_id;
    void* ref;
    const char* reason;
} Down;

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(sizeof(Down) == sizeof(AetherDownMsg) &&
               offsetof(Down, ref) == offsetof(AetherDownMsg, ref) &&
               offsetof(Down, reason) == offsetof(AetherDownMsg, reason),
               "Down must be the runtime's AetherDownMsg");
#endif

extern void string_release(const char*);
static inline void _aether_msg_release_Down(Down* m) {
    if (!m) return;
    aether_heap_str_free(m->reason); m->reason = (const char*)0;
}

// Type-specific memory pool for Down
// DECLARE_TYPE_POOL(Down)
// DECLARE_TLS_POOL(Down)

// Message: Divide (2 fields)
typedef struct Divide {
    int _message_id;
    int a;
    int b;
} Divide;

// Type-specific memory pool for Divide
// DECLARE_TYPE_POOL(Divide)
// DECLARE_TLS_POOL(Divide)

// Message: Handled (0 fields)
typedef struct Handled {
    int _message_id;
} Handled;

// Type-specific memory pool for Handled
// DECLARE_TYPE_POOL(Handled)
// DECLARE_TLS_POOL(Handled)

// Message: Watch (1 fields)
typedef struct Watch {
    int _message_id;
    void* who;
} Watch;

// Type-specific memory pool for Watch
// DECLARE_TYPE_POOL(Watch)
// DECLARE_TLS_POOL(Watch)

// Message: SuperviseStart (0 fields)
typedef struct SuperviseStart {
    int _message_id;
} SuperviseStart;

// Type-specific memory pool for SuperviseStart
// DECLARE_TYPE_POOL(SuperviseStart)
// DECLARE_TLS_POOL(SuperviseStart)

// Message: SuperviseRestart (0 fields)
typedef struct SuperviseRestart {
    int _message_id;
} SuperviseRestart;

// Type-specific memory pool for SuperviseRestart
// DECLARE_TYPE_POOL(SuperviseRestart)
// DECLARE_TLS_POOL(SuperviseRestart)

// Message: SuperviseGiveUp (1 fields)
typedef struct SuperviseGiveUp {
    int _message_id;
    const char* why;
} SuperviseGiveUp;

extern void string_release(const char*);
static inline void _aether_msg_release_SuperviseGiveUp(SuperviseGiveUp* m) {
    if (!m) return;
    aether_heap_str_free(m->why); m->why = (const char*)0;
}

// Type-specific memory pool for SuperviseGiveUp
// DECLARE_TYPE_POOL(SuperviseGiveUp)
// DECLARE_TLS_POOL(SuperviseGiveUp)

// Message: SuperviseStop (0 fields)
typedef struct SuperviseStop {
    int _message_id;
} SuperviseStop;

// Type-specific memory pool for SuperviseStop
// DECLARE_TYPE_POOL(SuperviseStop)
// DECLARE_TLS_POOL(SuperviseStop)

// Import: std.actors
// Import: std.supervise
#line 23 "examples/02-actors/13-supervisor.ae"
int divide(int a, int b) {
#line 24 "examples/02-actors/13-supervisor.ae"
if (b == 0) {
        {
#line 25 "examples/02-actors/13-supervisor.ae"
            aether_panic_capture_stack();
            aether_panic(((const char*)&_ae_slit_da5fa56ba74549ff));
        }
    }
#line 27 "examples/02-actors/13-supervisor.ae"
    {
        int _ae_builder_ret = _ae_div_i32(a, b, "division_by_zero: division by zero at " "examples/02-actors/13-supervisor.ae" ":27:14");
#line 27 "examples/02-actors/13-supervisor.ae"
#line 27 "examples/02-actors/13-supervisor.ae"
        return _ae_builder_ret;
    }
}

#ifdef _MSC_VER
__declspec(align(64))
#endif
typedef struct
#if defined(__GNUC__) || defined(__clang__)
__attribute__((aligned(64)))
#endif
Calculator {
    ActorBase _aether_base;
    
    atomic_int handled;
    AetherMsgInline _aether_step_inline;
} Calculator;
static void _aether_state_drop_Calculator(void* _ae_p) {
    Calculator* self = (Calculator*)_ae_p;
    (void)self;
}

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(offsetof(Calculator, _aether_base) == 0,
               "Calculator's ActorBase must be its first member");
#endif

static AETHER_HOT void Calculator_handle_Divide(Calculator* self, void* _ae_msg_data) {
    Divide* _ae_pattern = (Divide*)_ae_msg_data;
    int a = _ae_pattern->a;
    int b = _ae_pattern->b;
#line 34 "examples/02-actors/13-supervisor.ae"
{ int _ae_ad_0 = (int)(a); int _ae_ad_1 = (int)(b); int _ae_ad_2 = (int)(divide(a, b)); _aether_interp_print("calculator: %d / %d = %d\n", (int)_ae_ad_0, (int)_ae_ad_1, (int)_ae_ad_2); };
#line 35 "examples/02-actors/13-supervisor.ae"
aether_state_store32(&self->handled, (AETHER_STATE_LOAD(self->handled) + 1));
}

static AETHER_HOT void Calculator_handle_Handled(Calculator* self, void* _ae_msg_data) {
    Handled* _ae_pattern = (Handled*)_ae_msg_data; (void)_ae_pattern;
#line 37 "examples/02-actors/13-supervisor.ae"
    { int _ae_reply_val = (int)(AETHER_STATE_LOAD(self->handled)); scheduler_reply_value((ActorBase*)self, &_ae_reply_val, sizeof(_ae_reply_val), NULL, AETHER_REPLY_NUMBER(int), 0); }
}

typedef void (*Calculator_MessageHandler)(Calculator*, void*);
static Calculator_MessageHandler Calculator_handlers[256] = {0};
static int Calculator_handlers_initialized = 0;

static AETHER_MAYBE_UNUSED void _aether_init_handlers_Calculator(Calculator* self) {
    if (Calculator_handlers_initialized) return;
    Calculator_handlers[0] = Calculator_handle_Divide;
    Calculator_handlers[1] = Calculator_handle_Handled;
    Calculator_handlers_initialized = 1;
}

void _aether_step_Calculator(Calculator* self) {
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
        [0] = &&handle_Divide,
        [1] = &&handle_Handled,
    };
    if (likely(_ae_msg_id >= 0 && _ae_msg_id < 256 && dispatch_table[_ae_msg_id])) {
        goto *dispatch_table[_ae_msg_id];
    }
    #else
    // MSVC: switch-case dispatch fallback
    switch (_ae_msg_id) {
    case 0: goto handle_Divide;
    case 1: goto handle_Handled;
    default: break;
    }
    #endif
    aether_message_drop(&self->_aether_base, &msg);
    return;  // Unknown message type
    
    handle_Divide:
        self->_aether_base.step_payload = _ae_msg_data;
        self->_aether_base.step_type = _ae_msg_id;
        Calculator_handle_Divide(self, _ae_msg_data);
        self->_aether_base.step_payload = NULL;
        aether_message_payload_done(_ae_msg_data, &self->_aether_step_inline);
        return;
    
    handle_Handled:
        if (unlikely(_ae_msg_data != NULL)) {
            self->_aether_base.step_payload = _ae_msg_data;
            self->_aether_base.step_type = _ae_msg_id;
            Calculator_handle_Handled(self, _ae_msg_data);
            self->_aether_base.step_payload = NULL;
        } else {
            Calculator_handle_Handled(self, _ae_msg_data);
        }
        aether_message_payload_done(_ae_msg_data, &self->_aether_step_inline);
        return;
    
}

Calculator* spawn_Calculator(int preferred_core) {
    // AETHER_SINGLE_CORE=1 forces all actors to core 0 (eliminates cross-core overhead)
    static _Atomic int _ae_single_core_cached = -1;
    int _ae_single_core = atomic_load_explicit(&_ae_single_core_cached, memory_order_relaxed);
    if (_ae_single_core < 0) {
        _ae_single_core = (getenv("AETHER_SINGLE_CORE") != NULL);
        atomic_store_explicit(&_ae_single_core_cached, _ae_single_core, memory_order_relaxed);
    }
    int core = (preferred_core >= 0) ? preferred_core : (_ae_single_core ? 0 : -1);
    Calculator* actor = (Calculator*)scheduler_spawn_actor(core, (void (*)(void*))_aether_step_Calculator, sizeof(Calculator));
    if (!actor) return NULL;
    
    actor->handled = 0;
    if (actor->_aether_base.destroy_state != _aether_state_drop_Calculator)
        actor->_aether_base.destroy_state = _aether_state_drop_Calculator;   /* #2528 */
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

void _aether_send_Calculator(Calculator* actor, int type, int payload) {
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
Watcher {
    ActorBase _aether_base;
    
    AetherMsgInline _aether_step_inline;
} Watcher;
static void _aether_state_drop_Watcher(void* _ae_p) {
    Watcher* self = (Watcher*)_ae_p;
    (void)self;
}

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(offsetof(Watcher, _aether_base) == 0,
               "Watcher's ActorBase must be its first member");
#endif

static AETHER_HOT void Watcher_handle_Watch(Watcher* self, void* _ae_msg_data) {
    Watch* _ae_pattern = (Watch*)_ae_msg_data;
    void* who = _ae_pattern->who;
#line 43 "examples/02-actors/13-supervisor.ae"
int _id = actors_monitor(who);
    (void)_id;
}

static AETHER_HOT void Watcher_handle_Down(Watcher* self, void* _ae_msg_data) {
    Down* _ae_pattern = (Down*)_ae_msg_data;
    void* ref = _ae_pattern->ref; (void)ref;
    const char* reason = _ae_pattern->reason;
#line 44 "examples/02-actors/13-supervisor.ae"
_aether_interp_print("watcher: the supervisor ended: %s\n", (const void*)(reason));
}

typedef void (*Watcher_MessageHandler)(Watcher*, void*);
static Watcher_MessageHandler Watcher_handlers[256] = {0};
static int Watcher_handlers_initialized = 0;

static AETHER_MAYBE_UNUSED void _aether_init_handlers_Watcher(Watcher* self) {
    if (Watcher_handlers_initialized) return;
    Watcher_handlers[2] = Watcher_handle_Watch;
    Watcher_handlers[254] = Watcher_handle_Down;
    Watcher_handlers_initialized = 1;
}

void _aether_step_Watcher(Watcher* self) {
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
        [2] = &&handle_Watch,
        [254] = &&handle_Down,
    };
    if (likely(_ae_msg_id >= 0 && _ae_msg_id < 256 && dispatch_table[_ae_msg_id])) {
        goto *dispatch_table[_ae_msg_id];
    }
    #else
    // MSVC: switch-case dispatch fallback
    switch (_ae_msg_id) {
    case 2: goto handle_Watch;
    case 254: goto handle_Down;
    default: break;
    }
    #endif
    aether_message_drop(&self->_aether_base, &msg);
    return;  // Unknown message type
    
    handle_Watch:
        self->_aether_base.step_payload = _ae_msg_data;
        self->_aether_base.step_type = _ae_msg_id;
        Watcher_handle_Watch(self, _ae_msg_data);
        self->_aether_base.step_payload = NULL;
        aether_message_payload_done(_ae_msg_data, &self->_aether_step_inline);
        return;
    
    handle_Down:
        if (!aether_down_accept(&self->_aether_base, &msg)) {
            aether_message_drop(&self->_aether_base, &msg);
            return;
        }
        self->_aether_base.step_payload = _ae_msg_data;
        self->_aether_base.step_type = _ae_msg_id;
        Watcher_handle_Down(self, _ae_msg_data);
        self->_aether_base.step_payload = NULL;
        _aether_msg_release_Down((Down*)_ae_msg_data);
        aether_message_payload_done(_ae_msg_data, &self->_aether_step_inline);
        return;
    
}

Watcher* spawn_Watcher(int preferred_core) {
    // AETHER_SINGLE_CORE=1 forces all actors to core 0 (eliminates cross-core overhead)
    static _Atomic int _ae_single_core_cached = -1;
    int _ae_single_core = atomic_load_explicit(&_ae_single_core_cached, memory_order_relaxed);
    if (_ae_single_core < 0) {
        _ae_single_core = (getenv("AETHER_SINGLE_CORE") != NULL);
        atomic_store_explicit(&_ae_single_core_cached, _ae_single_core, memory_order_relaxed);
    }
    int core = (preferred_core >= 0) ? preferred_core : (_ae_single_core ? 0 : -1);
    Watcher* actor = (Watcher*)scheduler_spawn_actor(core, (void (*)(void*))_aether_step_Watcher, sizeof(Watcher));
    if (!actor) return NULL;
    
    if (actor->_aether_base.destroy_state != _aether_state_drop_Watcher)
        actor->_aether_base.destroy_state = _aether_state_drop_Watcher;   /* #2528 */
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

void _aether_send_Watcher(Watcher* actor, int type, int payload) {
    Message msg = {type, 0, payload, NULL};
    if (atomic_load_explicit(&actor->_aether_base.assigned_core, memory_order_relaxed) == aether_core_id_get()) {
        scheduler_send_local((ActorBase*)actor, msg);
    } else {
        scheduler_send_remote((ActorBase*)actor, msg, aether_core_id_get());
    }
}

#line 143 "std/actors/module.ae"
static inline AETHER_MAYBE_UNUSED int actors_monitor(void* ref) {
#line 144 "std/actors/module.ae"
    {
        int _ae_builder_ret = aether_actor_monitor(ref);
#line 144 "std/actors/module.ae"
#line 144 "std/actors/module.ae"
        return _ae_builder_ret;
    }
}

#line 157 "std/actors/module.ae"
static inline AETHER_MAYBE_UNUSED void actors_kill(void* ref) {
#line 158 "std/actors/module.ae"
aether_actor_kill(ref);
}

#line 162 "std/actors/module.ae"
static inline AETHER_MAYBE_UNUSED void actors_stop(void) {
#line 163 "std/actors/module.ae"
aether_actor_stop();
}

#line 185 "std/actors/module.ae"
static inline AETHER_MAYBE_UNUSED void actors_link(void* ref) {
#line 186 "std/actors/module.ae"
aether_actor_link(ref);
}

#line 197 "std/actors/module.ae"
static inline AETHER_MAYBE_UNUSED void actors_trap_exits(int on) {
#line 198 "std/actors/module.ae"
if (on) {
        {
#line 199 "std/actors/module.ae"
aether_actor_trap_exits(1);
        }
#line 200 "std/actors/module.ae"
    } else {
        {
#line 201 "std/actors/module.ae"
aether_actor_trap_exits(0);
        }
    }
}

#line 219 "std/actors/module.ae"
static inline AETHER_MAYBE_UNUSED int actors_rebirth_begin(void* ref) {
#line 220 "std/actors/module.ae"
    {
        int _ae_builder_ret = aether_actor_rebirth_begin(ref);
#line 220 "std/actors/module.ae"
#line 220 "std/actors/module.ae"
        return _ae_builder_ret;
    }
}

#line 226 "std/actors/module.ae"
static inline AETHER_MAYBE_UNUSED int actors_rebirth_end(void* ref) {
#line 227 "std/actors/module.ae"
    {
        int _ae_builder_ret = aether_actor_rebirth_end(ref);
#line 227 "std/actors/module.ae"
#line 227 "std/actors/module.ae"
        return _ae_builder_ret;
    }
}

#ifdef _MSC_VER
__declspec(align(64))
#endif
typedef struct
#if defined(__GNUC__) || defined(__clang__)
__attribute__((aligned(64)))
#endif
Supervisor {
    ActorBase _aether_base;
    
    atomic_int strategy;
    atomic_int max_restarts;
    _Atomic int64_t within_ns;
    atomic_int within_secs;
    supervise_SuperviseChild kids[32];
    atomic_int count;
    int pending[32];
    int64_t times[64];
    atomic_int tnext;
    atomic_int tcount;
    atomic_int total;
    atomic_int stopping;
    AetherMsgInline _aether_step_inline;
} Supervisor;
static void _aether_state_drop_Supervisor(void* _ae_p) {
    Supervisor* self = (Supervisor*)_ae_p;
    (void)self;
    _ae_drop_arr32_supervise_SuperviseChild(self->kids);
}

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(offsetof(Supervisor, _aether_base) == 0,
               "Supervisor's ActorBase must be its first member");
#endif

static AETHER_HOT void Supervisor_handle_SuperviseStart(Supervisor* self, void* _ae_msg_data) {
    SuperviseStart* _ae_pattern = (SuperviseStart*)_ae_msg_data; (void)_ae_pattern;
#line 82 "std/supervise/module.ae"
actors_trap_exits(true);
#line 83 "std/supervise/module.ae"
int i = 0;
    (void)i;
while (i < AETHER_STATE_LOAD(self->count)) {
        {
#line 85 "std/supervise/module.ae"
if (self->kids[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 85)].phase == 1) {
                {
#line 86 "std/supervise/module.ae"
actors_link(self->kids[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 86)].ref);
                }
            }
#line 88 "std/supervise/module.ae"
i = (i + 1);
        }
    }
}

static AETHER_HOT void Supervisor_handle_Down(Supervisor* self, void* _ae_msg_data) {
    Down* _ae_pattern = (Down*)_ae_msg_data;
    void* ref = _ae_pattern->ref;
    const char* reason = _ae_pattern->reason;
#line 93 "std/supervise/module.ae"
if (AETHER_STATE_LOAD(self->stopping) == 0) {
        {
#line 94 "std/supervise/module.ae"
int i = 0;
            (void)i;
#line 95 "std/supervise/module.ae"
int found = (-(1));
            (void)found;
while ((i < AETHER_STATE_LOAD(self->count)) && (found < 0)) {
                {
#line 97 "std/supervise/module.ae"
if ((self->kids[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 97)].ref == ref) && (self->kids[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 97)].phase != 0)) {
                        {
#line 98 "std/supervise/module.ae"
found = i;
                        }
                    }
#line 100 "std/supervise/module.ae"
i = (i + 1);
                }
            }
#line 102 "std/supervise/module.ae"
if (found >= 0) {
                {
#line 103 "std/supervise/module.ae"
if (self->kids[aether_array_index((int64_t)(found), 32, "std/supervise/module.ae", 103)].phase == 3) {
                        {
#line 105 "std/supervise/module.ae"
(self->kids[aether_array_index((int64_t)(found), 32, "std/supervise/module.ae", 105)].phase = 2);
#line 106 "std/supervise/module.ae"
{ void* _ae_to = (void*)((ActorBase*)self); Message _ae_imsg = {4, 0, 0, NULL, {NULL, 0, 0}}; ActorBase* _ae_send_target = (ActorBase*)_aether_send_target(_ae_to, "null_actor_send: send to a null actor reference at " "std/supervise/module.ae" ":106:25"); { int _ae_cid = aether_core_id_get(); if (_ae_cid >= 0 && _ae_cid == _ae_send_target->assigned_core) { scheduler_send_local(_ae_send_target, _ae_imsg); } else { scheduler_send_remote(_ae_send_target, _ae_imsg, _ae_cid); } } };
                        }
#line 107 "std/supervise/module.ae"
                    } else {
if (self->kids[aether_array_index((int64_t)(found), 32, "std/supervise/module.ae", 107)].phase == 1) {
                            {
#line 108 "std/supervise/module.ae"
(self->kids[aether_array_index((int64_t)(found), 32, "std/supervise/module.ae", 108)].phase = 2);
#line 109 "std/supervise/module.ae"
int again = ((self->kids[aether_array_index((int64_t)(found), 32, "std/supervise/module.ae", 109)].restart == 0) || ((self->kids[aether_array_index((int64_t)(found), 32, "std/supervise/module.ae", 110)].restart == 1) && (!string_equals(reason, ((const char*)&_ae_slit_61053f0e3ebbd272)))));
                                (void)again;
#line 111 "std/supervise/module.ae"
if (again) {
                                    {
#line 113 "std/supervise/module.ae"
int64_t now = _aether_clock_ns();
                                        (void)now;
#line 114 "std/supervise/module.ae"
int recent = 0;
                                        (void)recent;
#line 115 "std/supervise/module.ae"
int k = 0;
                                        (void)k;
while (k < AETHER_STATE_LOAD(self->tcount)) {
                                            {
#line 117 "std/supervise/module.ae"
if ((now - self->times[aether_array_index((int64_t)(k), 64, "std/supervise/module.ae", 117)]) < AETHER_STATE_LOAD(self->within_ns)) {
                                                    {
#line 118 "std/supervise/module.ae"
recent = (recent + 1);
                                                    }
                                                }
#line 120 "std/supervise/module.ae"
k = (k + 1);
                                            }
                                        }
#line 122 "std/supervise/module.ae"
if (recent >= AETHER_STATE_LOAD(self->max_restarts)) {
                                            {
#line 123 "std/supervise/module.ae"
aether_state_store32(&self->stopping, 1);
#line 124 "std/supervise/module.ae"
{ void* _ae_to = (void*)((ActorBase*)self); SuperviseGiveUp _ae_msg = { ._message_id = 5, .why = _aether_interp("supervisor gave up: more than %d restarts within %d s (%s: %s)", (int)AETHER_STATE_LOAD(self->max_restarts), (int)AETHER_STATE_LOAD(self->within_secs), (const void*)(self->kids[aether_array_index((int64_t)(found), 32, "std/supervise/module.ae", 125)].name), (const void*)(reason)) }; _ae_msg.why = _aether_msg_str(_ae_msg.why, 1); if (!_ae_to) (void)(_aether_msg_release_SuperviseGiveUp(&_ae_msg)); aether_send_message((ActorBase*)_aether_send_target(_ae_to, "null_actor_send: send to a null actor reference at " "std/supervise/module.ae" ":124:33"), &_ae_msg, sizeof(SuperviseGiveUp)); };
                                            }
#line 127 "std/supervise/module.ae"
                                        } else {
                                            {
#line 128 "std/supervise/module.ae"
(self->times[aether_array_index((int64_t)(AETHER_STATE_LOAD(self->tnext)), 64, "std/supervise/module.ae", 128)] = now);
#line 129 "std/supervise/module.ae"
aether_state_store32(&self->tnext, ((AETHER_STATE_LOAD(self->tnext) + 1) % 64));
#line 130 "std/supervise/module.ae"
if (AETHER_STATE_LOAD(self->tcount) < 64) {
                                                    {
#line 131 "std/supervise/module.ae"
aether_state_store32(&self->tcount, (AETHER_STATE_LOAD(self->tcount) + 1));
                                                    }
                                                }
#line 133 "std/supervise/module.ae"
int first = found;
                                                (void)first;
#line 134 "std/supervise/module.ae"
if (AETHER_STATE_LOAD(self->strategy) == 1) {
                                                    {
#line 135 "std/supervise/module.ae"
first = 0;
                                                    }
                                                }
#line 138 "std/supervise/module.ae"
if (AETHER_STATE_LOAD(self->strategy) != 0) {
                                                    {
#line 139 "std/supervise/module.ae"
int j = (AETHER_STATE_LOAD(self->count) - 1);
                                                        (void)j;
while (j >= first) {
                                                            {
#line 141 "std/supervise/module.ae"
if ((j != found) && (self->kids[aether_array_index((int64_t)(j), 32, "std/supervise/module.ae", 141)].phase == 1)) {
                                                                    {
#line 142 "std/supervise/module.ae"
(self->kids[aether_array_index((int64_t)(j), 32, "std/supervise/module.ae", 142)].phase = 3);
#line 143 "std/supervise/module.ae"
actors_kill(self->kids[aether_array_index((int64_t)(j), 32, "std/supervise/module.ae", 143)].ref);
                                                                    }
                                                                }
#line 145 "std/supervise/module.ae"
j = (j - 1);
                                                            }
                                                        }
                                                    }
                                                }
#line 151 "std/supervise/module.ae"
int j = first;
                                                (void)j;
while (j < AETHER_STATE_LOAD(self->count)) {
                                                    {
#line 154 "std/supervise/module.ae"
if ((j == found) || ((AETHER_STATE_LOAD(self->strategy) != 0) && (self->kids[aether_array_index((int64_t)(j), 32, "std/supervise/module.ae", 154)].restart != 2))) {
                                                            {
#line 155 "std/supervise/module.ae"
if ((self->kids[aether_array_index((int64_t)(j), 32, "std/supervise/module.ae", 155)].phase == 2) || (self->kids[aether_array_index((int64_t)(j), 32, "std/supervise/module.ae", 155)].phase == 3)) {
                                                                    {
#line 156 "std/supervise/module.ae"
(self->pending[aether_array_index((int64_t)(j), 32, "std/supervise/module.ae", 156)] = 1);
                                                                    }
                                                                }
                                                            }
                                                        }
#line 159 "std/supervise/module.ae"
j = (j + 1);
                                                    }
                                                }
#line 161 "std/supervise/module.ae"
{ void* _ae_to = (void*)((ActorBase*)self); Message _ae_imsg = {4, 0, 0, NULL, {NULL, 0, 0}}; ActorBase* _ae_send_target = (ActorBase*)_aether_send_target(_ae_to, "null_actor_send: send to a null actor reference at " "std/supervise/module.ae" ":161:33"); { int _ae_cid = aether_core_id_get(); if (_ae_cid >= 0 && _ae_cid == _ae_send_target->assigned_core) { scheduler_send_local(_ae_send_target, _ae_imsg); } else { scheduler_send_remote(_ae_send_target, _ae_imsg, _ae_cid); } } };
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

static AETHER_HOT void Supervisor_handle_SuperviseRestart(Supervisor* self, void* _ae_msg_data) {
    SuperviseRestart* _ae_pattern = (SuperviseRestart*)_ae_msg_data; (void)_ae_pattern;
#line 170 "std/supervise/module.ae"
int busy = 1;
    (void)busy;
    int i = 0; (void)i;
while ((busy == 1) && (AETHER_STATE_LOAD(self->stopping) == 0)) {
        {
#line 173 "std/supervise/module.ae"
i = 0;
while ((i < AETHER_STATE_LOAD(self->count)) && (self->pending[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 174)] == 0)) {
                {
#line 175 "std/supervise/module.ae"
i = (i + 1);
                }
            }
#line 177 "std/supervise/module.ae"
if (i == AETHER_STATE_LOAD(self->count)) {
                {
#line 178 "std/supervise/module.ae"
busy = 0;
                }
#line 179 "std/supervise/module.ae"
            } else {
if (self->kids[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 179)].phase == 3) {
                    {
#line 181 "std/supervise/module.ae"
busy = 0;
                    }
#line 182 "std/supervise/module.ae"
                } else {
                    {
#line 183 "std/supervise/module.ae"
int rc = actors_rebirth_begin(self->kids[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 183)].ref);
                        (void)rc;
#line 184 "std/supervise/module.ae"
if (rc == 0) {
                            {
#line 186 "std/supervise/module.ae"
{ void* _ae_to = (void*)((ActorBase*)self); Message _ae_imsg = {4, 0, 0, NULL, {NULL, 0, 0}}; ActorBase* _ae_send_target = (ActorBase*)_aether_send_target(_ae_to, "null_actor_send: send to a null actor reference at " "std/supervise/module.ae" ":186:25"); { int _ae_cid = aether_core_id_get(); if (_ae_cid >= 0 && _ae_cid == _ae_send_target->assigned_core) { scheduler_send_local(_ae_send_target, _ae_imsg); } else { scheduler_send_remote(_ae_send_target, _ae_imsg, _ae_cid); } } };
#line 187 "std/supervise/module.ae"
busy = 0;
                            }
#line 188 "std/supervise/module.ae"
                        } else {
if (rc < 0) {
                                {
#line 189 "std/supervise/module.ae"
aether_state_store32(&self->stopping, 1);
#line 190 "std/supervise/module.ae"
{ void* _ae_to = (void*)((ActorBase*)self); SuperviseGiveUp _ae_msg = { ._message_id = 5, .why = _aether_interp("supervisor gave up: child %s cannot be restarted", (const void*)(self->kids[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 190)].name)) }; _ae_msg.why = _aether_msg_str(_ae_msg.why, 1); if (!_ae_to) (void)(_aether_msg_release_SuperviseGiveUp(&_ae_msg)); aether_send_message((ActorBase*)_aether_send_target(_ae_to, "null_actor_send: send to a null actor reference at " "std/supervise/module.ae" ":190:25"), &_ae_msg, sizeof(SuperviseGiveUp)); };
#line 191 "std/supervise/module.ae"
busy = 0;
                                }
#line 192 "std/supervise/module.ae"
                            } else {
                                {
#line 193 "std/supervise/module.ae"
int failed = 0;
                                    (void)failed;
#line 194 "std/supervise/module.ae"
aether_actor_capture_begin();
#line 195 "std/supervise/module.ae"
                                    _AeClosure f = _aether_closure_retain(self->kids[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 195)].factory);
                                    aether_unwind_track((const void*)&f, _aether_closure_drop_unwind);
                                    (void)f;
#line 196 "std/supervise/module.ae"
                                    {
                                        int _aether_try_ctx_1 = _aether_ctx_depth;
                                        AetherJmpFrame* _aether_try_1 = aether_try_push();
                                        if (AETHER_SIGSETJMP(_aether_try_1->buf, 1) == 0) {
                                            {
#line 197 "std/supervise/module.ae"
((f.fn == (void(*)(void))_closure_fn_0) ? (void)((Calculator*(*)(void*))f.fn)(f.env) : (void)((int(*)(void*))_aether_callee_fn(f.fn, "empty_closure_call: call through an empty closure at " "std/supervise/module.ae" ":197:29"))(f.env));
                                            }
                                            aether_try_pop();
                                        } else {
                                            _aether_ctx_unwind(_aether_try_ctx_1);
                                            if (aether_exec_interrupting()) aether_exec_reraise();
                                            const char* e = _aether_try_1->reason ? _aether_try_1->reason : "panic";
                                            if (!_aether_try_1->reason_release) e = aether_uniform_heap_str(e, 0);
                                            aether_try_pop();
                                            {
                                                aether_unwind_track_str_place((const void*)&e, NULL);
                                                {
#line 199 "std/supervise/module.ae"
failed = 1;
                                                }
                                                /* deferred */ aether_unwind_forget((const void*)&e); aether_heap_str_free(e); e = NULL;
                                            }
                                            (void)e;
                                        }
                                    }
#line 201 "std/supervise/module.ae"
void* _c = aether_actor_capture_end();
                                    (void)_c;
#line 202 "std/supervise/module.ae"
int ok = actors_rebirth_end(self->kids[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 202)].ref);
                                    (void)ok;
#line 203 "std/supervise/module.ae"
if ((failed == 1) || (ok != 1)) {
                                        {
#line 204 "std/supervise/module.ae"
aether_state_store32(&self->stopping, 1);
#line 205 "std/supervise/module.ae"
{ void* _ae_to = (void*)((ActorBase*)self); SuperviseGiveUp _ae_msg = { ._message_id = 5, .why = _aether_interp("supervisor gave up: the restart of %s failed", (const void*)(self->kids[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 205)].name)) }; _ae_msg.why = _aether_msg_str(_ae_msg.why, 1); if (!_ae_to) (void)(_aether_msg_release_SuperviseGiveUp(&_ae_msg)); aether_send_message((ActorBase*)_aether_send_target(_ae_to, "null_actor_send: send to a null actor reference at " "std/supervise/module.ae" ":205:29"), &_ae_msg, sizeof(SuperviseGiveUp)); };
#line 206 "std/supervise/module.ae"
busy = 0;
                                        }
#line 207 "std/supervise/module.ae"
                                    } else {
                                        {
#line 208 "std/supervise/module.ae"
(self->kids[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 208)].phase = 1);
#line 209 "std/supervise/module.ae"
actors_link(self->kids[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 209)].ref);
#line 210 "std/supervise/module.ae"
aether_state_store32(&self->total, (AETHER_STATE_LOAD(self->total) + 1));
#line 211 "std/supervise/module.ae"
(self->pending[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 211)] = 0);
                                        }
                                    }
                                    aether_unwind_forget((const void*)&f);
                                    /* deferred */
    _aether_closure_env_release((*(_AeClosure*)&f).env); (*(_AeClosure*)&f).env = (void*)0;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

static AETHER_HOT void Supervisor_handle_SuperviseGiveUp(Supervisor* self, void* _ae_msg_data) {
    SuperviseGiveUp* _ae_pattern = (SuperviseGiveUp*)_ae_msg_data;
    const char* why = _ae_pattern->why;
#line 219 "std/supervise/module.ae"
aether_state_store32(&self->stopping, 1);
#line 220 "std/supervise/module.ae"
int j = (AETHER_STATE_LOAD(self->count) - 1);
    (void)j;
while (j >= 0) {
        {
#line 222 "std/supervise/module.ae"
if ((self->kids[aether_array_index((int64_t)(j), 32, "std/supervise/module.ae", 222)].phase == 1) || (self->kids[aether_array_index((int64_t)(j), 32, "std/supervise/module.ae", 222)].phase == 3)) {
                {
#line 223 "std/supervise/module.ae"
actors_kill(self->kids[aether_array_index((int64_t)(j), 32, "std/supervise/module.ae", 223)].ref);
                }
            }
#line 225 "std/supervise/module.ae"
j = (j - 1);
        }
    }
#line 227 "std/supervise/module.ae"
    aether_panic_capture_stack();
    aether_panic(why);
}

static AETHER_HOT void Supervisor_handle_SuperviseStop(Supervisor* self, void* _ae_msg_data) {
    SuperviseStop* _ae_pattern = (SuperviseStop*)_ae_msg_data; (void)_ae_pattern;
#line 231 "std/supervise/module.ae"
aether_state_store32(&self->stopping, 1);
#line 232 "std/supervise/module.ae"
int j = (AETHER_STATE_LOAD(self->count) - 1);
    (void)j;
while (j >= 0) {
        {
#line 234 "std/supervise/module.ae"
if (self->kids[aether_array_index((int64_t)(j), 32, "std/supervise/module.ae", 234)].phase == 1) {
                {
#line 235 "std/supervise/module.ae"
actors_kill(self->kids[aether_array_index((int64_t)(j), 32, "std/supervise/module.ae", 235)].ref);
                }
            }
#line 237 "std/supervise/module.ae"
j = (j - 1);
        }
    }
#line 239 "std/supervise/module.ae"
actors_stop();
}

typedef void (*Supervisor_MessageHandler)(Supervisor*, void*);
static Supervisor_MessageHandler Supervisor_handlers[256] = {0};
static int Supervisor_handlers_initialized = 0;

static AETHER_MAYBE_UNUSED void _aether_init_handlers_Supervisor(Supervisor* self) {
    if (Supervisor_handlers_initialized) return;
    Supervisor_handlers[3] = Supervisor_handle_SuperviseStart;
    Supervisor_handlers[254] = Supervisor_handle_Down;
    Supervisor_handlers[4] = Supervisor_handle_SuperviseRestart;
    Supervisor_handlers[5] = Supervisor_handle_SuperviseGiveUp;
    Supervisor_handlers[6] = Supervisor_handle_SuperviseStop;
    Supervisor_handlers_initialized = 1;
}

void _aether_step_Supervisor(Supervisor* self) {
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
        [3] = &&handle_SuperviseStart,
        [254] = &&handle_Down,
        [4] = &&handle_SuperviseRestart,
        [5] = &&handle_SuperviseGiveUp,
        [6] = &&handle_SuperviseStop,
    };
    if (likely(_ae_msg_id >= 0 && _ae_msg_id < 256 && dispatch_table[_ae_msg_id])) {
        goto *dispatch_table[_ae_msg_id];
    }
    #else
    // MSVC: switch-case dispatch fallback
    switch (_ae_msg_id) {
    case 3: goto handle_SuperviseStart;
    case 254: goto handle_Down;
    case 4: goto handle_SuperviseRestart;
    case 5: goto handle_SuperviseGiveUp;
    case 6: goto handle_SuperviseStop;
    default: break;
    }
    #endif
    aether_message_drop(&self->_aether_base, &msg);
    return;  // Unknown message type
    
    handle_SuperviseStart:
        if (unlikely(_ae_msg_data != NULL)) {
            self->_aether_base.step_payload = _ae_msg_data;
            self->_aether_base.step_type = _ae_msg_id;
            Supervisor_handle_SuperviseStart(self, _ae_msg_data);
            self->_aether_base.step_payload = NULL;
        } else {
            Supervisor_handle_SuperviseStart(self, _ae_msg_data);
        }
        aether_message_payload_done(_ae_msg_data, &self->_aether_step_inline);
        return;
    
    handle_Down:
        if (!aether_down_accept(&self->_aether_base, &msg)) {
            aether_message_drop(&self->_aether_base, &msg);
            return;
        }
        self->_aether_base.step_payload = _ae_msg_data;
        self->_aether_base.step_type = _ae_msg_id;
        Supervisor_handle_Down(self, _ae_msg_data);
        self->_aether_base.step_payload = NULL;
        _aether_msg_release_Down((Down*)_ae_msg_data);
        aether_message_payload_done(_ae_msg_data, &self->_aether_step_inline);
        return;
    
    handle_SuperviseRestart:
        if (unlikely(_ae_msg_data != NULL)) {
            self->_aether_base.step_payload = _ae_msg_data;
            self->_aether_base.step_type = _ae_msg_id;
            Supervisor_handle_SuperviseRestart(self, _ae_msg_data);
            self->_aether_base.step_payload = NULL;
        } else {
            Supervisor_handle_SuperviseRestart(self, _ae_msg_data);
        }
        aether_message_payload_done(_ae_msg_data, &self->_aether_step_inline);
        return;
    
    handle_SuperviseGiveUp:
        self->_aether_base.step_payload = _ae_msg_data;
        self->_aether_base.step_type = _ae_msg_id;
        Supervisor_handle_SuperviseGiveUp(self, _ae_msg_data);
        self->_aether_base.step_payload = NULL;
        _aether_msg_release_SuperviseGiveUp((SuperviseGiveUp*)_ae_msg_data);
        aether_message_payload_done(_ae_msg_data, &self->_aether_step_inline);
        return;
    
    handle_SuperviseStop:
        if (unlikely(_ae_msg_data != NULL)) {
            self->_aether_base.step_payload = _ae_msg_data;
            self->_aether_base.step_type = _ae_msg_id;
            Supervisor_handle_SuperviseStop(self, _ae_msg_data);
            self->_aether_base.step_payload = NULL;
        } else {
            Supervisor_handle_SuperviseStop(self, _ae_msg_data);
        }
        aether_message_payload_done(_ae_msg_data, &self->_aether_step_inline);
        return;
    
}

Supervisor* spawn_Supervisor(int preferred_core) {
    // AETHER_SINGLE_CORE=1 forces all actors to core 0 (eliminates cross-core overhead)
    static _Atomic int _ae_single_core_cached = -1;
    int _ae_single_core = atomic_load_explicit(&_ae_single_core_cached, memory_order_relaxed);
    if (_ae_single_core < 0) {
        _ae_single_core = (getenv("AETHER_SINGLE_CORE") != NULL);
        atomic_store_explicit(&_ae_single_core_cached, _ae_single_core, memory_order_relaxed);
    }
    int core = (preferred_core >= 0) ? preferred_core : (_ae_single_core ? 0 : -1);
    Supervisor* actor = (Supervisor*)scheduler_spawn_actor(core, (void (*)(void*))_aether_step_Supervisor, sizeof(Supervisor));
    if (!actor) return NULL;
    
    actor->strategy = 0;
    actor->max_restarts = 3;
    actor->within_ns = 0;
    actor->within_secs = 0;
    memset((void*)actor->kids, 0, sizeof(actor->kids));
    actor->count = 0;
    memset((void*)actor->pending, 0, sizeof(actor->pending));
    memset((void*)actor->times, 0, sizeof(actor->times));
    actor->tnext = 0;
    actor->tcount = 0;
    actor->total = 0;
    actor->stopping = 0;
    if (actor->_aether_base.destroy_state != _aether_state_drop_Supervisor)
        actor->_aether_base.destroy_state = _aether_state_drop_Supervisor;   /* #2528 */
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

void _aether_send_Supervisor(Supervisor* actor, int type, int payload) {
    Message msg = {type, 0, payload, NULL};
    if (atomic_load_explicit(&actor->_aether_base.assigned_core, memory_order_relaxed) == aether_core_id_get()) {
        scheduler_send_local((ActorBase*)actor, msg);
    } else {
        scheduler_send_remote((ActorBase*)actor, msg, aether_core_id_get());
    }
}

#line 244 "std/supervise/module.ae"
static inline AETHER_MAYBE_UNUSED supervise_SuperviseSpec* supervise_spec_new(void) {
#line 245 "std/supervise/module.ae"
supervise_SuperviseSpec* s = ((supervise_SuperviseSpec*)_aether_alloc(sizeof(supervise_SuperviseSpec), 1, "out of memory in heap.new"));
#line 246 "std/supervise/module.ae"
(s->count = 0);
#line 247 "std/supervise/module.ae"
    {
        supervise_SuperviseSpec* _ae_builder_ret = s;
#line 247 "std/supervise/module.ae"
#line 247 "std/supervise/module.ae"
        return _ae_builder_ret;
    }
}

#line 250 "std/supervise/module.ae"
static inline AETHER_MAYBE_UNUSED void supervise_spec_free(void* p) {
#line 251 "std/supervise/module.ae"
_aether_heap_free_supervise_SuperviseSpec(((supervise_SuperviseSpec*)(p)));
}

#line 258 "std/supervise/module.ae"
static AETHER_MAYBE_UNUSED Supervisor* supervise_start(const char* strategy, int max_restarts, int within_secs, void* _builder) {
#line 260 "std/supervise/module.ae"
int st = 0;
#line 261 "std/supervise/module.ae"
if (string_equals(strategy, ((const char*)&_ae_slit_a8e02bc08cc32633))) {
        {
#line 262 "std/supervise/module.ae"
st = 1;
        }
#line 263 "std/supervise/module.ae"
    } else {
if (string_equals(strategy, ((const char*)&_ae_slit_9c2f29d3a751eb3c))) {
            {
#line 264 "std/supervise/module.ae"
st = 2;
            }
#line 265 "std/supervise/module.ae"
        } else {
if (!string_equals(strategy, ((const char*)&_ae_slit_202770c0cfc27fc4))) {
                {
#line 266 "std/supervise/module.ae"
                    aether_panic_capture_stack();
                    aether_panic_owned(_aether_interp("supervise.start: strategy \"%s\" is not one_for_one, one_for_all or rest_for_one", (const void*)(strategy)), aether_unwind_free_str);
                }
            }
        }
    }
#line 268 "std/supervise/module.ae"
Supervisor* sup = spawn_Supervisor(-1);
#line 269 "std/supervise/module.ae"
(sup->strategy = st);
#line 270 "std/supervise/module.ae"
(sup->max_restarts = max_restarts);
#line 271 "std/supervise/module.ae"
(sup->within_secs = within_secs);
#line 272 "std/supervise/module.ae"
(sup->within_ns = (((int64_t)(within_secs)) * (int64_t)1000000 * (int64_t)1000));
#line 273 "std/supervise/module.ae"
if (_builder != NULL) {
        {
#line 274 "std/supervise/module.ae"
supervise_SuperviseSpec* s = ((supervise_SuperviseSpec*)(_builder));
#line 275 "std/supervise/module.ae"
int i = 0;
while (i < s->count) {
                {
#line 277 "std/supervise/module.ae"
                    { supervise_SuperviseChild* _ae_sp = &(sup->kids[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 277)]);
                    { supervise_SuperviseChild _ae_old = (*_ae_sp); (*_ae_sp) = _aether_copy_supervise_SuperviseChild(s->kids[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 277)]);
    supervise_SuperviseChild_publish(&(*_ae_sp));
    _aether_drop_supervise_SuperviseChild(&_ae_old);
                    }
                    }
#line 278 "std/supervise/module.ae"
i = (i + 1);
                }
            }
#line 280 "std/supervise/module.ae"
(sup->count = s->count);
#line 281 "std/supervise/module.ae"
_aether_heap_free_supervise_SuperviseSpec(s);
        }
    }
#line 285 "std/supervise/module.ae"
int i = 0;
    int failed = 0;
    _AeClosure f = {0};
    aether_unwind_track((const void*)&f, _aether_closure_drop_unwind);
    void* r = NULL;
while (i < atomic_load(&sup->count)) {
        {
#line 287 "std/supervise/module.ae"
failed = 0;
#line 288 "std/supervise/module.ae"
aether_actor_capture_begin();
#line 289 "std/supervise/module.ae"
            { _AeClosure _ae_old = f; f = _aether_closure_retain(sup->kids[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 289)].factory);
    _aether_closure_env_release(_ae_old.env); _ae_old.env = (void*)0;
            }
#line 290 "std/supervise/module.ae"
            {
                int _aether_try_ctx_2 = _aether_ctx_depth;
                AetherJmpFrame* _aether_try_2 = aether_try_push();
                if (AETHER_SIGSETJMP(_aether_try_2->buf, 1) == 0) {
                    {
#line 291 "std/supervise/module.ae"
((f.fn == (void(*)(void))_closure_fn_0) ? (void)((Calculator*(*)(void*))f.fn)(f.env) : (void)((int(*)(void*))_aether_callee_fn(f.fn, "empty_closure_call: call through an empty closure at " "std/supervise/module.ae" ":291:13"))(f.env));
                    }
                    aether_try_pop();
                } else {
                    _aether_ctx_unwind(_aether_try_ctx_2);
                    if (aether_exec_interrupting()) aether_exec_reraise();
                    const char* e = _aether_try_2->reason ? _aether_try_2->reason : "panic";
                    if (!_aether_try_2->reason_release) e = aether_uniform_heap_str(e, 0);
                    aether_try_pop();
                    {
                        aether_unwind_track_str_place((const void*)&e, NULL);
                        {
#line 293 "std/supervise/module.ae"
failed = 1;
                        }
                        /* deferred */ aether_unwind_forget((const void*)&e); aether_heap_str_free(e); e = NULL;
                    }
                    (void)e;
                }
            }
#line 295 "std/supervise/module.ae"
r = aether_actor_capture_end();
#line 296 "std/supervise/module.ae"
if ((failed == 1) || (r == NULL)) {
                {
#line 297 "std/supervise/module.ae"
                    aether_panic_capture_stack();
                    aether_panic_owned(_aether_interp("supervise.start: child %s did not start", (const void*)(sup->kids[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 297)].name)), aether_unwind_free_str);
                }
            }
#line 299 "std/supervise/module.ae"
(sup->kids[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 299)].ref = r);
#line 300 "std/supervise/module.ae"
(sup->kids[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 300)].phase = 1);
#line 301 "std/supervise/module.ae"
i = (i + 1);
        }
    }
#line 303 "std/supervise/module.ae"
{ void* _ae_to = (void*)(sup); Message _ae_imsg = {3, 0, 0, NULL, {NULL, 0, 0}}; scheduler_send_remote((ActorBase*)_aether_send_target(_ae_to, "null_actor_send: send to a null actor reference at " "std/supervise/module.ae" ":303:5"), _ae_imsg, aether_core_id_get()); };
#line 304 "std/supervise/module.ae"
    {
        Supervisor* _ae_builder_ret = sup;
#line 304 "std/supervise/module.ae"
        aether_unwind_forget((const void*)&f);
        /* deferred */
    _aether_closure_env_release((*(_AeClosure*)&f).env); (*(_AeClosure*)&f).env = (void*)0;
#line 304 "std/supervise/module.ae"
        return _ae_builder_ret;
    }
    aether_unwind_forget((const void*)&f);
    /* deferred */
    _aether_closure_env_release((*(_AeClosure*)&f).env); (*(_AeClosure*)&f).env = (void*)0;
}

#line 309 "std/supervise/module.ae"
static inline AETHER_MAYBE_UNUSED void supervise_child(void* _ctx, const char* name, _AeClosure factory) {
#line 310 "std/supervise/module.ae"
supervise_add_child(_ctx, name, factory, ((const char*)&_ae_slit_117eb089f60f5085));
}

#line 319 "std/supervise/module.ae"
static inline AETHER_MAYBE_UNUSED void supervise_add_child(void* ctx, const char* name, _AeClosure factory, const char* restart) {
#line 320 "std/supervise/module.ae"
if (ctx == NULL) {
        {
#line 321 "std/supervise/module.ae"
            return;
        }
    }
#line 323 "std/supervise/module.ae"
supervise_SuperviseSpec* s = ((supervise_SuperviseSpec*)(ctx));
#line 324 "std/supervise/module.ae"
if (s->count >= ae_const_supervise_MAX_CHILDREN) {
        {
#line 325 "std/supervise/module.ae"
            aether_panic_capture_stack();
            aether_panic_owned(_aether_interp("supervise.child: more than %d children", (int)ae_const_supervise_MAX_CHILDREN), aether_unwind_free_str);
        }
    }
#line 327 "std/supervise/module.ae"
int k = 0;
#line 328 "std/supervise/module.ae"
if (string_equals(restart, ((const char*)&_ae_slit_0e7d26541441cb9d))) {
        {
#line 329 "std/supervise/module.ae"
k = 1;
        }
#line 330 "std/supervise/module.ae"
    } else {
if (string_equals(restart, ((const char*)&_ae_slit_05bd39f06f76d6bc))) {
            {
#line 331 "std/supervise/module.ae"
k = 2;
            }
#line 332 "std/supervise/module.ae"
        } else {
if (!string_equals(restart, ((const char*)&_ae_slit_117eb089f60f5085))) {
                {
#line 333 "std/supervise/module.ae"
                    aether_panic_capture_stack();
                    aether_panic_owned(_aether_interp("supervise.child: restart \"%s\" is not permanent, transient or temporary", (const void*)(restart)), aether_unwind_free_str);
                }
            }
        }
    }
#line 335 "std/supervise/module.ae"
    { supervise_SuperviseChild* _ae_ep = &(s->kids[aether_array_index((int64_t)(s->count), 32, "std/supervise/module.ae", 335)]); _aether_store_supervise_SuperviseChild(_ae_ep, (supervise_SuperviseChild){.name = aether_uniform_heap_str((const char*)(name), 0), .factory = _aether_closure_retain(factory), .restart = k, .ref = NULL, .phase = 0}); supervise_SuperviseChild_publish((supervise_SuperviseChild*)_ae_ep); }
#line 336 "std/supervise/module.ae"
(s->count = (s->count + 1));
}

#line 340 "std/supervise/module.ae"
static AETHER_MAYBE_UNUSED void* supervise_which(Supervisor* sup, const char* name) {
#line 341 "std/supervise/module.ae"
int i = 0;
#line 342 "std/supervise/module.ae"
int at = ae_const_supervise_MAX_CHILDREN;
while (i < atomic_load(&sup->count)) {
        {
#line 344 "std/supervise/module.ae"
if (string_equals(sup->kids[aether_array_index((int64_t)(i), 32, "std/supervise/module.ae", 344)].name, name)) {
                {
#line 345 "std/supervise/module.ae"
at = i;
                }
            }
#line 347 "std/supervise/module.ae"
i = (i + 1);
        }
    }
#line 349 "std/supervise/module.ae"
    {
        void* _ae_builder_ret = sup->kids[aether_array_index((int64_t)(at), 32, "std/supervise/module.ae", 349)].ref;
#line 349 "std/supervise/module.ae"
#line 349 "std/supervise/module.ae"
        return _ae_builder_ret;
    }
}

#line 353 "std/supervise/module.ae"
static inline AETHER_MAYBE_UNUSED int supervise_restarts(Supervisor* sup) {
#line 354 "std/supervise/module.ae"
    {
        int _ae_builder_ret = atomic_load(&sup->total);
#line 354 "std/supervise/module.ae"
#line 354 "std/supervise/module.ae"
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
    aether_panic_install_signal_handlers();
    int main_exit_ret = 0;
    
    // Initialize Aether runtime with auto-detected optimizations
    // TIER 1 (always-on): Actor pooling, Direct send, Adaptive batching
    // TIER 2 (auto-detect): SIMD (if AVX2/NEON), MWAIT (if supported)
    int num_cores = cpu_recommend_cores();
    scheduler_init(num_cores);  // Auto-detects hardware capabilities
    #ifdef AETHER_TRACE
    extern void aether_trace_register_message_names(const char* const*, int, int);
static const char* const _aether_trace_msg_names[255] = {
    [0] = "Divide",
    [1] = "Handled",
    [2] = "Watch",
    [3] = "SuperviseStart",
    [4] = "SuperviseRestart",
    [5] = "SuperviseGiveUp",
    [6] = "SuperviseStop",
    [254] = "Down",
};
    aether_trace_register_message_names(_aether_trace_msg_names, 255, 0);
    #endif
    
    
    #ifdef AETHER_VERBOSE
    aether_print_config_once();
    #endif
    
    scheduler_start();
    aether_core_id_set(-1);  // Main thread is not a scheduler thread
    
void* _ae_bcfg0; _AeClosure _ae_ad_3; int _ae_ad_3_j; _AE_C11_ONLY(void* _ae_at0;)     {
#line 49 "examples/02-actors/13-supervisor.ae"
        _ae_bcfg0 = (void*)(intptr_t)supervise_spec_new();
        _aether_ctx_push(_ae_bcfg0);
        {
            int _ae_ctxd0 = _aether_ctx_depth - 1; aether_unwind_track((const void*)&_ae_ctxd0, _aether_ctx_unwind_at);
            void* _ae_cfg_own0 = _ae_bcfg0;
            _aether_ctx_own(_ae_bcfg0, supervise_spec_free);
#line 50 "examples/02-actors/13-supervisor.ae"
(_ae_ad_3 = (_AeClosure){ .fn = (void(*)(void))_closure_fn_0, .env = NULL }, _ae_ad_3_j = aether_unwind_track((const void*)&_ae_ad_3, _aether_closure_drop_unwind), supervise_child(_aether_ctx_get(), ((const char*)&_ae_slit_2ea3a3998f4333ad), _ae_ad_3), aether_unwind_forget_tok(_ae_ad_3_j, (const void*)&_ae_ad_3), _aether_closure_env_release(_ae_ad_3.env));
            _ae_cfg_own0 = NULL;
            if (_ae_cfg_own0) supervise_spec_free(_ae_cfg_own0);
            aether_unwind_forget((const void*)&_ae_ctxd0); _aether_ctx_pop();
        }
#line 49 "examples/02-actors/13-supervisor.ae"
Supervisor* sup = supervise_start(((const char*)&_ae_slit_202770c0cfc27fc4), 2, 60, _ae_bcfg0);
#line 52 "examples/02-actors/13-supervisor.ae"
Watcher* watcher = spawn_Watcher(-1);
#line 53 "examples/02-actors/13-supervisor.ae"
{ void* _ae_to = (void*)(watcher); Watch _ae_msg = { ._message_id = 2, .who = sup }; aether_send_message((ActorBase*)_aether_send_target(_ae_to, "null_actor_send: send to a null actor reference at " "examples/02-actors/13-supervisor.ae" ":53:5"), &_ae_msg, sizeof(Watch)); };
#line 54 "examples/02-actors/13-supervisor.ae"
void* calc = supervise_which(sup, ((const char*)&_ae_slit_2ea3a3998f4333ad));
#line 56 "examples/02-actors/13-supervisor.ae"
{ void* _ae_to = (void*)(calc); Divide _ae_msg = { ._message_id = 0, .a = 10, .b = 2 }; aether_send_message((ActorBase*)_aether_send_target(_ae_to, "null_actor_send: send to a null actor reference at " "examples/02-actors/13-supervisor.ae" ":56:5"), &_ae_msg, sizeof(Divide)); };
#line 57 "examples/02-actors/13-supervisor.ae"
{ void* _ae_to = (void*)(calc); Divide _ae_msg = { ._message_id = 0, .a = 1, .b = 0 }; aether_send_message((ActorBase*)_aether_send_target(_ae_to, "null_actor_send: send to a null actor reference at " "examples/02-actors/13-supervisor.ae" ":57:5"), &_ae_msg, sizeof(Divide)); };
#line 58 "examples/02-actors/13-supervisor.ae"
scheduler_wait();
#line 59 "examples/02-actors/13-supervisor.ae"
{ void* _ae_to = (void*)(calc); Divide _ae_msg = { ._message_id = 0, .a = 9, .b = 3 }; aether_send_message((ActorBase*)_aether_send_target(_ae_to, "null_actor_send: send to a null actor reference at " "examples/02-actors/13-supervisor.ae" ":59:5"), &_ae_msg, sizeof(Divide)); };
#line 60 "examples/02-actors/13-supervisor.ae"
scheduler_wait();
#line 61 "examples/02-actors/13-supervisor.ae"
int n = 
#if AETHER_GCC_COMPAT
({ void* _ae_ask_to = (void*)(calc); Handled _ae_msg = { ._message_id = 1 }; int _ae_ask_val = {0}; (void)scheduler_ask_value((ActorBase*)_aether_send_target(_ae_ask_to, "null_actor_ask: ask to a null actor reference at " "examples/02-actors/13-supervisor.ae" ":61:13"), &_ae_msg, sizeof(Handled), 5000, NULL, AETHER_REPLY_NUMBER(int), (void*)&_ae_ask_val, sizeof(_ae_ask_val)); _ae_ask_val; })
#else
_AE_SEQ_OPEN _AE_SEQ_LET(_ae_at0) (void*)(calc) _AE_SEQ_NEXT (*(int*)scheduler_ask_value((ActorBase*)_aether_send_target(_ae_at0, "null_actor_ask: ask to a null actor reference at " "examples/02-actors/13-supervisor.ae" ":61:13"), &(Handled){ ._message_id = 1 }, sizeof(Handled), 5000, NULL, AETHER_REPLY_NUMBER(int), (void*)&(int){0}, sizeof(int))) _AE_SEQ_CLOSE
#endif
;
#line 62 "examples/02-actors/13-supervisor.ae"
{ int _ae_ad_4 = (int)(supervise_restarts(sup)); int _ae_ad_5 = (int)(n); _aether_interp_print("restarts: %d, handled since: %d\n", (int)_ae_ad_4, (int)_ae_ad_5); };
#line 64 "examples/02-actors/13-supervisor.ae"
{ void* _ae_to = (void*)(calc); Divide _ae_msg = { ._message_id = 0, .a = 1, .b = 0 }; aether_send_message((ActorBase*)_aether_send_target(_ae_to, "null_actor_send: send to a null actor reference at " "examples/02-actors/13-supervisor.ae" ":64:5"), &_ae_msg, sizeof(Divide)); };
#line 65 "examples/02-actors/13-supervisor.ae"
scheduler_wait();
#line 66 "examples/02-actors/13-supervisor.ae"
{ void* _ae_to = (void*)(calc); Divide _ae_msg = { ._message_id = 0, .a = 1, .b = 0 }; aether_send_message((ActorBase*)_aether_send_target(_ae_to, "null_actor_send: send to a null actor reference at " "examples/02-actors/13-supervisor.ae" ":66:5"), &_ae_msg, sizeof(Divide)); };
#line 67 "examples/02-actors/13-supervisor.ae"
scheduler_wait();
    }
    
    // Wait for quiescence, stop scheduler threads, and join them
    scheduler_shutdown();
    
    return aether_main_status(main_exit_ret);
}
// Closure definitions
static Calculator* _closure_fn_0(void* _ae_env_p) {
    _closure_env_0* _ae_env = (_closure_env_0*)_ae_env_p;
    (void)_ae_env;
#line 50 "examples/02-actors/13-supervisor.ae"
    {
        Calculator* _ae_builder_ret = spawn_Calculator(-1);
#line 50 "examples/02-actors/13-supervisor.ae"
#line 50 "examples/02-actors/13-supervisor.ae"
        return _ae_builder_ret;
    }
}

/* A dropped message's owned fields, by type (#3142). */
static void _aether_release_message(int type, void* payload) {
    switch (type) {
    case 254: _aether_msg_release_Down((Down*)payload); break;
    case 5: _aether_msg_release_SuperviseGiveUp((SuperviseGiveUp*)payload); break;
    default: break;
    }
}

