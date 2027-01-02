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
static const char _ae_slit_cbf29ce484222325_bytes[] = "";
static const _AeStaticStr _ae_slit_cbf29ce484222325 = { 0xAE57C0DEu, 0x7FFFFFFF, 0, 1, (char*)_ae_slit_cbf29ce484222325_bytes };
static const char _ae_slit_4968aa9c5544850e_bytes[] = "list.at: the list is null";
static const _AeStaticStr _ae_slit_4968aa9c5544850e = { 0xAE57C0DEu, 0x7FFFFFFF, 25, 26, (char*)_ae_slit_4968aa9c5544850e_bytes };
static const char _ae_slit_987b3535d2076c14_bytes[] = "null list";
static const _AeStaticStr _ae_slit_987b3535d2076c14 = { 0xAE57C0DEu, 0x7FFFFFFF, 9, 10, (char*)_ae_slit_987b3535d2076c14_bytes };
static const char _ae_slit_a8e0aadbc74149a1_bytes[] = "index out of range";
static const _AeStaticStr _ae_slit_a8e0aadbc74149a1 = { 0xAE57C0DEu, 0x7FFFFFFF, 18, 19, (char*)_ae_slit_a8e0aadbc74149a1_bytes };
static const char _ae_slit_07605f1c8d2c9d62_bytes[] = "not a string";
static const _AeStaticStr _ae_slit_07605f1c8d2c9d62 = { 0xAE57C0DEu, 0x7FFFFFFF, 12, 13, (char*)_ae_slit_07605f1c8d2c9d62_bytes };
static const char _ae_slit_af63aa4c86019796_bytes[] = "7";
static const _AeStaticStr _ae_slit_af63aa4c86019796 = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63aa4c86019796_bytes };
static const char _ae_slit_af63b54c8601aa47_bytes[] = "8";
static const _AeStaticStr _ae_slit_af63b54c8601aa47 = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63b54c8601aa47_bytes };
static const char _ae_slit_af63b44c8601a894_bytes[] = "9";
static const _AeStaticStr _ae_slit_af63b44c8601a894 = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63b44c8601a894_bytes };
static const char _ae_slit_af63a64c860190ca_bytes[] = "+";
static const _AeStaticStr _ae_slit_af63a64c860190ca = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63a64c860190ca_bytes };
static const char _ae_slit_af63a94c860195e3_bytes[] = "4";
static const _AeStaticStr _ae_slit_af63a94c860195e3 = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63a94c860195e3_bytes };
static const char _ae_slit_af63a84c86019430_bytes[] = "5";
static const _AeStaticStr _ae_slit_af63a84c86019430 = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63a84c86019430_bytes };
static const char _ae_slit_af63ab4c86019949_bytes[] = "6";
static const _AeStaticStr _ae_slit_af63ab4c86019949 = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63ab4c86019949_bytes };
static const char _ae_slit_af63a04c86018698_bytes[] = "-";
static const _AeStaticStr _ae_slit_af63a04c86018698 = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63a04c86018698_bytes };
static const char _ae_slit_af63ac4c86019afc_bytes[] = "1";
static const _AeStaticStr _ae_slit_af63ac4c86019afc = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63ac4c86019afc_bytes };
static const char _ae_slit_af63af4c8601a015_bytes[] = "2";
static const _AeStaticStr _ae_slit_af63af4c8601a015 = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63af4c8601a015_bytes };
static const char _ae_slit_af63ae4c86019e62_bytes[] = "3";
static const _AeStaticStr _ae_slit_af63ae4c86019e62 = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63ae4c86019e62_bytes };
static const char _ae_slit_af63a74c8601927d_bytes[] = "*";
static const _AeStaticStr _ae_slit_af63a74c8601927d = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63a74c8601927d_bytes };
static const char _ae_slit_af63ad4c86019caf_bytes[] = "0";
static const _AeStaticStr _ae_slit_af63ad4c86019caf = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63ad4c86019caf_bytes };
static const char _ae_slit_af63de4c8601eff2_bytes[] = "c";
static const _AeStaticStr _ae_slit_af63de4c8601eff2 = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63de4c8601eff2_bytes };
static const char _ae_slit_af63b04c8601a1c8_bytes[] = "=";
static const _AeStaticStr _ae_slit_af63b04c8601a1c8 = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63b04c8601a1c8_bytes };
static const char _ae_slit_af63a24c860189fe_bytes[] = "/";
static const _AeStaticStr _ae_slit_af63a24c860189fe = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63a24c860189fe_bytes };
typedef struct { const char* _0; const char* _1; } _tuple_string_string;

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
static const int ae_const_ESC = (27);
static const int ae_const_UP = (65);
static const int ae_const_DOWN = (66);
static const int ae_const_RIGHT = (67);
static const int ae_const_LEFT = (68);
static const int ae_const_SPACE = (32);
static const int ae_const_ENTER = (10);
static const int ae_const_PLUS = (43);
static const int ae_const_MINUS = (45);
static const int ae_const_STAR = (42);
static const int ae_const_SLASH = (47);
static const int ae_const_EQUAL = (61);
static const int ae_const_KEY_C = (99);
static const int ae_const_KEY_Q = (113);
// Forward declarations
void* grid(void);
void free_grid(void*);
void btn(void*, const char*, _AeClosure);
int apply(int, int, int);
void render(void*, int, int, int, int);
static inline AETHER_MAYBE_UNUSED void* list_at(void*, int);
static inline AETHER_MAYBE_UNUSED _tuple_string_string list_get_string(void*, int);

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

static void _closure_fn_0(void* _ae_env_p, void* n, int d);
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

static void _closure_fn_1(void* _ae_env_p, void* n, void* p, void* o, int v);
typedef struct {
    _AE_ENV_HEAD_FIELDS
    _AeClosure digit;
    void* num;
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
    _aether_closure_env_release(_ae_ce->digit.env);
    free(_ae_p);
}

static void _closure_fn_2(void* _ae_env_p);
#if !AETHER_GCC_COMPAT
static void* _aether_make_env_2(_AeClosure digit, void* num);
#endif
typedef struct {
    _AE_ENV_HEAD_FIELDS
    _AeClosure digit;
    void* num;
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
    _aether_closure_env_release(_ae_ce->digit.env);
    free(_ae_p);
}

static void _closure_fn_3(void* _ae_env_p);
#if !AETHER_GCC_COMPAT
static void* _aether_make_env_3(_AeClosure digit, void* num);
#endif
typedef struct {
    _AE_ENV_HEAD_FIELDS
    _AeClosure digit;
    void* num;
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
    _aether_closure_env_release(_ae_ce->digit.env);
    free(_ae_p);
}

static void _closure_fn_4(void* _ae_env_p);
#if !AETHER_GCC_COMPAT
static void* _aether_make_env_4(_AeClosure digit, void* num);
#endif
typedef struct {
    _AE_ENV_HEAD_FIELDS
    _AeClosure set_op;
    void* num;
    void* prev;
    void* op;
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
    _aether_closure_env_release(_ae_ce->set_op.env);
    free(_ae_p);
}

static void _closure_fn_5(void* _ae_env_p);
#if !AETHER_GCC_COMPAT
static void* _aether_make_env_5(_AeClosure set_op, void* num, void* prev, void* op);
#endif
typedef struct {
    _AE_ENV_HEAD_FIELDS
    _AeClosure digit;
    void* num;
} _closure_env_6;

static void _closure_env_6_teardown(void* _ae_p);
static AETHER_MAYBE_UNUSED void _closure_env_6_free(void* _ae_p) {
    if (!_ae_p) return;
    _closure_env_6* _ae_ce = (_closure_env_6*)_ae_p;
    if (atomic_fetch_sub_explicit(&_ae_ce->_ae_refs, 1, memory_order_acq_rel) != 1) return;
    _ae_ce->_ae_dtor = _closure_env_6_teardown;
    aether_teardown(_ae_p);
}

static void _closure_env_6_teardown(void* _ae_p) {
    _closure_env_6* _ae_ce = (_closure_env_6*)_ae_p;
    _aether_closure_env_release(_ae_ce->digit.env);
    free(_ae_p);
}

static void _closure_fn_6(void* _ae_env_p);
#if !AETHER_GCC_COMPAT
static void* _aether_make_env_6(_AeClosure digit, void* num);
#endif
typedef struct {
    _AE_ENV_HEAD_FIELDS
    _AeClosure digit;
    void* num;
} _closure_env_7;

static void _closure_env_7_teardown(void* _ae_p);
static AETHER_MAYBE_UNUSED void _closure_env_7_free(void* _ae_p) {
    if (!_ae_p) return;
    _closure_env_7* _ae_ce = (_closure_env_7*)_ae_p;
    if (atomic_fetch_sub_explicit(&_ae_ce->_ae_refs, 1, memory_order_acq_rel) != 1) return;
    _ae_ce->_ae_dtor = _closure_env_7_teardown;
    aether_teardown(_ae_p);
}

static void _closure_env_7_teardown(void* _ae_p) {
    _closure_env_7* _ae_ce = (_closure_env_7*)_ae_p;
    _aether_closure_env_release(_ae_ce->digit.env);
    free(_ae_p);
}

static void _closure_fn_7(void* _ae_env_p);
#if !AETHER_GCC_COMPAT
static void* _aether_make_env_7(_AeClosure digit, void* num);
#endif
typedef struct {
    _AE_ENV_HEAD_FIELDS
    _AeClosure digit;
    void* num;
} _closure_env_8;

static void _closure_env_8_teardown(void* _ae_p);
static AETHER_MAYBE_UNUSED void _closure_env_8_free(void* _ae_p) {
    if (!_ae_p) return;
    _closure_env_8* _ae_ce = (_closure_env_8*)_ae_p;
    if (atomic_fetch_sub_explicit(&_ae_ce->_ae_refs, 1, memory_order_acq_rel) != 1) return;
    _ae_ce->_ae_dtor = _closure_env_8_teardown;
    aether_teardown(_ae_p);
}

static void _closure_env_8_teardown(void* _ae_p) {
    _closure_env_8* _ae_ce = (_closure_env_8*)_ae_p;
    _aether_closure_env_release(_ae_ce->digit.env);
    free(_ae_p);
}

static void _closure_fn_8(void* _ae_env_p);
#if !AETHER_GCC_COMPAT
static void* _aether_make_env_8(_AeClosure digit, void* num);
#endif
typedef struct {
    _AE_ENV_HEAD_FIELDS
    _AeClosure set_op;
    void* num;
    void* prev;
    void* op;
} _closure_env_9;

static void _closure_env_9_teardown(void* _ae_p);
static AETHER_MAYBE_UNUSED void _closure_env_9_free(void* _ae_p) {
    if (!_ae_p) return;
    _closure_env_9* _ae_ce = (_closure_env_9*)_ae_p;
    if (atomic_fetch_sub_explicit(&_ae_ce->_ae_refs, 1, memory_order_acq_rel) != 1) return;
    _ae_ce->_ae_dtor = _closure_env_9_teardown;
    aether_teardown(_ae_p);
}

static void _closure_env_9_teardown(void* _ae_p) {
    _closure_env_9* _ae_ce = (_closure_env_9*)_ae_p;
    _aether_closure_env_release(_ae_ce->set_op.env);
    free(_ae_p);
}

static void _closure_fn_9(void* _ae_env_p);
#if !AETHER_GCC_COMPAT
static void* _aether_make_env_9(_AeClosure set_op, void* num, void* prev, void* op);
#endif
typedef struct {
    _AE_ENV_HEAD_FIELDS
    _AeClosure digit;
    void* num;
} _closure_env_10;

static void _closure_env_10_teardown(void* _ae_p);
static AETHER_MAYBE_UNUSED void _closure_env_10_free(void* _ae_p) {
    if (!_ae_p) return;
    _closure_env_10* _ae_ce = (_closure_env_10*)_ae_p;
    if (atomic_fetch_sub_explicit(&_ae_ce->_ae_refs, 1, memory_order_acq_rel) != 1) return;
    _ae_ce->_ae_dtor = _closure_env_10_teardown;
    aether_teardown(_ae_p);
}

static void _closure_env_10_teardown(void* _ae_p) {
    _closure_env_10* _ae_ce = (_closure_env_10*)_ae_p;
    _aether_closure_env_release(_ae_ce->digit.env);
    free(_ae_p);
}

static void _closure_fn_10(void* _ae_env_p);
#if !AETHER_GCC_COMPAT
static void* _aether_make_env_10(_AeClosure digit, void* num);
#endif
typedef struct {
    _AE_ENV_HEAD_FIELDS
    _AeClosure digit;
    void* num;
} _closure_env_11;

static void _closure_env_11_teardown(void* _ae_p);
static AETHER_MAYBE_UNUSED void _closure_env_11_free(void* _ae_p) {
    if (!_ae_p) return;
    _closure_env_11* _ae_ce = (_closure_env_11*)_ae_p;
    if (atomic_fetch_sub_explicit(&_ae_ce->_ae_refs, 1, memory_order_acq_rel) != 1) return;
    _ae_ce->_ae_dtor = _closure_env_11_teardown;
    aether_teardown(_ae_p);
}

static void _closure_env_11_teardown(void* _ae_p) {
    _closure_env_11* _ae_ce = (_closure_env_11*)_ae_p;
    _aether_closure_env_release(_ae_ce->digit.env);
    free(_ae_p);
}

static void _closure_fn_11(void* _ae_env_p);
#if !AETHER_GCC_COMPAT
static void* _aether_make_env_11(_AeClosure digit, void* num);
#endif
typedef struct {
    _AE_ENV_HEAD_FIELDS
    _AeClosure digit;
    void* num;
} _closure_env_12;

static void _closure_env_12_teardown(void* _ae_p);
static AETHER_MAYBE_UNUSED void _closure_env_12_free(void* _ae_p) {
    if (!_ae_p) return;
    _closure_env_12* _ae_ce = (_closure_env_12*)_ae_p;
    if (atomic_fetch_sub_explicit(&_ae_ce->_ae_refs, 1, memory_order_acq_rel) != 1) return;
    _ae_ce->_ae_dtor = _closure_env_12_teardown;
    aether_teardown(_ae_p);
}

static void _closure_env_12_teardown(void* _ae_p) {
    _closure_env_12* _ae_ce = (_closure_env_12*)_ae_p;
    _aether_closure_env_release(_ae_ce->digit.env);
    free(_ae_p);
}

static void _closure_fn_12(void* _ae_env_p);
#if !AETHER_GCC_COMPAT
static void* _aether_make_env_12(_AeClosure digit, void* num);
#endif
typedef struct {
    _AE_ENV_HEAD_FIELDS
    _AeClosure set_op;
    void* num;
    void* prev;
    void* op;
} _closure_env_13;

static void _closure_env_13_teardown(void* _ae_p);
static AETHER_MAYBE_UNUSED void _closure_env_13_free(void* _ae_p) {
    if (!_ae_p) return;
    _closure_env_13* _ae_ce = (_closure_env_13*)_ae_p;
    if (atomic_fetch_sub_explicit(&_ae_ce->_ae_refs, 1, memory_order_acq_rel) != 1) return;
    _ae_ce->_ae_dtor = _closure_env_13_teardown;
    aether_teardown(_ae_p);
}

static void _closure_env_13_teardown(void* _ae_p) {
    _closure_env_13* _ae_ce = (_closure_env_13*)_ae_p;
    _aether_closure_env_release(_ae_ce->set_op.env);
    free(_ae_p);
}

static void _closure_fn_13(void* _ae_env_p);
#if !AETHER_GCC_COMPAT
static void* _aether_make_env_13(_AeClosure set_op, void* num, void* prev, void* op);
#endif
typedef struct {
    _AE_ENV_HEAD_FIELDS
    _AeClosure digit;
    void* num;
} _closure_env_14;

static void _closure_env_14_teardown(void* _ae_p);
static AETHER_MAYBE_UNUSED void _closure_env_14_free(void* _ae_p) {
    if (!_ae_p) return;
    _closure_env_14* _ae_ce = (_closure_env_14*)_ae_p;
    if (atomic_fetch_sub_explicit(&_ae_ce->_ae_refs, 1, memory_order_acq_rel) != 1) return;
    _ae_ce->_ae_dtor = _closure_env_14_teardown;
    aether_teardown(_ae_p);
}

static void _closure_env_14_teardown(void* _ae_p) {
    _closure_env_14* _ae_ce = (_closure_env_14*)_ae_p;
    _aether_closure_env_release(_ae_ce->digit.env);
    free(_ae_p);
}

static void _closure_fn_14(void* _ae_env_p);
#if !AETHER_GCC_COMPAT
static void* _aether_make_env_14(_AeClosure digit, void* num);
#endif
typedef struct {
    _AE_ENV_HEAD_FIELDS
    void* num;
    void* prev;
    void* op;
} _closure_env_15;

static void _closure_env_15_teardown(void* _ae_p);
static AETHER_MAYBE_UNUSED void _closure_env_15_free(void* _ae_p) {
    if (!_ae_p) return;
    _closure_env_15* _ae_ce = (_closure_env_15*)_ae_p;
    if (atomic_fetch_sub_explicit(&_ae_ce->_ae_refs, 1, memory_order_acq_rel) != 1) return;
    _ae_ce->_ae_dtor = _closure_env_15_teardown;
    aether_teardown(_ae_p);
}

static void _closure_env_15_teardown(void* _ae_p) {
    _closure_env_15* _ae_ce = (_closure_env_15*)_ae_p;
    (void)_ae_ce;
    free(_ae_p);
}

static void _closure_fn_15(void* _ae_env_p);
#if !AETHER_GCC_COMPAT
static void* _aether_make_env_15(void* num, void* prev, void* op);
#endif
typedef struct {
    _AE_ENV_HEAD_FIELDS
    void* num;
    void* prev;
    void* op;
} _closure_env_16;

static void _closure_env_16_teardown(void* _ae_p);
static AETHER_MAYBE_UNUSED void _closure_env_16_free(void* _ae_p) {
    if (!_ae_p) return;
    _closure_env_16* _ae_ce = (_closure_env_16*)_ae_p;
    if (atomic_fetch_sub_explicit(&_ae_ce->_ae_refs, 1, memory_order_acq_rel) != 1) return;
    _ae_ce->_ae_dtor = _closure_env_16_teardown;
    aether_teardown(_ae_p);
}

static void _closure_env_16_teardown(void* _ae_p) {
    _closure_env_16* _ae_ce = (_closure_env_16*)_ae_p;
    (void)_ae_ce;
    free(_ae_p);
}

static void _closure_fn_16(void* _ae_env_p);
#if !AETHER_GCC_COMPAT
static void* _aether_make_env_16(void* num, void* prev, void* op);
#endif
typedef struct {
    _AE_ENV_HEAD_FIELDS
    _AeClosure set_op;
    void* num;
    void* prev;
    void* op;
} _closure_env_17;

static void _closure_env_17_teardown(void* _ae_p);
static AETHER_MAYBE_UNUSED void _closure_env_17_free(void* _ae_p) {
    if (!_ae_p) return;
    _closure_env_17* _ae_ce = (_closure_env_17*)_ae_p;
    if (atomic_fetch_sub_explicit(&_ae_ce->_ae_refs, 1, memory_order_acq_rel) != 1) return;
    _ae_ce->_ae_dtor = _closure_env_17_teardown;
    aether_teardown(_ae_p);
}

static void _closure_env_17_teardown(void* _ae_p) {
    _closure_env_17* _ae_ce = (_closure_env_17*)_ae_p;
    _aether_closure_env_release(_ae_ce->set_op.env);
    free(_ae_p);
}

static void _closure_fn_17(void* _ae_env_p);
#if !AETHER_GCC_COMPAT
static void* _aether_make_env_17(_AeClosure set_op, void* num, void* prev, void* op);
#endif

typedef struct { void* to; const void* from; size_t size; } _AeBack;
static void _ae_write_back(const void* _ae_p) {
    for (const _AeBack* b = (const _AeBack*)_ae_p; b->to; b++) memcpy(b->to, b->from, b->size);
}
static void _ae_defer_0(const void* _ae_p);
static void _ae_defer_1(const void* _ae_p);
static void _ae_defer_2(const void* _ae_p);
static void _ae_defer_3(const void* _ae_p);
// Import: std.list
#line 40 "examples/07-applications/04-calculator.ae"
void* grid(void) {
#line 41 "examples/07-applications/04-calculator.ae"
void* g = list_new();
#line 42 "examples/07-applications/04-calculator.ae"
list_add(g, list_new());
#line 43 "examples/07-applications/04-calculator.ae"
list_add(g, list_new());
#line 44 "examples/07-applications/04-calculator.ae"
    {
        void* _ae_builder_ret = g;
#line 44 "examples/07-applications/04-calculator.ae"
#line 44 "examples/07-applications/04-calculator.ae"
        return _ae_builder_ret;
    }
}

#line 47 "examples/07-applications/04-calculator.ae"
void free_grid(void* g) {
#line 48 "examples/07-applications/04-calculator.ae"
list_free(list_at(g, 0));
#line 49 "examples/07-applications/04-calculator.ae"
list_free(list_at(g, 1));
#line 50 "examples/07-applications/04-calculator.ae"
list_free(g);
}

#line 54 "examples/07-applications/04-calculator.ae"
void btn(void* _ctx, const char* label, _AeClosure action) {
void* _ae_cc0; void* _ae_cv1; 
#line 55 "examples/07-applications/04-calculator.ae"
(_ae_cc0 = (void*)(list_at(_ctx, 0)), _ae_cv1 = (void*)aether_uniform_heap_str((const char*)(label), 0), _aether_list_add_adopted(_ae_cc0, _ae_cv1));
_AE_C11_ONLY(void* _ae_eo0;) 
#line 56 "examples/07-applications/04-calculator.ae"
_AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo0) (list_at(_ctx, 1)) _AE_SEQ_NEXT _aether_list_add_closure(_ae_eo0, (void*)_aether_box_closure(action)) _AE_SEQ_CLOSE;
}

#line 60 "examples/07-applications/04-calculator.ae"
int apply(int prev, int op, int value) {
#line 61 "examples/07-applications/04-calculator.ae"
if (op == ae_const_PLUS) {
        {
#line 62 "examples/07-applications/04-calculator.ae"
            {
                int _ae_builder_ret = (prev + value);
#line 62 "examples/07-applications/04-calculator.ae"
#line 62 "examples/07-applications/04-calculator.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 64 "examples/07-applications/04-calculator.ae"
if (op == ae_const_MINUS) {
        {
#line 65 "examples/07-applications/04-calculator.ae"
            {
                int _ae_builder_ret = (prev - value);
#line 65 "examples/07-applications/04-calculator.ae"
#line 65 "examples/07-applications/04-calculator.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 67 "examples/07-applications/04-calculator.ae"
if (op == ae_const_STAR) {
        {
#line 68 "examples/07-applications/04-calculator.ae"
            {
                int _ae_builder_ret = (prev * value);
#line 68 "examples/07-applications/04-calculator.ae"
#line 68 "examples/07-applications/04-calculator.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 70 "examples/07-applications/04-calculator.ae"
if ((op == ae_const_SLASH) && (value != 0)) {
        {
#line 71 "examples/07-applications/04-calculator.ae"
            {
                int _ae_builder_ret = _ae_div_i32(prev, value, "division_by_zero: division by zero at " "examples/07-applications/04-calculator.ae" ":71:21");
#line 71 "examples/07-applications/04-calculator.ae"
#line 71 "examples/07-applications/04-calculator.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 73 "examples/07-applications/04-calculator.ae"
    {
        int _ae_builder_ret = value;
#line 73 "examples/07-applications/04-calculator.ae"
#line 73 "examples/07-applications/04-calculator.ae"
        return _ae_builder_ret;
    }
}

#line 76 "examples/07-applications/04-calculator.ae"
void render(void* g, int value, int cursor, int op, int prev) {
    const char* label = NULL;
    aether_unwind_track_str_place((const void*)&label, NULL);
#line 77 "examples/07-applications/04-calculator.ae"
void* labels = list_at(g, 0);
aether_write_bytes(stdout, "\033[H\033[2J  \033[1;36mCalculator\033[0m\n\n", 32, 0);
fflush(stdout);
#line 79 "examples/07-applications/04-calculator.ae"
_aether_interp_print("  \033[44;97;1m  %d                \033[0m\n\n", (int)value);
#line 80 "examples/07-applications/04-calculator.ae"
    {
#line 80 "examples/07-applications/04-calculator.ae"
int i = 0;
#line 80 "examples/07-applications/04-calculator.ae"
        for (; (i < list_size(labels)); (++(i))) {
            {
#line 81 "examples/07-applications/04-calculator.ae"
                _tuple_string_string _ae_tup0 = list_get_string(labels, i);
                { const char* _ae_tmp_old = label; label = _ae_tup0._0; aether_heap_str_free(_ae_tmp_old); }
                if (_ae_tup0._1) aether_heap_str_free(_ae_tup0._1);
#line 82 "examples/07-applications/04-calculator.ae"
int col = (i % 4);
#line 83 "examples/07-applications/04-calculator.ae"
if (col == 0) {
                    {
aether_write_bytes(stdout, "  ", 2, 0);
fflush(stdout);
                    }
                }
#line 86 "examples/07-applications/04-calculator.ae"
int ch = ((int)string_char_at(label, 0));
#line 87 "examples/07-applications/04-calculator.ae"
if (i == cursor) {
                    {
_aether_interp_print("\033[46;97;1m %s \033[0m ", (const void*)(label));
fflush(stdout);
                    }
#line 89 "examples/07-applications/04-calculator.ae"
                } else {
if ((ch >= 48) && (ch <= 57)) {
                        {
_aether_interp_print("\033[47;30m %s \033[0m ", (const void*)(label));
fflush(stdout);
                        }
#line 91 "examples/07-applications/04-calculator.ae"
                    } else {
                        {
_aether_interp_print("\033[43;30m %s \033[0m ", (const void*)(label));
fflush(stdout);
                        }
                    }
                }
#line 94 "examples/07-applications/04-calculator.ae"
if (col == 3) {
                    {
#line 95 "examples/07-applications/04-calculator.ae"
puts("");
                    }
                }
            }
        }
    }
#line 98 "examples/07-applications/04-calculator.ae"
puts("");
#line 99 "examples/07-applications/04-calculator.ae"
if (op != 0) {
        {
_aether_interp_print("  \033[90m%d ", (int)prev);
fflush(stdout);
#line 101 "examples/07-applications/04-calculator.ae"
putchar(op);
#line 102 "examples/07-applications/04-calculator.ae"
puts(" ...\033[0m");
        }
    }
#line 104 "examples/07-applications/04-calculator.ae"
puts("  \033[90marrows move  space presses  q quits\033[0m");
    /* deferred */ aether_unwind_forget((const void*)&label); aether_heap_str_free(label); label = NULL;
}

#line 61 "std/list/module.ae"
static inline AETHER_MAYBE_UNUSED void* list_at(void* list, int index) {
#line 62 "std/list/module.ae"
if (list == NULL) {
        {
#line 63 "std/list/module.ae"
            aether_panic_capture_stack();
            aether_panic(((const char*)&_ae_slit_4968aa9c5544850e));
        }
    }
#line 65 "std/list/module.ae"
int n = list_size(list);
#line 66 "std/list/module.ae"
if ((index < 0) || (index >= n)) {
        {
#line 67 "std/list/module.ae"
            aether_panic_capture_stack();
            aether_panic_owned(_aether_interp("list index %d out of range for length %d", (int)index, (int)n), aether_unwind_free_str);
        }
    }
#line 69 "std/list/module.ae"
    {
        void* _ae_builder_ret = list_get_raw(list, index);
#line 69 "std/list/module.ae"
#line 69 "std/list/module.ae"
        return _ae_builder_ret;
    }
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
    
_AeClosure _ae_ad_0; int _ae_ad_0_j; _AeClosure _ae_ad_1; int _ae_ad_1_j; _AeClosure _ae_ad_2; int _ae_ad_2_j; _AeClosure _ae_ad_3; int _ae_ad_3_j; _AeClosure _ae_ad_4; int _ae_ad_4_j; _AeClosure _ae_ad_5; int _ae_ad_5_j; _AeClosure _ae_ad_6; int _ae_ad_6_j; _AeClosure _ae_ad_7; int _ae_ad_7_j; _AeClosure _ae_ad_8; int _ae_ad_8_j; _AeClosure _ae_ad_9; int _ae_ad_9_j; _AeClosure _ae_ad_10; int _ae_ad_10_j; _AeClosure _ae_ad_11; int _ae_ad_11_j; _AeClosure _ae_ad_12; int _ae_ad_12_j; _AeClosure _ae_ad_13; int _ae_ad_13_j; _AeClosure _ae_ad_14; int _ae_ad_14_j; _AeClosure _ae_ad_15; int _ae_ad_15_j; _AE_C11_ONLY(int64_t _ae_eo1;) _AE_C11_ONLY(int64_t _ae_eo2;) _AeClosure _ae_ad_16; int _ae_ad_16_j; _AE_C11_ONLY(int64_t _ae_eo3;) _AE_C11_ONLY(int64_t _ae_eo4;) _AE_C11_ONLY(int64_t _ae_eo5;) _AE_C11_ONLY(int64_t _ae_eo6;)     {
#line 108 "examples/07-applications/04-calculator.ae"
void* num = 
#if AETHER_GCC_COMPAT
({ intptr_t* _ae_r = (intptr_t*)_aether_alloc(sizeof(intptr_t), 0, "out of memory allocating a ref"); *_ae_r = (intptr_t)(0); (void*)_ae_r; })
#else
_aether_ref_new((intptr_t)(0))
#endif
;
#line 109 "examples/07-applications/04-calculator.ae"
void* prev = 
#if AETHER_GCC_COMPAT
({ intptr_t* _ae_r = (intptr_t*)_aether_alloc(sizeof(intptr_t), 0, "out of memory allocating a ref"); *_ae_r = (intptr_t)(0); (void*)_ae_r; })
#else
_aether_ref_new((intptr_t)(0))
#endif
;
#line 110 "examples/07-applications/04-calculator.ae"
void* op = 
#if AETHER_GCC_COMPAT
({ intptr_t* _ae_r = (intptr_t*)_aether_alloc(sizeof(intptr_t), 0, "out of memory allocating a ref"); *_ae_r = (intptr_t)(0); (void*)_ae_r; })
#else
_aether_ref_new((intptr_t)(0))
#endif
;
#line 111 "examples/07-applications/04-calculator.ae"
        void* _ae_dfc0[1] = { (void*)&num }; int _ae_dt0 = aether_unwind_track((const void*)_ae_dfc0, _ae_defer_0);
        (void)_ae_dt0;
#line 112 "examples/07-applications/04-calculator.ae"
        void* _ae_dfc1[1] = { (void*)&prev }; int _ae_dt1 = aether_unwind_track((const void*)_ae_dfc1, _ae_defer_1);
        (void)_ae_dt1;
#line 113 "examples/07-applications/04-calculator.ae"
        void* _ae_dfc2[1] = { (void*)&op }; int _ae_dt2 = aether_unwind_track((const void*)_ae_dfc2, _ae_defer_2);
        (void)_ae_dt2;
#line 115 "examples/07-applications/04-calculator.ae"
        _AeClosure digit = (_AeClosure){ .fn = (void(*)(void))_closure_fn_0, .env = NULL };
#line 115 "examples/07-applications/04-calculator.ae"
        aether_unwind_track((const void*)&digit, _aether_closure_drop_unwind);
#line 118 "examples/07-applications/04-calculator.ae"
        _AeClosure set_op = (_AeClosure){ .fn = (void(*)(void))_closure_fn_1, .env = NULL };
#line 118 "examples/07-applications/04-calculator.ae"
        aether_unwind_track((const void*)&set_op, _aether_closure_drop_unwind);
#line 125 "examples/07-applications/04-calculator.ae"
void* g = grid();
        _aether_ctx_push((void*)(intptr_t)g);
        {
            int _ae_ctxd0 = _aether_ctx_depth - 1; aether_unwind_track((const void*)&_ae_ctxd0, _aether_ctx_unwind_at);
#line 126 "examples/07-applications/04-calculator.ae"
(_ae_ad_0 = 
#if AETHER_GCC_COMPAT
#line 126 "examples/07-applications/04-calculator.ae"
({ _closure_env_2* _ae_ce = (_closure_env_2*)_aether_alloc(sizeof(_closure_env_2), 0, "out of memory allocating a closure environment"); _ae_ce->_ae_dtor = _closure_env_2_free; atomic_init(&_ae_ce->_ae_refs, 1); _ae_ce->digit = digit; _aether_closure_env_retain(digit.env); _ae_ce->num = num; (_AeClosure){ .fn = (void(*)(void))_closure_fn_2, .env = _ae_ce }; })
#else
#line 126 "examples/07-applications/04-calculator.ae"
(_AeClosure){ .fn = (void(*)(void))_closure_fn_2, .env = _aether_make_env_2(digit, num) }
#endif
#line 126 "examples/07-applications/04-calculator.ae"
, _ae_ad_0_j = aether_unwind_track((const void*)&_ae_ad_0, _aether_closure_drop_unwind), btn(_aether_ctx_get(), ((const char*)&_ae_slit_af63aa4c86019796), _ae_ad_0), aether_unwind_forget_tok(_ae_ad_0_j, (const void*)&_ae_ad_0), _aether_closure_env_release(_ae_ad_0.env));
#line 127 "examples/07-applications/04-calculator.ae"
(_ae_ad_1 = 
#if AETHER_GCC_COMPAT
#line 127 "examples/07-applications/04-calculator.ae"
({ _closure_env_3* _ae_ce = (_closure_env_3*)_aether_alloc(sizeof(_closure_env_3), 0, "out of memory allocating a closure environment"); _ae_ce->_ae_dtor = _closure_env_3_free; atomic_init(&_ae_ce->_ae_refs, 1); _ae_ce->digit = digit; _aether_closure_env_retain(digit.env); _ae_ce->num = num; (_AeClosure){ .fn = (void(*)(void))_closure_fn_3, .env = _ae_ce }; })
#else
#line 127 "examples/07-applications/04-calculator.ae"
(_AeClosure){ .fn = (void(*)(void))_closure_fn_3, .env = _aether_make_env_3(digit, num) }
#endif
#line 127 "examples/07-applications/04-calculator.ae"
, _ae_ad_1_j = aether_unwind_track((const void*)&_ae_ad_1, _aether_closure_drop_unwind), btn(_aether_ctx_get(), ((const char*)&_ae_slit_af63b54c8601aa47), _ae_ad_1), aether_unwind_forget_tok(_ae_ad_1_j, (const void*)&_ae_ad_1), _aether_closure_env_release(_ae_ad_1.env));
#line 128 "examples/07-applications/04-calculator.ae"
(_ae_ad_2 = 
#if AETHER_GCC_COMPAT
#line 128 "examples/07-applications/04-calculator.ae"
({ _closure_env_4* _ae_ce = (_closure_env_4*)_aether_alloc(sizeof(_closure_env_4), 0, "out of memory allocating a closure environment"); _ae_ce->_ae_dtor = _closure_env_4_free; atomic_init(&_ae_ce->_ae_refs, 1); _ae_ce->digit = digit; _aether_closure_env_retain(digit.env); _ae_ce->num = num; (_AeClosure){ .fn = (void(*)(void))_closure_fn_4, .env = _ae_ce }; })
#else
#line 128 "examples/07-applications/04-calculator.ae"
(_AeClosure){ .fn = (void(*)(void))_closure_fn_4, .env = _aether_make_env_4(digit, num) }
#endif
#line 128 "examples/07-applications/04-calculator.ae"
, _ae_ad_2_j = aether_unwind_track((const void*)&_ae_ad_2, _aether_closure_drop_unwind), btn(_aether_ctx_get(), ((const char*)&_ae_slit_af63b44c8601a894), _ae_ad_2), aether_unwind_forget_tok(_ae_ad_2_j, (const void*)&_ae_ad_2), _aether_closure_env_release(_ae_ad_2.env));
#line 129 "examples/07-applications/04-calculator.ae"
(_ae_ad_3 = 
#if AETHER_GCC_COMPAT
#line 129 "examples/07-applications/04-calculator.ae"
({ _closure_env_5* _ae_ce = (_closure_env_5*)_aether_alloc(sizeof(_closure_env_5), 0, "out of memory allocating a closure environment"); _ae_ce->_ae_dtor = _closure_env_5_free; atomic_init(&_ae_ce->_ae_refs, 1); _ae_ce->set_op = set_op; _aether_closure_env_retain(set_op.env); _ae_ce->num = num; _ae_ce->prev = prev; _ae_ce->op = op; (_AeClosure){ .fn = (void(*)(void))_closure_fn_5, .env = _ae_ce }; })
#else
#line 129 "examples/07-applications/04-calculator.ae"
(_AeClosure){ .fn = (void(*)(void))_closure_fn_5, .env = _aether_make_env_5(set_op, num, prev, op) }
#endif
#line 129 "examples/07-applications/04-calculator.ae"
, _ae_ad_3_j = aether_unwind_track((const void*)&_ae_ad_3, _aether_closure_drop_unwind), btn(_aether_ctx_get(), ((const char*)&_ae_slit_af63a64c860190ca), _ae_ad_3), aether_unwind_forget_tok(_ae_ad_3_j, (const void*)&_ae_ad_3), _aether_closure_env_release(_ae_ad_3.env));
#line 131 "examples/07-applications/04-calculator.ae"
(_ae_ad_4 = 
#if AETHER_GCC_COMPAT
#line 131 "examples/07-applications/04-calculator.ae"
({ _closure_env_6* _ae_ce = (_closure_env_6*)_aether_alloc(sizeof(_closure_env_6), 0, "out of memory allocating a closure environment"); _ae_ce->_ae_dtor = _closure_env_6_free; atomic_init(&_ae_ce->_ae_refs, 1); _ae_ce->digit = digit; _aether_closure_env_retain(digit.env); _ae_ce->num = num; (_AeClosure){ .fn = (void(*)(void))_closure_fn_6, .env = _ae_ce }; })
#else
#line 131 "examples/07-applications/04-calculator.ae"
(_AeClosure){ .fn = (void(*)(void))_closure_fn_6, .env = _aether_make_env_6(digit, num) }
#endif
#line 131 "examples/07-applications/04-calculator.ae"
, _ae_ad_4_j = aether_unwind_track((const void*)&_ae_ad_4, _aether_closure_drop_unwind), btn(_aether_ctx_get(), ((const char*)&_ae_slit_af63a94c860195e3), _ae_ad_4), aether_unwind_forget_tok(_ae_ad_4_j, (const void*)&_ae_ad_4), _aether_closure_env_release(_ae_ad_4.env));
#line 132 "examples/07-applications/04-calculator.ae"
(_ae_ad_5 = 
#if AETHER_GCC_COMPAT
#line 132 "examples/07-applications/04-calculator.ae"
({ _closure_env_7* _ae_ce = (_closure_env_7*)_aether_alloc(sizeof(_closure_env_7), 0, "out of memory allocating a closure environment"); _ae_ce->_ae_dtor = _closure_env_7_free; atomic_init(&_ae_ce->_ae_refs, 1); _ae_ce->digit = digit; _aether_closure_env_retain(digit.env); _ae_ce->num = num; (_AeClosure){ .fn = (void(*)(void))_closure_fn_7, .env = _ae_ce }; })
#else
#line 132 "examples/07-applications/04-calculator.ae"
(_AeClosure){ .fn = (void(*)(void))_closure_fn_7, .env = _aether_make_env_7(digit, num) }
#endif
#line 132 "examples/07-applications/04-calculator.ae"
, _ae_ad_5_j = aether_unwind_track((const void*)&_ae_ad_5, _aether_closure_drop_unwind), btn(_aether_ctx_get(), ((const char*)&_ae_slit_af63a84c86019430), _ae_ad_5), aether_unwind_forget_tok(_ae_ad_5_j, (const void*)&_ae_ad_5), _aether_closure_env_release(_ae_ad_5.env));
#line 133 "examples/07-applications/04-calculator.ae"
(_ae_ad_6 = 
#if AETHER_GCC_COMPAT
#line 133 "examples/07-applications/04-calculator.ae"
({ _closure_env_8* _ae_ce = (_closure_env_8*)_aether_alloc(sizeof(_closure_env_8), 0, "out of memory allocating a closure environment"); _ae_ce->_ae_dtor = _closure_env_8_free; atomic_init(&_ae_ce->_ae_refs, 1); _ae_ce->digit = digit; _aether_closure_env_retain(digit.env); _ae_ce->num = num; (_AeClosure){ .fn = (void(*)(void))_closure_fn_8, .env = _ae_ce }; })
#else
#line 133 "examples/07-applications/04-calculator.ae"
(_AeClosure){ .fn = (void(*)(void))_closure_fn_8, .env = _aether_make_env_8(digit, num) }
#endif
#line 133 "examples/07-applications/04-calculator.ae"
, _ae_ad_6_j = aether_unwind_track((const void*)&_ae_ad_6, _aether_closure_drop_unwind), btn(_aether_ctx_get(), ((const char*)&_ae_slit_af63ab4c86019949), _ae_ad_6), aether_unwind_forget_tok(_ae_ad_6_j, (const void*)&_ae_ad_6), _aether_closure_env_release(_ae_ad_6.env));
#line 134 "examples/07-applications/04-calculator.ae"
(_ae_ad_7 = 
#if AETHER_GCC_COMPAT
#line 134 "examples/07-applications/04-calculator.ae"
({ _closure_env_9* _ae_ce = (_closure_env_9*)_aether_alloc(sizeof(_closure_env_9), 0, "out of memory allocating a closure environment"); _ae_ce->_ae_dtor = _closure_env_9_free; atomic_init(&_ae_ce->_ae_refs, 1); _ae_ce->set_op = set_op; _aether_closure_env_retain(set_op.env); _ae_ce->num = num; _ae_ce->prev = prev; _ae_ce->op = op; (_AeClosure){ .fn = (void(*)(void))_closure_fn_9, .env = _ae_ce }; })
#else
#line 134 "examples/07-applications/04-calculator.ae"
(_AeClosure){ .fn = (void(*)(void))_closure_fn_9, .env = _aether_make_env_9(set_op, num, prev, op) }
#endif
#line 134 "examples/07-applications/04-calculator.ae"
, _ae_ad_7_j = aether_unwind_track((const void*)&_ae_ad_7, _aether_closure_drop_unwind), btn(_aether_ctx_get(), ((const char*)&_ae_slit_af63a04c86018698), _ae_ad_7), aether_unwind_forget_tok(_ae_ad_7_j, (const void*)&_ae_ad_7), _aether_closure_env_release(_ae_ad_7.env));
#line 136 "examples/07-applications/04-calculator.ae"
(_ae_ad_8 = 
#if AETHER_GCC_COMPAT
#line 136 "examples/07-applications/04-calculator.ae"
({ _closure_env_10* _ae_ce = (_closure_env_10*)_aether_alloc(sizeof(_closure_env_10), 0, "out of memory allocating a closure environment"); _ae_ce->_ae_dtor = _closure_env_10_free; atomic_init(&_ae_ce->_ae_refs, 1); _ae_ce->digit = digit; _aether_closure_env_retain(digit.env); _ae_ce->num = num; (_AeClosure){ .fn = (void(*)(void))_closure_fn_10, .env = _ae_ce }; })
#else
#line 136 "examples/07-applications/04-calculator.ae"
(_AeClosure){ .fn = (void(*)(void))_closure_fn_10, .env = _aether_make_env_10(digit, num) }
#endif
#line 136 "examples/07-applications/04-calculator.ae"
, _ae_ad_8_j = aether_unwind_track((const void*)&_ae_ad_8, _aether_closure_drop_unwind), btn(_aether_ctx_get(), ((const char*)&_ae_slit_af63ac4c86019afc), _ae_ad_8), aether_unwind_forget_tok(_ae_ad_8_j, (const void*)&_ae_ad_8), _aether_closure_env_release(_ae_ad_8.env));
#line 137 "examples/07-applications/04-calculator.ae"
(_ae_ad_9 = 
#if AETHER_GCC_COMPAT
#line 137 "examples/07-applications/04-calculator.ae"
({ _closure_env_11* _ae_ce = (_closure_env_11*)_aether_alloc(sizeof(_closure_env_11), 0, "out of memory allocating a closure environment"); _ae_ce->_ae_dtor = _closure_env_11_free; atomic_init(&_ae_ce->_ae_refs, 1); _ae_ce->digit = digit; _aether_closure_env_retain(digit.env); _ae_ce->num = num; (_AeClosure){ .fn = (void(*)(void))_closure_fn_11, .env = _ae_ce }; })
#else
#line 137 "examples/07-applications/04-calculator.ae"
(_AeClosure){ .fn = (void(*)(void))_closure_fn_11, .env = _aether_make_env_11(digit, num) }
#endif
#line 137 "examples/07-applications/04-calculator.ae"
, _ae_ad_9_j = aether_unwind_track((const void*)&_ae_ad_9, _aether_closure_drop_unwind), btn(_aether_ctx_get(), ((const char*)&_ae_slit_af63af4c8601a015), _ae_ad_9), aether_unwind_forget_tok(_ae_ad_9_j, (const void*)&_ae_ad_9), _aether_closure_env_release(_ae_ad_9.env));
#line 138 "examples/07-applications/04-calculator.ae"
(_ae_ad_10 = 
#if AETHER_GCC_COMPAT
#line 138 "examples/07-applications/04-calculator.ae"
({ _closure_env_12* _ae_ce = (_closure_env_12*)_aether_alloc(sizeof(_closure_env_12), 0, "out of memory allocating a closure environment"); _ae_ce->_ae_dtor = _closure_env_12_free; atomic_init(&_ae_ce->_ae_refs, 1); _ae_ce->digit = digit; _aether_closure_env_retain(digit.env); _ae_ce->num = num; (_AeClosure){ .fn = (void(*)(void))_closure_fn_12, .env = _ae_ce }; })
#else
#line 138 "examples/07-applications/04-calculator.ae"
(_AeClosure){ .fn = (void(*)(void))_closure_fn_12, .env = _aether_make_env_12(digit, num) }
#endif
#line 138 "examples/07-applications/04-calculator.ae"
, _ae_ad_10_j = aether_unwind_track((const void*)&_ae_ad_10, _aether_closure_drop_unwind), btn(_aether_ctx_get(), ((const char*)&_ae_slit_af63ae4c86019e62), _ae_ad_10), aether_unwind_forget_tok(_ae_ad_10_j, (const void*)&_ae_ad_10), _aether_closure_env_release(_ae_ad_10.env));
#line 139 "examples/07-applications/04-calculator.ae"
(_ae_ad_11 = 
#if AETHER_GCC_COMPAT
#line 139 "examples/07-applications/04-calculator.ae"
({ _closure_env_13* _ae_ce = (_closure_env_13*)_aether_alloc(sizeof(_closure_env_13), 0, "out of memory allocating a closure environment"); _ae_ce->_ae_dtor = _closure_env_13_free; atomic_init(&_ae_ce->_ae_refs, 1); _ae_ce->set_op = set_op; _aether_closure_env_retain(set_op.env); _ae_ce->num = num; _ae_ce->prev = prev; _ae_ce->op = op; (_AeClosure){ .fn = (void(*)(void))_closure_fn_13, .env = _ae_ce }; })
#else
#line 139 "examples/07-applications/04-calculator.ae"
(_AeClosure){ .fn = (void(*)(void))_closure_fn_13, .env = _aether_make_env_13(set_op, num, prev, op) }
#endif
#line 139 "examples/07-applications/04-calculator.ae"
, _ae_ad_11_j = aether_unwind_track((const void*)&_ae_ad_11, _aether_closure_drop_unwind), btn(_aether_ctx_get(), ((const char*)&_ae_slit_af63a74c8601927d), _ae_ad_11), aether_unwind_forget_tok(_ae_ad_11_j, (const void*)&_ae_ad_11), _aether_closure_env_release(_ae_ad_11.env));
#line 141 "examples/07-applications/04-calculator.ae"
(_ae_ad_12 = 
#if AETHER_GCC_COMPAT
#line 141 "examples/07-applications/04-calculator.ae"
({ _closure_env_14* _ae_ce = (_closure_env_14*)_aether_alloc(sizeof(_closure_env_14), 0, "out of memory allocating a closure environment"); _ae_ce->_ae_dtor = _closure_env_14_free; atomic_init(&_ae_ce->_ae_refs, 1); _ae_ce->digit = digit; _aether_closure_env_retain(digit.env); _ae_ce->num = num; (_AeClosure){ .fn = (void(*)(void))_closure_fn_14, .env = _ae_ce }; })
#else
#line 141 "examples/07-applications/04-calculator.ae"
(_AeClosure){ .fn = (void(*)(void))_closure_fn_14, .env = _aether_make_env_14(digit, num) }
#endif
#line 141 "examples/07-applications/04-calculator.ae"
, _ae_ad_12_j = aether_unwind_track((const void*)&_ae_ad_12, _aether_closure_drop_unwind), btn(_aether_ctx_get(), ((const char*)&_ae_slit_af63ad4c86019caf), _ae_ad_12), aether_unwind_forget_tok(_ae_ad_12_j, (const void*)&_ae_ad_12), _aether_closure_env_release(_ae_ad_12.env));
#line 142 "examples/07-applications/04-calculator.ae"
(_ae_ad_13 = 
#if AETHER_GCC_COMPAT
#line 142 "examples/07-applications/04-calculator.ae"
({ _closure_env_15* _ae_ce = (_closure_env_15*)_aether_alloc(sizeof(_closure_env_15), 0, "out of memory allocating a closure environment"); _ae_ce->_ae_dtor = _closure_env_15_free; atomic_init(&_ae_ce->_ae_refs, 1); _ae_ce->num = num; _ae_ce->prev = prev; _ae_ce->op = op; (_AeClosure){ .fn = (void(*)(void))_closure_fn_15, .env = _ae_ce }; })
#else
#line 142 "examples/07-applications/04-calculator.ae"
(_AeClosure){ .fn = (void(*)(void))_closure_fn_15, .env = _aether_make_env_15(num, prev, op) }
#endif
#line 142 "examples/07-applications/04-calculator.ae"
, _ae_ad_13_j = aether_unwind_track((const void*)&_ae_ad_13, _aether_closure_drop_unwind), btn(_aether_ctx_get(), ((const char*)&_ae_slit_af63de4c8601eff2), _ae_ad_13), aether_unwind_forget_tok(_ae_ad_13_j, (const void*)&_ae_ad_13), _aether_closure_env_release(_ae_ad_13.env));
#line 147 "examples/07-applications/04-calculator.ae"
(_ae_ad_14 = 
#if AETHER_GCC_COMPAT
#line 147 "examples/07-applications/04-calculator.ae"
({ _closure_env_16* _ae_ce = (_closure_env_16*)_aether_alloc(sizeof(_closure_env_16), 0, "out of memory allocating a closure environment"); _ae_ce->_ae_dtor = _closure_env_16_free; atomic_init(&_ae_ce->_ae_refs, 1); _ae_ce->num = num; _ae_ce->prev = prev; _ae_ce->op = op; (_AeClosure){ .fn = (void(*)(void))_closure_fn_16, .env = _ae_ce }; })
#else
#line 147 "examples/07-applications/04-calculator.ae"
(_AeClosure){ .fn = (void(*)(void))_closure_fn_16, .env = _aether_make_env_16(num, prev, op) }
#endif
#line 147 "examples/07-applications/04-calculator.ae"
, _ae_ad_14_j = aether_unwind_track((const void*)&_ae_ad_14, _aether_closure_drop_unwind), btn(_aether_ctx_get(), ((const char*)&_ae_slit_af63b04c8601a1c8), _ae_ad_14), aether_unwind_forget_tok(_ae_ad_14_j, (const void*)&_ae_ad_14), _aether_closure_env_release(_ae_ad_14.env));
#line 152 "examples/07-applications/04-calculator.ae"
(_ae_ad_15 = 
#if AETHER_GCC_COMPAT
#line 152 "examples/07-applications/04-calculator.ae"
({ _closure_env_17* _ae_ce = (_closure_env_17*)_aether_alloc(sizeof(_closure_env_17), 0, "out of memory allocating a closure environment"); _ae_ce->_ae_dtor = _closure_env_17_free; atomic_init(&_ae_ce->_ae_refs, 1); _ae_ce->set_op = set_op; _aether_closure_env_retain(set_op.env); _ae_ce->num = num; _ae_ce->prev = prev; _ae_ce->op = op; (_AeClosure){ .fn = (void(*)(void))_closure_fn_17, .env = _ae_ce }; })
#else
#line 152 "examples/07-applications/04-calculator.ae"
(_AeClosure){ .fn = (void(*)(void))_closure_fn_17, .env = _aether_make_env_17(set_op, num, prev, op) }
#endif
#line 152 "examples/07-applications/04-calculator.ae"
, _ae_ad_15_j = aether_unwind_track((const void*)&_ae_ad_15, _aether_closure_drop_unwind), btn(_aether_ctx_get(), ((const char*)&_ae_slit_af63a24c860189fe), _ae_ad_15), aether_unwind_forget_tok(_ae_ad_15_j, (const void*)&_ae_ad_15), _aether_closure_env_release(_ae_ad_15.env));
            aether_unwind_forget((const void*)&_ae_ctxd0); _aether_ctx_pop();
        }
#line 154 "examples/07-applications/04-calculator.ae"
        void* _ae_dfc3[1] = { (void*)&g }; int _ae_dt3 = aether_unwind_track((const void*)_ae_dfc3, _ae_defer_3);
        (void)_ae_dt3;
#line 156 "examples/07-applications/04-calculator.ae"
int cursor = 0;
#line 157 "examples/07-applications/04-calculator.ae"
_aether_raw_mode();
#line 158 "examples/07-applications/04-calculator.ae"
_AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo1) ((*(intptr_t*)num)) _AE_SEQ_NEXT _AE_SEQ_LET(_ae_eo2) ((*(intptr_t*)op)) _AE_SEQ_NEXT render(g, _ae_eo1, cursor, _ae_eo2, (*(intptr_t*)prev)) _AE_SEQ_CLOSE;
#line 159 "examples/07-applications/04-calculator.ae"
int running = true;
        int key = 0;
while (running) {
            {
#line 161 "examples/07-applications/04-calculator.ae"
key = getchar();
#line 162 "examples/07-applications/04-calculator.ae"
if (key == ae_const_KEY_Q) {
                    {
#line 163 "examples/07-applications/04-calculator.ae"
running = false;
                    }
#line 164 "examples/07-applications/04-calculator.ae"
                } else {
if (key == ae_const_ESC) {
                        {
#line 165 "examples/07-applications/04-calculator.ae"
getchar();
#line 166 "examples/07-applications/04-calculator.ae"
int arrow = getchar();
#line 167 "examples/07-applications/04-calculator.ae"
if (arrow == ae_const_UP) {
                                {
#line 168 "examples/07-applications/04-calculator.ae"
cursor = (cursor - 4);
                                }
#line 169 "examples/07-applications/04-calculator.ae"
                            } else {
if (arrow == ae_const_DOWN) {
                                    {
#line 170 "examples/07-applications/04-calculator.ae"
cursor = (cursor + 4);
                                    }
#line 171 "examples/07-applications/04-calculator.ae"
                                } else {
if (arrow == ae_const_RIGHT) {
                                        {
#line 172 "examples/07-applications/04-calculator.ae"
cursor = (cursor + 1);
                                        }
#line 173 "examples/07-applications/04-calculator.ae"
                                    } else {
if (arrow == ae_const_LEFT) {
                                            {
#line 174 "examples/07-applications/04-calculator.ae"
cursor = (cursor - 1);
                                            }
                                        }
                                    }
                                }
                            }
#line 176 "examples/07-applications/04-calculator.ae"
if (cursor < 0) {
                                {
#line 177 "examples/07-applications/04-calculator.ae"
cursor = 0;
                                }
                            }
#line 179 "examples/07-applications/04-calculator.ae"
if (cursor > 15) {
                                {
#line 180 "examples/07-applications/04-calculator.ae"
cursor = 15;
                                }
                            }
                        }
#line 182 "examples/07-applications/04-calculator.ae"
                    } else {
if ((key == ae_const_SPACE) || (key == ae_const_ENTER)) {
                            {
#line 183 "examples/07-applications/04-calculator.ae"
(_ae_ad_16 = _aether_unbox_closure_owned(list_at(list_at(g, 1), cursor)), _ae_ad_16_j = aether_unwind_track((const void*)&_ae_ad_16, _aether_closure_drop_unwind), ((_ae_ad_16.fn == (void(*)(void))_closure_fn_2) ? (void)((void(*)(void*))_ae_ad_16.fn)(_ae_ad_16.env) : ((_ae_ad_16.fn == (void(*)(void))_closure_fn_3) ? (void)((void(*)(void*))_ae_ad_16.fn)(_ae_ad_16.env) : ((_ae_ad_16.fn == (void(*)(void))_closure_fn_4) ? (void)((void(*)(void*))_ae_ad_16.fn)(_ae_ad_16.env) : ((_ae_ad_16.fn == (void(*)(void))_closure_fn_5) ? (void)((void(*)(void*))_ae_ad_16.fn)(_ae_ad_16.env) : ((_ae_ad_16.fn == (void(*)(void))_closure_fn_6) ? (void)((void(*)(void*))_ae_ad_16.fn)(_ae_ad_16.env) : ((_ae_ad_16.fn == (void(*)(void))_closure_fn_7) ? (void)((void(*)(void*))_ae_ad_16.fn)(_ae_ad_16.env) : ((_ae_ad_16.fn == (void(*)(void))_closure_fn_8) ? (void)((void(*)(void*))_ae_ad_16.fn)(_ae_ad_16.env) : ((_ae_ad_16.fn == (void(*)(void))_closure_fn_9) ? (void)((void(*)(void*))_ae_ad_16.fn)(_ae_ad_16.env) : ((_ae_ad_16.fn == (void(*)(void))_closure_fn_10) ? (void)((void(*)(void*))_ae_ad_16.fn)(_ae_ad_16.env) : ((_ae_ad_16.fn == (void(*)(void))_closure_fn_11) ? (void)((void(*)(void*))_ae_ad_16.fn)(_ae_ad_16.env) : ((_ae_ad_16.fn == (void(*)(void))_closure_fn_12) ? (void)((void(*)(void*))_ae_ad_16.fn)(_ae_ad_16.env) : ((_ae_ad_16.fn == (void(*)(void))_closure_fn_13) ? (void)((void(*)(void*))_ae_ad_16.fn)(_ae_ad_16.env) : ((_ae_ad_16.fn == (void(*)(void))_closure_fn_14) ? (void)((void(*)(void*))_ae_ad_16.fn)(_ae_ad_16.env) : ((_ae_ad_16.fn == (void(*)(void))_closure_fn_15) ? (void)((void(*)(void*))_ae_ad_16.fn)(_ae_ad_16.env) : ((_ae_ad_16.fn == (void(*)(void))_closure_fn_16) ? (void)((void(*)(void*))_ae_ad_16.fn)(_ae_ad_16.env) : ((_ae_ad_16.fn == (void(*)(void))_closure_fn_17) ? (void)((void(*)(void*))_ae_ad_16.fn)(_ae_ad_16.env) : (void)((int(*)(void*))_aether_callee_fn(_ae_ad_16.fn, "empty_closure_call: call through an empty closure at " "examples/07-applications/04-calculator.ae" ":183:13"))(_ae_ad_16.env))))))))))))))))), aether_unwind_forget_tok(_ae_ad_16_j, (const void*)&_ae_ad_16), _aether_closure_env_release(_ae_ad_16.env));
                            }
#line 184 "examples/07-applications/04-calculator.ae"
                        } else {
if ((key >= 48) && (key <= 57)) {
                                {
#line 185 "examples/07-applications/04-calculator.ae"
_closure_fn_0((_closure_env_0*)digit.env, num, (key - 48));
                                }
#line 186 "examples/07-applications/04-calculator.ae"
                            } else {
if ((key == ae_const_PLUS) || (key == ae_const_MINUS) || (key == ae_const_STAR) || (key == ae_const_SLASH)) {
                                    {
#line 187 "examples/07-applications/04-calculator.ae"
_closure_fn_1((_closure_env_1*)set_op.env, num, prev, op, key);
                                    }
#line 188 "examples/07-applications/04-calculator.ae"
                                } else {
if (key == ae_const_EQUAL) {
                                        {
#line 189 "examples/07-applications/04-calculator.ae"
(*(intptr_t*)num = (intptr_t)(_AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo3) ((*(intptr_t*)prev)) _AE_SEQ_NEXT _AE_SEQ_LET(_ae_eo4) ((*(intptr_t*)op)) _AE_SEQ_NEXT apply(_ae_eo3, _ae_eo4, (*(intptr_t*)num)) _AE_SEQ_CLOSE));
#line 190 "examples/07-applications/04-calculator.ae"
(*(intptr_t*)prev = (intptr_t)(0));
#line 191 "examples/07-applications/04-calculator.ae"
(*(intptr_t*)op = (intptr_t)(0));
                                        }
#line 192 "examples/07-applications/04-calculator.ae"
                                    } else {
if (key == ae_const_KEY_C) {
                                            {
#line 193 "examples/07-applications/04-calculator.ae"
(*(intptr_t*)num = (intptr_t)(0));
#line 194 "examples/07-applications/04-calculator.ae"
(*(intptr_t*)prev = (intptr_t)(0));
#line 195 "examples/07-applications/04-calculator.ae"
(*(intptr_t*)op = (intptr_t)(0));
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
#line 197 "examples/07-applications/04-calculator.ae"
if (running) {
                    {
#line 198 "examples/07-applications/04-calculator.ae"
_AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo5) ((*(intptr_t*)num)) _AE_SEQ_NEXT _AE_SEQ_LET(_ae_eo6) ((*(intptr_t*)op)) _AE_SEQ_NEXT render(g, _ae_eo5, cursor, _ae_eo6, (*(intptr_t*)prev)) _AE_SEQ_CLOSE;
                    }
                }
            }
        }
#line 201 "examples/07-applications/04-calculator.ae"
_aether_cooked_mode();
aether_write_bytes(stdout, "\033[2J\033[H\033[0m", 11, 0);
fflush(stdout);
#line 203 "examples/07-applications/04-calculator.ae"
puts("Bye!");
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt3, (const void*)_ae_dfc3);
#line 154 "examples/07-applications/04-calculator.ae"
free_grid(g);
        }
        aether_unwind_forget((const void*)&set_op);
        /* deferred */
    _aether_closure_env_release((*(_AeClosure*)&set_op).env); (*(_AeClosure*)&set_op).env = (void*)0;
        aether_unwind_forget((const void*)&digit);
        /* deferred */
    _aether_closure_env_release((*(_AeClosure*)&digit).env); (*(_AeClosure*)&digit).env = (void*)0;
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt2, (const void*)_ae_dfc2);
#line 113 "examples/07-applications/04-calculator.ae"
free(op);
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt1, (const void*)_ae_dfc1);
#line 112 "examples/07-applications/04-calculator.ae"
free(prev);
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt0, (const void*)_ae_dfc0);
#line 111 "examples/07-applications/04-calculator.ae"
free(num);
        }
    }
    return aether_main_status(0);
}
// Closure definitions
static void _closure_fn_0(void* _ae_env_p, void* n, int d) {
    _closure_env_0* _ae_env = (_closure_env_0*)_ae_env_p;
    (void)_ae_env;
#line 116 "examples/07-applications/04-calculator.ae"
(*(intptr_t*)n = (intptr_t)((((*(intptr_t*)n) * (int64_t)10) + (int64_t)d)));
}

static void _closure_fn_1(void* _ae_env_p, void* n, void* p, void* o, int v) {
    _closure_env_1* _ae_env = (_closure_env_1*)_ae_env_p;
    (void)_ae_env;
#line 119 "examples/07-applications/04-calculator.ae"
(*(intptr_t*)p = (intptr_t)((*(intptr_t*)n)));
#line 120 "examples/07-applications/04-calculator.ae"
(*(intptr_t*)n = (intptr_t)(0));
#line 121 "examples/07-applications/04-calculator.ae"
(*(intptr_t*)o = (intptr_t)(v));
}

static void _closure_fn_2(void* _ae_env_p) {
    _closure_env_2* _ae_env = (_closure_env_2*)_ae_env_p;
    (void)_ae_env;
    _AeClosure digit = _ae_env->digit;
    void* num = _ae_env->num;
#line 126 "examples/07-applications/04-calculator.ae"
_closure_fn_0((_closure_env_0*)digit.env, num, 7);
}

#if !AETHER_GCC_COMPAT
static void* _aether_make_env_2(_AeClosure digit, void* num) {
    _closure_env_2* _ae_ce = (_closure_env_2*)_aether_alloc(sizeof(_closure_env_2), 0, "out of memory allocating a closure environment");
    _ae_ce->_ae_dtor = _closure_env_2_free;
    atomic_init(&_ae_ce->_ae_refs, 1);
    _ae_ce->digit = digit; _aether_closure_env_retain(digit.env);
    _ae_ce->num = num;
    return _ae_ce;
}
#endif

static void _closure_fn_3(void* _ae_env_p) {
    _closure_env_3* _ae_env = (_closure_env_3*)_ae_env_p;
    (void)_ae_env;
    _AeClosure digit = _ae_env->digit;
    void* num = _ae_env->num;
#line 127 "examples/07-applications/04-calculator.ae"
_closure_fn_0((_closure_env_0*)digit.env, num, 8);
}

#if !AETHER_GCC_COMPAT
static void* _aether_make_env_3(_AeClosure digit, void* num) {
    _closure_env_3* _ae_ce = (_closure_env_3*)_aether_alloc(sizeof(_closure_env_3), 0, "out of memory allocating a closure environment");
    _ae_ce->_ae_dtor = _closure_env_3_free;
    atomic_init(&_ae_ce->_ae_refs, 1);
    _ae_ce->digit = digit; _aether_closure_env_retain(digit.env);
    _ae_ce->num = num;
    return _ae_ce;
}
#endif

static void _closure_fn_4(void* _ae_env_p) {
    _closure_env_4* _ae_env = (_closure_env_4*)_ae_env_p;
    (void)_ae_env;
    _AeClosure digit = _ae_env->digit;
    void* num = _ae_env->num;
#line 128 "examples/07-applications/04-calculator.ae"
_closure_fn_0((_closure_env_0*)digit.env, num, 9);
}

#if !AETHER_GCC_COMPAT
static void* _aether_make_env_4(_AeClosure digit, void* num) {
    _closure_env_4* _ae_ce = (_closure_env_4*)_aether_alloc(sizeof(_closure_env_4), 0, "out of memory allocating a closure environment");
    _ae_ce->_ae_dtor = _closure_env_4_free;
    atomic_init(&_ae_ce->_ae_refs, 1);
    _ae_ce->digit = digit; _aether_closure_env_retain(digit.env);
    _ae_ce->num = num;
    return _ae_ce;
}
#endif

static void _closure_fn_5(void* _ae_env_p) {
    _closure_env_5* _ae_env = (_closure_env_5*)_ae_env_p;
    (void)_ae_env;
    _AeClosure set_op = _ae_env->set_op;
    void* num = _ae_env->num;
    void* prev = _ae_env->prev;
    void* op = _ae_env->op;
#line 129 "examples/07-applications/04-calculator.ae"
_closure_fn_1((_closure_env_1*)set_op.env, num, prev, op, ae_const_PLUS);
}

#if !AETHER_GCC_COMPAT
static void* _aether_make_env_5(_AeClosure set_op, void* num, void* prev, void* op) {
    _closure_env_5* _ae_ce = (_closure_env_5*)_aether_alloc(sizeof(_closure_env_5), 0, "out of memory allocating a closure environment");
    _ae_ce->_ae_dtor = _closure_env_5_free;
    atomic_init(&_ae_ce->_ae_refs, 1);
    _ae_ce->set_op = set_op; _aether_closure_env_retain(set_op.env);
    _ae_ce->num = num;
    _ae_ce->prev = prev;
    _ae_ce->op = op;
    return _ae_ce;
}
#endif

static void _closure_fn_6(void* _ae_env_p) {
    _closure_env_6* _ae_env = (_closure_env_6*)_ae_env_p;
    (void)_ae_env;
    _AeClosure digit = _ae_env->digit;
    void* num = _ae_env->num;
#line 131 "examples/07-applications/04-calculator.ae"
_closure_fn_0((_closure_env_0*)digit.env, num, 4);
}

#if !AETHER_GCC_COMPAT
static void* _aether_make_env_6(_AeClosure digit, void* num) {
    _closure_env_6* _ae_ce = (_closure_env_6*)_aether_alloc(sizeof(_closure_env_6), 0, "out of memory allocating a closure environment");
    _ae_ce->_ae_dtor = _closure_env_6_free;
    atomic_init(&_ae_ce->_ae_refs, 1);
    _ae_ce->digit = digit; _aether_closure_env_retain(digit.env);
    _ae_ce->num = num;
    return _ae_ce;
}
#endif

static void _closure_fn_7(void* _ae_env_p) {
    _closure_env_7* _ae_env = (_closure_env_7*)_ae_env_p;
    (void)_ae_env;
    _AeClosure digit = _ae_env->digit;
    void* num = _ae_env->num;
#line 132 "examples/07-applications/04-calculator.ae"
_closure_fn_0((_closure_env_0*)digit.env, num, 5);
}

#if !AETHER_GCC_COMPAT
static void* _aether_make_env_7(_AeClosure digit, void* num) {
    _closure_env_7* _ae_ce = (_closure_env_7*)_aether_alloc(sizeof(_closure_env_7), 0, "out of memory allocating a closure environment");
    _ae_ce->_ae_dtor = _closure_env_7_free;
    atomic_init(&_ae_ce->_ae_refs, 1);
    _ae_ce->digit = digit; _aether_closure_env_retain(digit.env);
    _ae_ce->num = num;
    return _ae_ce;
}
#endif

static void _closure_fn_8(void* _ae_env_p) {
    _closure_env_8* _ae_env = (_closure_env_8*)_ae_env_p;
    (void)_ae_env;
    _AeClosure digit = _ae_env->digit;
    void* num = _ae_env->num;
#line 133 "examples/07-applications/04-calculator.ae"
_closure_fn_0((_closure_env_0*)digit.env, num, 6);
}

#if !AETHER_GCC_COMPAT
static void* _aether_make_env_8(_AeClosure digit, void* num) {
    _closure_env_8* _ae_ce = (_closure_env_8*)_aether_alloc(sizeof(_closure_env_8), 0, "out of memory allocating a closure environment");
    _ae_ce->_ae_dtor = _closure_env_8_free;
    atomic_init(&_ae_ce->_ae_refs, 1);
    _ae_ce->digit = digit; _aether_closure_env_retain(digit.env);
    _ae_ce->num = num;
    return _ae_ce;
}
#endif

static void _closure_fn_9(void* _ae_env_p) {
    _closure_env_9* _ae_env = (_closure_env_9*)_ae_env_p;
    (void)_ae_env;
    _AeClosure set_op = _ae_env->set_op;
    void* num = _ae_env->num;
    void* prev = _ae_env->prev;
    void* op = _ae_env->op;
#line 134 "examples/07-applications/04-calculator.ae"
_closure_fn_1((_closure_env_1*)set_op.env, num, prev, op, ae_const_MINUS);
}

#if !AETHER_GCC_COMPAT
static void* _aether_make_env_9(_AeClosure set_op, void* num, void* prev, void* op) {
    _closure_env_9* _ae_ce = (_closure_env_9*)_aether_alloc(sizeof(_closure_env_9), 0, "out of memory allocating a closure environment");
    _ae_ce->_ae_dtor = _closure_env_9_free;
    atomic_init(&_ae_ce->_ae_refs, 1);
    _ae_ce->set_op = set_op; _aether_closure_env_retain(set_op.env);
    _ae_ce->num = num;
    _ae_ce->prev = prev;
    _ae_ce->op = op;
    return _ae_ce;
}
#endif

static void _closure_fn_10(void* _ae_env_p) {
    _closure_env_10* _ae_env = (_closure_env_10*)_ae_env_p;
    (void)_ae_env;
    _AeClosure digit = _ae_env->digit;
    void* num = _ae_env->num;
#line 136 "examples/07-applications/04-calculator.ae"
_closure_fn_0((_closure_env_0*)digit.env, num, 1);
}

#if !AETHER_GCC_COMPAT
static void* _aether_make_env_10(_AeClosure digit, void* num) {
    _closure_env_10* _ae_ce = (_closure_env_10*)_aether_alloc(sizeof(_closure_env_10), 0, "out of memory allocating a closure environment");
    _ae_ce->_ae_dtor = _closure_env_10_free;
    atomic_init(&_ae_ce->_ae_refs, 1);
    _ae_ce->digit = digit; _aether_closure_env_retain(digit.env);
    _ae_ce->num = num;
    return _ae_ce;
}
#endif

static void _closure_fn_11(void* _ae_env_p) {
    _closure_env_11* _ae_env = (_closure_env_11*)_ae_env_p;
    (void)_ae_env;
    _AeClosure digit = _ae_env->digit;
    void* num = _ae_env->num;
#line 137 "examples/07-applications/04-calculator.ae"
_closure_fn_0((_closure_env_0*)digit.env, num, 2);
}

#if !AETHER_GCC_COMPAT
static void* _aether_make_env_11(_AeClosure digit, void* num) {
    _closure_env_11* _ae_ce = (_closure_env_11*)_aether_alloc(sizeof(_closure_env_11), 0, "out of memory allocating a closure environment");
    _ae_ce->_ae_dtor = _closure_env_11_free;
    atomic_init(&_ae_ce->_ae_refs, 1);
    _ae_ce->digit = digit; _aether_closure_env_retain(digit.env);
    _ae_ce->num = num;
    return _ae_ce;
}
#endif

static void _closure_fn_12(void* _ae_env_p) {
    _closure_env_12* _ae_env = (_closure_env_12*)_ae_env_p;
    (void)_ae_env;
    _AeClosure digit = _ae_env->digit;
    void* num = _ae_env->num;
#line 138 "examples/07-applications/04-calculator.ae"
_closure_fn_0((_closure_env_0*)digit.env, num, 3);
}

#if !AETHER_GCC_COMPAT
static void* _aether_make_env_12(_AeClosure digit, void* num) {
    _closure_env_12* _ae_ce = (_closure_env_12*)_aether_alloc(sizeof(_closure_env_12), 0, "out of memory allocating a closure environment");
    _ae_ce->_ae_dtor = _closure_env_12_free;
    atomic_init(&_ae_ce->_ae_refs, 1);
    _ae_ce->digit = digit; _aether_closure_env_retain(digit.env);
    _ae_ce->num = num;
    return _ae_ce;
}
#endif

static void _closure_fn_13(void* _ae_env_p) {
    _closure_env_13* _ae_env = (_closure_env_13*)_ae_env_p;
    (void)_ae_env;
    _AeClosure set_op = _ae_env->set_op;
    void* num = _ae_env->num;
    void* prev = _ae_env->prev;
    void* op = _ae_env->op;
#line 139 "examples/07-applications/04-calculator.ae"
_closure_fn_1((_closure_env_1*)set_op.env, num, prev, op, ae_const_STAR);
}

#if !AETHER_GCC_COMPAT
static void* _aether_make_env_13(_AeClosure set_op, void* num, void* prev, void* op) {
    _closure_env_13* _ae_ce = (_closure_env_13*)_aether_alloc(sizeof(_closure_env_13), 0, "out of memory allocating a closure environment");
    _ae_ce->_ae_dtor = _closure_env_13_free;
    atomic_init(&_ae_ce->_ae_refs, 1);
    _ae_ce->set_op = set_op; _aether_closure_env_retain(set_op.env);
    _ae_ce->num = num;
    _ae_ce->prev = prev;
    _ae_ce->op = op;
    return _ae_ce;
}
#endif

static void _closure_fn_14(void* _ae_env_p) {
    _closure_env_14* _ae_env = (_closure_env_14*)_ae_env_p;
    (void)_ae_env;
    _AeClosure digit = _ae_env->digit;
    void* num = _ae_env->num;
#line 141 "examples/07-applications/04-calculator.ae"
_closure_fn_0((_closure_env_0*)digit.env, num, 0);
}

#if !AETHER_GCC_COMPAT
static void* _aether_make_env_14(_AeClosure digit, void* num) {
    _closure_env_14* _ae_ce = (_closure_env_14*)_aether_alloc(sizeof(_closure_env_14), 0, "out of memory allocating a closure environment");
    _ae_ce->_ae_dtor = _closure_env_14_free;
    atomic_init(&_ae_ce->_ae_refs, 1);
    _ae_ce->digit = digit; _aether_closure_env_retain(digit.env);
    _ae_ce->num = num;
    return _ae_ce;
}
#endif

static void _closure_fn_15(void* _ae_env_p) {
    _closure_env_15* _ae_env = (_closure_env_15*)_ae_env_p;
    (void)_ae_env;
    void* num = _ae_env->num;
    void* prev = _ae_env->prev;
    void* op = _ae_env->op;
#line 143 "examples/07-applications/04-calculator.ae"
(*(intptr_t*)num = (intptr_t)(0));
#line 144 "examples/07-applications/04-calculator.ae"
(*(intptr_t*)prev = (intptr_t)(0));
#line 145 "examples/07-applications/04-calculator.ae"
(*(intptr_t*)op = (intptr_t)(0));
}

#if !AETHER_GCC_COMPAT
static void* _aether_make_env_15(void* num, void* prev, void* op) {
    _closure_env_15* _ae_ce = (_closure_env_15*)_aether_alloc(sizeof(_closure_env_15), 0, "out of memory allocating a closure environment");
    _ae_ce->_ae_dtor = _closure_env_15_free;
    atomic_init(&_ae_ce->_ae_refs, 1);
    _ae_ce->num = num;
    _ae_ce->prev = prev;
    _ae_ce->op = op;
    return _ae_ce;
}
#endif

static void _closure_fn_16(void* _ae_env_p) {
    _closure_env_16* _ae_env = (_closure_env_16*)_ae_env_p;
    (void)_ae_env;
    void* num = _ae_env->num;
    void* prev = _ae_env->prev;
    void* op = _ae_env->op;
_AE_C11_ONLY(int64_t _ae_eo7;) _AE_C11_ONLY(int64_t _ae_eo8;) 
#line 148 "examples/07-applications/04-calculator.ae"
(*(intptr_t*)num = (intptr_t)(_AE_SEQ_OPEN _AE_SEQ_LET(_ae_eo7) ((*(intptr_t*)prev)) _AE_SEQ_NEXT _AE_SEQ_LET(_ae_eo8) ((*(intptr_t*)op)) _AE_SEQ_NEXT apply(_ae_eo7, _ae_eo8, (*(intptr_t*)num)) _AE_SEQ_CLOSE));
#line 149 "examples/07-applications/04-calculator.ae"
(*(intptr_t*)prev = (intptr_t)(0));
#line 150 "examples/07-applications/04-calculator.ae"
(*(intptr_t*)op = (intptr_t)(0));
}

#if !AETHER_GCC_COMPAT
static void* _aether_make_env_16(void* num, void* prev, void* op) {
    _closure_env_16* _ae_ce = (_closure_env_16*)_aether_alloc(sizeof(_closure_env_16), 0, "out of memory allocating a closure environment");
    _ae_ce->_ae_dtor = _closure_env_16_free;
    atomic_init(&_ae_ce->_ae_refs, 1);
    _ae_ce->num = num;
    _ae_ce->prev = prev;
    _ae_ce->op = op;
    return _ae_ce;
}
#endif

static void _closure_fn_17(void* _ae_env_p) {
    _closure_env_17* _ae_env = (_closure_env_17*)_ae_env_p;
    (void)_ae_env;
    _AeClosure set_op = _ae_env->set_op;
    void* num = _ae_env->num;
    void* prev = _ae_env->prev;
    void* op = _ae_env->op;
#line 152 "examples/07-applications/04-calculator.ae"
_closure_fn_1((_closure_env_1*)set_op.env, num, prev, op, ae_const_SLASH);
}

#if !AETHER_GCC_COMPAT
static void* _aether_make_env_17(_AeClosure set_op, void* num, void* prev, void* op) {
    _closure_env_17* _ae_ce = (_closure_env_17*)_aether_alloc(sizeof(_closure_env_17), 0, "out of memory allocating a closure environment");
    _ae_ce->_ae_dtor = _closure_env_17_free;
    atomic_init(&_ae_ce->_ae_refs, 1);
    _ae_ce->set_op = set_op; _aether_closure_env_retain(set_op.env);
    _ae_ce->num = num;
    _ae_ce->prev = prev;
    _ae_ce->op = op;
    return _ae_ce;
}
#endif


// Deferred statements a panic runs (#2923)
static void _ae_defer_0(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* num; memcpy(&num, _ae_c[0], sizeof(num));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&num, sizeof(num) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 111 "examples/07-applications/04-calculator.ae"
free(num);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
static void _ae_defer_1(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* prev; memcpy(&prev, _ae_c[0], sizeof(prev));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&prev, sizeof(prev) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 112 "examples/07-applications/04-calculator.ae"
free(prev);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
static void _ae_defer_2(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* op; memcpy(&op, _ae_c[0], sizeof(op));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&op, sizeof(op) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 113 "examples/07-applications/04-calculator.ae"
free(op);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
static void _ae_defer_3(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    void* g; memcpy(&g, _ae_c[0], sizeof(g));
    const _AeBack _ae_back[] = { { _ae_c[0], (const void*)&g, sizeof(g) }, { NULL, NULL, 0 } };
    (void)aether_unwind_track((const void*)_ae_back, _ae_write_back);
#line 154 "examples/07-applications/04-calculator.ae"
free_grid(g);
    aether_unwind_forget((const void*)_ae_back);
    _ae_write_back((const void*)_ae_back);
}
