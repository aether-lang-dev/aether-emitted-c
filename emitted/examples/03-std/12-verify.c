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
static const char _ae_slit_09eb4f5e1b759c3a_bytes[] = "not an NPI1 image";
static const _AeStaticStr _ae_slit_09eb4f5e1b759c3a = { 0xAE57C0DEu, 0x7FFFFFFF, 17, 18, (char*)_ae_slit_09eb4f5e1b759c3a_bytes };
static const char _ae_slit_06c3927a6ef04555_bytes[] = "image length cannot be negative";
static const _AeStaticStr _ae_slit_06c3927a6ef04555 = { 0xAE57C0DEu, 0x7FFFFFFF, 31, 32, (char*)_ae_slit_06c3927a6ef04555_bytes };
static const char _ae_slit_50d7146851093bcb_bytes[] = "image is null with a positive length";
static const _AeStaticStr _ae_slit_50d7146851093bcb = { 0xAE57C0DEu, 0x7FFFFFFF, 36, 37, (char*)_ae_slit_50d7146851093bcb_bytes };
static const char _ae_slit_b9e086e32551d9d4_bytes[] = "allocation failed";
static const _AeStaticStr _ae_slit_b9e086e32551d9d4 = { 0xAE57C0DEu, 0x7FFFFFFF, 17, 18, (char*)_ae_slit_b9e086e32551d9d4_bytes };
static const char _ae_slit_be44fc995198856f_bytes[] = "null bytes";
static const _AeStaticStr _ae_slit_be44fc995198856f = { 0xAE57C0DEu, 0x7FFFFFFF, 10, 11, (char*)_ae_slit_be44fc995198856f_bytes };
typedef struct { int _0; const char* _1; } _tuple_int_string;
typedef struct { void* _0; const char* _1; } _tuple_ptr_string;

/* Ownership of composite values (#2921): retain and drop every part. */
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_int_string(_tuple_int_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_int_string(_tuple_int_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_int_string(_tuple_int_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_ptr_string(_tuple_ptr_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_ptr_string(_tuple_ptr_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_ptr_string(_tuple_ptr_string* p);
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
// Forward declarations
void* to_bytes(AetherSlice);
_tuple_int_string verify_npi(AetherSlice);
static inline AETHER_MAYBE_UNUSED _tuple_ptr_string verify_open(void*, int);
static inline AETHER_MAYBE_UNUSED _tuple_ptr_string verify_open_bytes(void*);
static inline AETHER_MAYBE_UNUSED void verify_free(void*);
static inline AETHER_MAYBE_UNUSED int verify_failed(void*);
static inline AETHER_MAYBE_UNUSED int verify_done(void*);
static inline AETHER_MAYBE_UNUSED const char* verify_error(void*);
static inline AETHER_MAYBE_UNUSED int64_t verify_pos(void*);
static inline AETHER_MAYBE_UNUSED int verify_read_u8(void*);
static inline AETHER_MAYBE_UNUSED int verify_read_be_u32(void*);
static inline AETHER_MAYBE_UNUSED int verify_read_le_u32(void*);
static inline AETHER_MAYBE_UNUSED int64_t verify_read_uleb(void*);
static inline AETHER_MAYBE_UNUSED int verify_read_u8_range(void*, int, int);
static inline AETHER_MAYBE_UNUSED int verify_reject(void*, const char*);
static inline AETHER_MAYBE_UNUSED int64_t verify_declared(void*, int64_t, int64_t);
static inline AETHER_MAYBE_UNUSED int verify_seek(void*, int64_t);
static inline AETHER_MAYBE_UNUSED int verify_expect_end(void*);
static inline AETHER_MAYBE_UNUSED int verify_mark(void*, int64_t);
static inline AETHER_MAYBE_UNUSED int verify_link_or_null(void*, int64_t);
static inline AETHER_MAYBE_UNUSED void* bytes_data(void*);
static inline AETHER_MAYBE_UNUSED int bytes_set_length(void*, int);
static inline AETHER_MAYBE_UNUSED void* bytes_new(int);
static inline AETHER_MAYBE_UNUSED int bytes_length(void*);
static inline AETHER_MAYBE_UNUSED int bytes_set(void*, int, int);
static inline AETHER_MAYBE_UNUSED void bytes_free(void*);

// Extern C function: aether_verify_open_raw
void* aether_verify_open_raw(void*, int);

// Extern C function: aether_verify_free
void aether_verify_free(void*);

// Extern C function: aether_verify_read_u8
int aether_verify_read_u8(void*);

// Extern C function: aether_verify_read_be_u16
int aether_verify_read_be_u16(void*);

// Extern C function: aether_verify_read_be_u32
int aether_verify_read_be_u32(void*);

// Extern C function: aether_verify_read_be_u64
int64_t aether_verify_read_be_u64(void*);

// Extern C function: aether_verify_read_le_u16
int aether_verify_read_le_u16(void*);

// Extern C function: aether_verify_read_le_u32
int aether_verify_read_le_u32(void*);

// Extern C function: aether_verify_read_le_u64
int64_t aether_verify_read_le_u64(void*);

// Extern C function: aether_verify_read_uleb
int64_t aether_verify_read_uleb(void*);

// Extern C function: aether_verify_read_sleb
int64_t aether_verify_read_sleb(void*);

// Extern C function: aether_verify_read_view
void* aether_verify_read_view(void*, int64_t);

// Extern C function: aether_verify_expect_u8
int aether_verify_expect_u8(void*, int);

// Extern C function: aether_verify_read_u8_range
int aether_verify_read_u8_range(void*, int, int);

// Extern C function: aether_verify_reject
int aether_verify_reject(void*, const char*);

// Extern C function: aether_verify_declared
int64_t aether_verify_declared(void*, int64_t, int64_t);

// Extern C function: aether_verify_within
int aether_verify_within(void*, int64_t, int64_t);

// Extern C function: aether_verify_skip
int aether_verify_skip(void*, int64_t);

// Extern C function: aether_verify_seek
int aether_verify_seek(void*, int64_t);

// Extern C function: aether_verify_expect_end
int aether_verify_expect_end(void*);

// Extern C function: aether_verify_at_end
int aether_verify_at_end(void*);

// Extern C function: aether_verify_mark
int aether_verify_mark(void*, int64_t);

// Extern C function: aether_verify_link
int aether_verify_link(void*, int64_t);

// Extern C function: aether_verify_link_or_null
int aether_verify_link_or_null(void*, int64_t);

// Extern C function: aether_verify_failed
int aether_verify_failed(void*);

// Extern C function: aether_verify_done
int aether_verify_done(void*);

// Extern C function: aether_verify_error
const char* aether_verify_error(void*);

// Extern C function: aether_verify_pos
int64_t aether_verify_pos(void*);

// Extern C function: aether_verify_remaining
int64_t aether_verify_remaining(void*);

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

// Extern C function: exit (libc-provided, declaration skipped)

static void _ae_defer_0(const void* _ae_p);
static void _ae_defer_1(const void* _ae_p);
static void _ae_defer_2(const void* _ae_p);
// Import: std.verify
// Import: std.bytes
#line 26 "examples/03-std/12-verify.ae"
static AETHER_MAYBE_UNUSED void* to_bytes__aether_view(AetherSlice vals) {
#line 27 "examples/03-std/12-verify.ae"
void* b = bytes_new((aether_slice_len_int(vals)));
#line 28 "examples/03-std/12-verify.ae"
int i = 0;
while (i < (aether_slice_len_int(vals))) {
        {
#line 30 "examples/03-std/12-verify.ae"
bytes_set(b, i, (*(int*)aether_slice_view_at(vals, (int64_t)(i), sizeof(int))));
#line 31 "examples/03-std/12-verify.ae"
i = (i + 1);
        }
    }
#line 33 "examples/03-std/12-verify.ae"
bytes_set_length(b, (aether_slice_len_int(vals)));
#line 34 "examples/03-std/12-verify.ae"
    {
        void* _ae_builder_ret = b;
#line 34 "examples/03-std/12-verify.ae"
#line 34 "examples/03-std/12-verify.ae"
        return _ae_builder_ret;
    }
}

#line 26 "examples/03-std/12-verify.ae"
void* to_bytes(AetherSlice vals) {
    if (vals.len == AETHER_SLICE_UNBOUNDED) return to_bytes__aether_view(vals);
#line 27 "examples/03-std/12-verify.ae"
void* b = bytes_new((aether_slice_len_int(vals)));
#line 28 "examples/03-std/12-verify.ae"
int i = 0;
while (i < (aether_slice_len_int(vals))) {
        {
#line 30 "examples/03-std/12-verify.ae"
bytes_set(b, i, (*(int*)aether_slice_view_at(vals, (int64_t)(i), sizeof(int))));
#line 31 "examples/03-std/12-verify.ae"
i = (i + 1);
        }
    }
#line 33 "examples/03-std/12-verify.ae"
bytes_set_length(b, (aether_slice_len_int(vals)));
#line 34 "examples/03-std/12-verify.ae"
    {
        void* _ae_builder_ret = b;
#line 34 "examples/03-std/12-verify.ae"
#line 34 "examples/03-std/12-verify.ae"
        return _ae_builder_ret;
    }
}

#line 41 "examples/03-std/12-verify.ae"
_tuple_int_string verify_npi(AetherSlice vals) {
    const char* err = NULL;
    const char* reason = NULL;
    aether_unwind_track_str_place((const void*)&err, NULL);
    aether_unwind_track_str_place((const void*)&reason, NULL);
#line 42 "examples/03-std/12-verify.ae"
void* b = to_bytes(vals);
#line 43 "examples/03-std/12-verify.ae"
    _tuple_ptr_string _ae_tup0 = verify_open_bytes(b);
    void* v = _ae_tup0._0;
    { const char* _ae_tmp_old = err; err = _ae_tup0._1; aether_heap_str_free(_ae_tmp_old); }
#line 44 "examples/03-std/12-verify.ae"
if (!string_equals(err, ((const char*)&_ae_slit_cbf29ce484222325))) {
        {
#line 45 "examples/03-std/12-verify.ae"
bytes_free(b);
#line 46 "examples/03-std/12-verify.ae"
            {
                _tuple_int_string _ae_builder_ret = (_tuple_int_string){false, aether_uniform_heap_str((const char*)(err), 0)};
#line 46 "examples/03-std/12-verify.ae"
                /* deferred */ aether_unwind_forget((const void*)&reason); aether_heap_str_free(reason); reason = NULL;
                /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 46 "examples/03-std/12-verify.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 48 "examples/03-std/12-verify.ae"
int magic = verify_read_be_u32(v);
#line 49 "examples/03-std/12-verify.ae"
if (magic != 0x4E504931) {
        {
#line 50 "examples/03-std/12-verify.ae"
verify_reject(v, ((const char*)&_ae_slit_09eb4f5e1b759c3a));
        }
    }
#line 52 "examples/03-std/12-verify.ae"
int64_t count = verify_read_uleb(v);
#line 56 "examples/03-std/12-verify.ae"
verify_declared(v, count, 10);
#line 57 "examples/03-std/12-verify.ae"
if ((!(verify_failed(v)))) {
        {
#line 58 "examples/03-std/12-verify.ae"
int i = 0;
            int64_t start = 0;
            int _tag = 0; (void)_tag;
            int _payload = 0; (void)_payload;
            int left = 0;
            int right = 0;
while ((i < count) && (!(verify_failed(v)))) {
                {
#line 60 "examples/03-std/12-verify.ae"
start = verify_pos(v);
#line 61 "examples/03-std/12-verify.ae"
_tag = verify_read_u8_range(v, 1, 2);
#line 62 "examples/03-std/12-verify.ae"
_payload = verify_read_u8(v);
#line 63 "examples/03-std/12-verify.ae"
left = verify_read_le_u32(v);
#line 64 "examples/03-std/12-verify.ae"
right = verify_read_le_u32(v);
#line 65 "examples/03-std/12-verify.ae"
verify_mark(v, start);
#line 66 "examples/03-std/12-verify.ae"
verify_link_or_null(v, left);
#line 67 "examples/03-std/12-verify.ae"
verify_link_or_null(v, right);
#line 68 "examples/03-std/12-verify.ae"
i = (i + 1);
                }
            }
#line 70 "examples/03-std/12-verify.ae"
verify_expect_end(v);
        }
    }
#line 72 "examples/03-std/12-verify.ae"
int ok = verify_done(v);
#line 73 "examples/03-std/12-verify.ae"
{ const char* _ae_new = (const char*)(verify_error(v)); const char* _ae_tmp_old = reason; reason = _ae_new; aether_heap_str_free(_ae_tmp_old); }
#line 74 "examples/03-std/12-verify.ae"
verify_free(v);
#line 75 "examples/03-std/12-verify.ae"
bytes_free(b);
const char* _ae_mv0; 
#line 76 "examples/03-std/12-verify.ae"
    {
        _tuple_int_string _ae_builder_ret = (_tuple_int_string){ok, (_ae_mv0 = reason, reason = NULL, _ae_mv0)};
#line 76 "examples/03-std/12-verify.ae"
        /* deferred */ aether_unwind_forget((const void*)&reason); aether_heap_str_free(reason); reason = NULL;
        /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
#line 76 "examples/03-std/12-verify.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&reason); aether_heap_str_free(reason); reason = NULL;
    /* deferred */ aether_unwind_forget((const void*)&err); aether_heap_str_free(err); err = NULL;
}

#line 109 "std/verify/module.ae"
static inline AETHER_MAYBE_UNUSED _tuple_ptr_string verify_open(void* data, int len) {
#line 110 "std/verify/module.ae"
if (len < 0) {
        {
#line 111 "std/verify/module.ae"
            {
                _tuple_ptr_string _ae_builder_ret = (_tuple_ptr_string){NULL, ((const char*)&_ae_slit_06c3927a6ef04555)};
#line 111 "std/verify/module.ae"
#line 111 "std/verify/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 113 "std/verify/module.ae"
if ((data == NULL) && (len > 0)) {
        {
#line 114 "std/verify/module.ae"
            {
                _tuple_ptr_string _ae_builder_ret = (_tuple_ptr_string){NULL, ((const char*)&_ae_slit_50d7146851093bcb)};
#line 114 "std/verify/module.ae"
#line 114 "std/verify/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 116 "std/verify/module.ae"
void* v = aether_verify_open_raw(data, len);
#line 117 "std/verify/module.ae"
if (v == NULL) {
        {
#line 118 "std/verify/module.ae"
            {
                _tuple_ptr_string _ae_builder_ret = (_tuple_ptr_string){NULL, ((const char*)&_ae_slit_b9e086e32551d9d4)};
#line 118 "std/verify/module.ae"
#line 118 "std/verify/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 120 "std/verify/module.ae"
    {
        _tuple_ptr_string _ae_builder_ret = (_tuple_ptr_string){v, ((const char*)&_ae_slit_cbf29ce484222325)};
#line 120 "std/verify/module.ae"
#line 120 "std/verify/module.ae"
        return _ae_builder_ret;
    }
}

#line 126 "std/verify/module.ae"
static inline AETHER_MAYBE_UNUSED _tuple_ptr_string verify_open_bytes(void* b) {
    const char* e = NULL;
    aether_unwind_track_str_place((const void*)&e, NULL);
#line 127 "std/verify/module.ae"
if (b == NULL) {
        {
#line 128 "std/verify/module.ae"
            {
                _tuple_ptr_string _ae_builder_ret = (_tuple_ptr_string){NULL, ((const char*)&_ae_slit_be44fc995198856f)};
#line 128 "std/verify/module.ae"
                /* deferred */ aether_unwind_forget((const void*)&e); aether_heap_str_free(e); e = NULL;
#line 128 "std/verify/module.ae"
                return _ae_builder_ret;
            }
        }
    }
#line 130 "std/verify/module.ae"
void* d = bytes_data(b);
#line 131 "std/verify/module.ae"
int n = bytes_length(b);
#line 132 "std/verify/module.ae"
    _tuple_ptr_string _ae_tup1 = verify_open(d, n);
    void* v = _ae_tup1._0;
    { const char* _ae_tmp_old = e; e = _ae_tup1._1; aether_heap_str_free(_ae_tmp_old); }
const char* _ae_mv1; 
#line 133 "std/verify/module.ae"
    {
        _tuple_ptr_string _ae_builder_ret = (_tuple_ptr_string){v, (_ae_mv1 = e, e = NULL, _ae_mv1)};
#line 133 "std/verify/module.ae"
        /* deferred */ aether_unwind_forget((const void*)&e); aether_heap_str_free(e); e = NULL;
#line 133 "std/verify/module.ae"
        return _ae_builder_ret;
    }
    /* deferred */ aether_unwind_forget((const void*)&e); aether_heap_str_free(e); e = NULL;
}

#line 138 "std/verify/module.ae"
static inline AETHER_MAYBE_UNUSED void verify_free(void* v) {
#line 139 "std/verify/module.ae"
aether_verify_free(v);
}

#line 147 "std/verify/module.ae"
static inline AETHER_MAYBE_UNUSED int verify_failed(void* v) {
#line 148 "std/verify/module.ae"
    {
        int _ae_builder_ret = (aether_verify_failed(v) == 1);
#line 148 "std/verify/module.ae"
#line 148 "std/verify/module.ae"
        return _ae_builder_ret;
    }
}

#line 158 "std/verify/module.ae"
static inline AETHER_MAYBE_UNUSED int verify_done(void* v) {
#line 159 "std/verify/module.ae"
    {
        int _ae_builder_ret = (aether_verify_done(v) == 1);
#line 159 "std/verify/module.ae"
#line 159 "std/verify/module.ae"
        return _ae_builder_ret;
    }
}

#line 165 "std/verify/module.ae"
static inline AETHER_MAYBE_UNUSED const char* verify_error(void* v) {
#line 166 "std/verify/module.ae"
    {
        const char* _ae_builder_ret = aether_uniform_heap_str((const char*)(aether_verify_error(v)), 0);
#line 166 "std/verify/module.ae"
#line 166 "std/verify/module.ae"
        return _ae_builder_ret;
    }
}

#line 170 "std/verify/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t verify_pos(void* v) {
#line 171 "std/verify/module.ae"
    {
        int64_t _ae_builder_ret = aether_verify_pos(v);
#line 171 "std/verify/module.ae"
#line 171 "std/verify/module.ae"
        return _ae_builder_ret;
    }
}

#line 195 "std/verify/module.ae"
static inline AETHER_MAYBE_UNUSED int verify_read_u8(void* v) {
#line 196 "std/verify/module.ae"
    {
        int _ae_builder_ret = aether_verify_read_u8(v);
#line 196 "std/verify/module.ae"
#line 196 "std/verify/module.ae"
        return _ae_builder_ret;
    }
}

#line 208 "std/verify/module.ae"
static inline AETHER_MAYBE_UNUSED int verify_read_be_u32(void* v) {
#line 209 "std/verify/module.ae"
    {
        int _ae_builder_ret = aether_verify_read_be_u32(v);
#line 209 "std/verify/module.ae"
#line 209 "std/verify/module.ae"
        return _ae_builder_ret;
    }
}

#line 226 "std/verify/module.ae"
static inline AETHER_MAYBE_UNUSED int verify_read_le_u32(void* v) {
#line 227 "std/verify/module.ae"
    {
        int _ae_builder_ret = aether_verify_read_le_u32(v);
#line 227 "std/verify/module.ae"
#line 227 "std/verify/module.ae"
        return _ae_builder_ret;
    }
}

#line 242 "std/verify/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t verify_read_uleb(void* v) {
#line 243 "std/verify/module.ae"
    {
        int64_t _ae_builder_ret = aether_verify_read_uleb(v);
#line 243 "std/verify/module.ae"
#line 243 "std/verify/module.ae"
        return _ae_builder_ret;
    }
}

#line 274 "std/verify/module.ae"
static inline AETHER_MAYBE_UNUSED int verify_read_u8_range(void* v, int lo, int hi) {
#line 275 "std/verify/module.ae"
    {
        int _ae_builder_ret = aether_verify_read_u8_range(v, lo, hi);
#line 275 "std/verify/module.ae"
#line 275 "std/verify/module.ae"
        return _ae_builder_ret;
    }
}

#line 283 "std/verify/module.ae"
static inline AETHER_MAYBE_UNUSED int verify_reject(void* v, const char* msg) {
#line 284 "std/verify/module.ae"
    {
        int _ae_builder_ret = (aether_verify_reject(v, aether_string_data(msg)) == 1);
#line 284 "std/verify/module.ae"
#line 284 "std/verify/module.ae"
        return _ae_builder_ret;
    }
}

#line 293 "std/verify/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t verify_declared(void* v, int64_t n, int64_t unit) {
#line 294 "std/verify/module.ae"
    {
        int64_t _ae_builder_ret = aether_verify_declared(v, n, unit);
#line 294 "std/verify/module.ae"
#line 294 "std/verify/module.ae"
        return _ae_builder_ret;
    }
}

#line 316 "std/verify/module.ae"
static inline AETHER_MAYBE_UNUSED int verify_seek(void* v, int64_t pos) {
#line 317 "std/verify/module.ae"
    {
        int _ae_builder_ret = (aether_verify_seek(v, pos) == 1);
#line 317 "std/verify/module.ae"
#line 317 "std/verify/module.ae"
        return _ae_builder_ret;
    }
}

#line 324 "std/verify/module.ae"
static inline AETHER_MAYBE_UNUSED int verify_expect_end(void* v) {
#line 325 "std/verify/module.ae"
    {
        int _ae_builder_ret = (aether_verify_expect_end(v) == 1);
#line 325 "std/verify/module.ae"
#line 325 "std/verify/module.ae"
        return _ae_builder_ret;
    }
}

#line 341 "std/verify/module.ae"
static inline AETHER_MAYBE_UNUSED int verify_mark(void* v, int64_t off) {
#line 342 "std/verify/module.ae"
    {
        int _ae_builder_ret = (aether_verify_mark(v, off) == 1);
#line 342 "std/verify/module.ae"
#line 342 "std/verify/module.ae"
        return _ae_builder_ret;
    }
}

#line 358 "std/verify/module.ae"
static inline AETHER_MAYBE_UNUSED int verify_link_or_null(void* v, int64_t off) {
#line 359 "std/verify/module.ae"
    {
        int _ae_builder_ret = (aether_verify_link_or_null(v, off) == 1);
#line 359 "std/verify/module.ae"
#line 359 "std/verify/module.ae"
        return _ae_builder_ret;
    }
}

#line 84 "std/bytes/module.ae"
static inline AETHER_MAYBE_UNUSED void* bytes_data(void* b) {
    {
        void* _ae_builder_ret = aether_bytes_data(b);
#line 84 "std/bytes/module.ae"
#line 84 "std/bytes/module.ae"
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

#line 328 "std/bytes/module.ae"
static inline AETHER_MAYBE_UNUSED void bytes_free(void* b) {
#line 329 "std/bytes/module.ae"
aether_bytes_free(b);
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
    
    const char* reason = NULL;
    const char* _e = NULL;
    const char* reason2 = NULL;
    const char* reason3 = NULL;
    const char* reason4 = NULL;
    aether_unwind_track_str_place((const void*)&reason, NULL);
    aether_unwind_track_str_place((const void*)&_e, NULL);
    aether_unwind_track_str_place((const void*)&reason2, NULL);
    aether_unwind_track_str_place((const void*)&reason3, NULL);
    aether_unwind_track_str_place((const void*)&reason4, NULL);
    {
#line 82 "examples/03-std/12-verify.ae"
int vals[35] = {0x4E, 0x50, 0x49, 0x31, 0x03, 0x02, 0x00, 0x0F, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00, 0x00, 0x01, 0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
        (void)vals;
#line 89 "examples/03-std/12-verify.ae"
_aether_interp_print("an NPI1 node-pool image: %d bytes, 3 nodes, links as u32le offsets\n", (int)(35));
#line 91 "examples/03-std/12-verify.ae"
        _tuple_int_string _ae_tup2 = verify_npi(aether_slice_borrowed(aether_slice_make((void*)(vals), 35)));
        int ok = _ae_tup2._0;
        { const char* _ae_tmp_old = reason; reason = _ae_tup2._1; aether_heap_str_free(_ae_tmp_old); }
#line 92 "examples/03-std/12-verify.ae"
if ((!(ok))) {
            {
#line 93 "examples/03-std/12-verify.ae"
_aether_interp_print("BUG: the well-formed image refused: %s\n", (const void*)(reason));
#line 94 "examples/03-std/12-verify.ae"
{ int _ae_exit_code = (int)(1);
                /* deferred */ aether_unwind_forget((const void*)&reason4); aether_heap_str_free(reason4); reason4 = NULL;
                /* deferred */ aether_unwind_forget((const void*)&reason3); aether_heap_str_free(reason3); reason3 = NULL;
                /* deferred */ aether_unwind_forget((const void*)&reason2); aether_heap_str_free(reason2); reason2 = NULL;
                /* deferred */ aether_unwind_forget((const void*)&_e); aether_heap_str_free(_e); _e = NULL;
                /* deferred */ aether_unwind_forget((const void*)&reason); aether_heap_str_free(reason); reason = NULL;
                exit(_ae_exit_code); }
            }
        }
#line 96 "examples/03-std/12-verify.ae"
puts("verified: done() is true, so the values may be built");
#line 100 "examples/03-std/12-verify.ae"
void* b = to_bytes(aether_slice_borrowed(aether_slice_make((void*)(vals), 35)));
#line 101 "examples/03-std/12-verify.ae"
        _tuple_ptr_string _ae_tup3 = verify_open_bytes(b);
        void* v = _ae_tup3._0;
        { const char* _ae_tmp_old = _e; _e = _ae_tup3._1; aether_heap_str_free(_ae_tmp_old); }
#line 102 "examples/03-std/12-verify.ae"
verify_seek(v, 5);
#line 103 "examples/03-std/12-verify.ae"
int i = 0;
        int tag = 0;
        int payload = 0;
        int left = 0;
        int right = 0;
while (i < 3) {
            {
#line 105 "examples/03-std/12-verify.ae"
tag = verify_read_u8(v);
#line 106 "examples/03-std/12-verify.ae"
payload = verify_read_u8(v);
#line 107 "examples/03-std/12-verify.ae"
left = verify_read_le_u32(v);
#line 108 "examples/03-std/12-verify.ae"
right = verify_read_le_u32(v);
#line 109 "examples/03-std/12-verify.ae"
if (tag == 2) {
                    {
#line 110 "examples/03-std/12-verify.ae"
_aether_interp_print("  node %d: branch -> %d, %d\n", (int)i, (int)left, (int)right);
                    }
#line 111 "examples/03-std/12-verify.ae"
                } else {
                    {
#line 112 "examples/03-std/12-verify.ae"
_aether_interp_print("  node %d: leaf, payload %d\n", (int)i, (int)payload);
                    }
                }
#line 114 "examples/03-std/12-verify.ae"
i = (i + 1);
            }
        }
#line 116 "examples/03-std/12-verify.ae"
verify_free(v);
#line 117 "examples/03-std/12-verify.ae"
bytes_free(b);
#line 122 "examples/03-std/12-verify.ae"
AetherSlice tampered = aether_slice_alloc((int64_t)((35)), sizeof(int), NULL);
        (void)tampered;
        void* _ae_dfc0[1] = { (void*)&tampered }; int _ae_dt0 = aether_slice_journal((const void*)_ae_dfc0, *(AetherSlice*)&tampered, _ae_defer_0);
        (void)_ae_dt0;
#line 123 "examples/03-std/12-verify.ae"
i = 0;
while (i < (35)) {
            {
#line 125 "examples/03-std/12-verify.ae"
((*(int*)aether_slice_at_w(tampered, (int64_t)(i), sizeof(int), "examples/03-std/12-verify.ae", 125)) = vals[i]);
#line 126 "examples/03-std/12-verify.ae"
i = (i + 1);
            }
        }
#line 128 "examples/03-std/12-verify.ae"
((*(int*)aether_slice_at_w(tampered, (int64_t)(7), sizeof(int), "examples/03-std/12-verify.ae", 128)) = 200);
#line 129 "examples/03-std/12-verify.ae"
        _tuple_int_string _ae_tup4 = verify_npi(tampered);
        int ok2 = _ae_tup4._0;
        { const char* _ae_tmp_old = reason2; reason2 = _ae_tup4._1; aether_heap_str_free(_ae_tmp_old); }
#line 130 "examples/03-std/12-verify.ae"
_aether_interp_print("tampered link: refused = %s, because %s\n", (!(ok2)) ? "true" : "false", (const void*)(reason2));
#line 135 "examples/03-std/12-verify.ae"
AetherSlice bomb = aether_slice_alloc((int64_t)(25), sizeof(int), NULL);
        (void)bomb;
        void* _ae_dfc1[1] = { (void*)&bomb }; int _ae_dt1 = aether_slice_journal((const void*)_ae_dfc1, *(AetherSlice*)&bomb, _ae_defer_1);
        (void)_ae_dt1;
#line 136 "examples/03-std/12-verify.ae"
((*(int*)aether_slice_at_w(bomb, (int64_t)(0), sizeof(int), "examples/03-std/12-verify.ae", 136)) = 0x4E);
#line 137 "examples/03-std/12-verify.ae"
((*(int*)aether_slice_at_w(bomb, (int64_t)(1), sizeof(int), "examples/03-std/12-verify.ae", 137)) = 0x50);
#line 138 "examples/03-std/12-verify.ae"
((*(int*)aether_slice_at_w(bomb, (int64_t)(2), sizeof(int), "examples/03-std/12-verify.ae", 138)) = 0x49);
#line 139 "examples/03-std/12-verify.ae"
((*(int*)aether_slice_at_w(bomb, (int64_t)(3), sizeof(int), "examples/03-std/12-verify.ae", 139)) = 0x31);
#line 140 "examples/03-std/12-verify.ae"
((*(int*)aether_slice_at_w(bomb, (int64_t)(4), sizeof(int), "examples/03-std/12-verify.ae", 140)) = 127);
#line 141 "examples/03-std/12-verify.ae"
        _tuple_int_string _ae_tup5 = verify_npi(bomb);
        int ok3 = _ae_tup5._0;
        { const char* _ae_tmp_old = reason3; reason3 = _ae_tup5._1; aether_heap_str_free(_ae_tmp_old); }
#line 142 "examples/03-std/12-verify.ae"
_aether_interp_print("count bomb: refused = %s, because %s\n", (!(ok3)) ? "true" : "false", (const void*)(reason3));
#line 146 "examples/03-std/12-verify.ae"
AetherSlice truncated = aether_slice_alloc((int64_t)(34), sizeof(int), NULL);
        (void)truncated;
        void* _ae_dfc2[1] = { (void*)&truncated }; int _ae_dt2 = aether_slice_journal((const void*)_ae_dfc2, *(AetherSlice*)&truncated, _ae_defer_2);
        (void)_ae_dt2;
#line 147 "examples/03-std/12-verify.ae"
i = 0;
while (i < 34) {
            {
#line 149 "examples/03-std/12-verify.ae"
((*(int*)aether_slice_at_w(truncated, (int64_t)(i), sizeof(int), "examples/03-std/12-verify.ae", 149)) = vals[i]);
#line 150 "examples/03-std/12-verify.ae"
i = (i + 1);
            }
        }
#line 152 "examples/03-std/12-verify.ae"
        _tuple_int_string _ae_tup6 = verify_npi(truncated);
        int ok4 = _ae_tup6._0;
        { const char* _ae_tmp_old = reason4; reason4 = _ae_tup6._1; aether_heap_str_free(_ae_tmp_old); }
#line 153 "examples/03-std/12-verify.ae"
_aether_interp_print("truncated image: refused = %s, because %s\n", (!(ok4)) ? "true" : "false", (const void*)(reason4));
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt2, (const void*)_ae_dfc2);
#line 146 "examples/03-std/12-verify.ae"
aether_slice_release((AetherSlice*)&(truncated));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt1, (const void*)_ae_dfc1);
#line 135 "examples/03-std/12-verify.ae"
aether_slice_release((AetherSlice*)&(bomb));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt0, (const void*)_ae_dfc0);
#line 122 "examples/03-std/12-verify.ae"
aether_slice_release((AetherSlice*)&(tampered));
        }
    }
    /* deferred */ aether_unwind_forget((const void*)&reason4); aether_heap_str_free(reason4); reason4 = NULL;
    /* deferred */ aether_unwind_forget((const void*)&reason3); aether_heap_str_free(reason3); reason3 = NULL;
    /* deferred */ aether_unwind_forget((const void*)&reason2); aether_heap_str_free(reason2); reason2 = NULL;
    /* deferred */ aether_unwind_forget((const void*)&_e); aether_heap_str_free(_e); _e = NULL;
    /* deferred */ aether_unwind_forget((const void*)&reason); aether_heap_str_free(reason); reason = NULL;
    return aether_main_status(0);
}

// Deferred statements a panic runs (#2923)
static void _ae_defer_0(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    AetherSlice tampered; memcpy(&tampered, _ae_c[0], sizeof(tampered));
#line 122 "examples/03-std/12-verify.ae"
aether_slice_release((AetherSlice*)&(tampered));
    memcpy(_ae_c[0], &tampered, sizeof(tampered));
}
static void _ae_defer_1(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    AetherSlice bomb; memcpy(&bomb, _ae_c[0], sizeof(bomb));
#line 135 "examples/03-std/12-verify.ae"
aether_slice_release((AetherSlice*)&(bomb));
    memcpy(_ae_c[0], &bomb, sizeof(bomb));
}
static void _ae_defer_2(const void* _ae_p) {
    void* const* _ae_c = (void* const*)_ae_p; (void)_ae_c;
    AetherSlice truncated; memcpy(&truncated, _ae_c[0], sizeof(truncated));
#line 146 "examples/03-std/12-verify.ae"
aether_slice_release((AetherSlice*)&(truncated));
    memcpy(_ae_c[0], &truncated, sizeof(truncated));
}
