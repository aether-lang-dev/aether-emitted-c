// aether-include: std/string
// aether-entry: main
#if defined(__MINGW32__) && !defined(__USE_MINGW_ANSI_STDIO)
#define __USE_MINGW_ANSI_STDIO 1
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
typedef union { atomic_long _refs; long double _ld; void* _p; long long _ll; } _AeCellHeader;
static inline void* _aether_cell_new(size_t size) {
    _AeCellHeader* h = (_AeCellHeader*)_aether_alloc(sizeof(_AeCellHeader) + size, 1, "out of memory allocating a captured variable");
    atomic_init(&h->_refs, 1);
    return (void*)(h + 1);
}
static inline void* _aether_cell_retain(void* cell) {
    if (cell) atomic_fetch_add_explicit(&((_AeCellHeader*)cell - 1)->_refs, 1, memory_order_relaxed);
    return cell;
}
static inline int _aether_cell_last(_AeCellHeader* h) {
    return atomic_fetch_sub_explicit(&h->_refs, 1, memory_order_acq_rel) == 1;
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
static inline void _aether_closure_env_retain(void* e) { if (e) atomic_fetch_add_explicit(&((_AeEnvHead*)e)->_refs, 1, memory_order_relaxed); }
static inline AETHER_MAYBE_UNUSED void _aether_closure_elems_take(_AeClosure* into, const volatile _AeClosure* src, int n) {
    for (int _k = 0; _k < n; _k++) { into[_k] = src[_k]; _aether_closure_env_retain(into[_k].env); }
}
static inline void _aether_closure_env_release(void* e) { if (e) ((_AeEnvHead*)e)->_dtor(e); }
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
static const char _ae_slit_af63ad4c86019caf_bytes[] = "0";
static const _AeStaticStr _ae_slit_af63ad4c86019caf = { 0xAE57C0DEu, 0x7FFFFFFF, 1, 2, (char*)_ae_slit_af63ad4c86019caf_bytes };
static const char _ae_slit_8b94d91efca6bc76_bytes[] = "empty decimal string";
static const _AeStaticStr _ae_slit_8b94d91efca6bc76 = { 0xAE57C0DEu, 0x7FFFFFFF, 20, 21, (char*)_ae_slit_8b94d91efca6bc76_bytes };
static const char _ae_slit_98cdd83cf9454e49_bytes[] = "decimal string is just a sign";
static const _AeStaticStr _ae_slit_98cdd83cf9454e49 = { 0xAE57C0DEu, 0x7FFFFFFF, 29, 30, (char*)_ae_slit_98cdd83cf9454e49_bytes };
static const char _ae_slit_570a9a9bbd8346fe_bytes[] = "invalid character in decimal string";
static const _AeStaticStr _ae_slit_570a9a9bbd8346fe = { 0xAE57C0DEu, 0x7FFFFFFF, 35, 36, (char*)_ae_slit_570a9a9bbd8346fe_bytes };
static const char _ae_slit_cbf29ce484222325_bytes[] = "";
static const _AeStaticStr _ae_slit_cbf29ce484222325 = { 0xAE57C0DEu, 0x7FFFFFFF, 0, 1, (char*)_ae_slit_cbf29ce484222325_bytes };
static const char _ae_slit_07f89407b4ba0c0a_bytes[] = "12";
static const _AeStaticStr _ae_slit_07f89407b4ba0c0a = { 0xAE57C0DEu, 0x7FFFFFFF, 2, 3, (char*)_ae_slit_07f89407b4ba0c0a_bytes };
static const char _ae_slit_ec75ca32794b12a7_bytes[] = "1234567";
static const _AeStaticStr _ae_slit_ec75ca32794b12a7 = { 0xAE57C0DEu, 0x7FFFFFFF, 7, 8, (char*)_ae_slit_ec75ca32794b12a7_bytes };
static const char _ae_slit_9af1e709d1def473_bytes[] = "600851475143";
static const _AeStaticStr _ae_slit_9af1e709d1def473 = { 0xAE57C0DEu, 0x7FFFFFFF, 12, 13, (char*)_ae_slit_9af1e709d1def473_bytes };
static const char _ae_slit_4894feee80e0f9e7_bytes[] = "1267650600228229401496703205375";
static const _AeStaticStr _ae_slit_4894feee80e0f9e7 = { 0xAE57C0DEu, 0x7FFFFFFF, 31, 32, (char*)_ae_slit_4894feee80e0f9e7_bytes };
static const char _ae_slit_c38ed617ce95df3d_bytes[] = " * ";
static const _AeStaticStr _ae_slit_c38ed617ce95df3d = { 0xAE57C0DEu, 0x7FFFFFFF, 3, 4, (char*)_ae_slit_c38ed617ce95df3d_bytes };
typedef struct bignum_BN bignum_BN;
typedef struct bignum_BN {
    int sign;
    AetherSlice mag;
    int len;
} bignum_BN;
static inline AETHER_MAYBE_UNUSED void _aether_drop_bignum_BN(bignum_BN* s) {
    if (!s) return;
    aether_slice_release((AetherSlice*)&(s->mag));
}
static inline AETHER_MAYBE_UNUSED void bignum_BN_publish(bignum_BN* s) {
    aether_slice_publish(s->mag);
}
static inline AETHER_MAYBE_UNUSED void _aether_heap_free_bignum_BN(bignum_BN* s) {
    if (!s) return;
    _aether_drop_bignum_BN(s);
    free(s);
}
static inline AETHER_MAYBE_UNUSED void _aether_store_bignum_BN(bignum_BN* dst, bignum_BN src) {
    bignum_BN old = *dst;
    *dst = src;
    _aether_drop_bignum_BN(&old);
}
static inline AETHER_MAYBE_UNUSED void _aether_vdrop_bignum_BN(bignum_BN volatile* s) {
    bignum_BN _ae_v = *s; _aether_drop_bignum_BN(&_ae_v); *s = _ae_v;
}
static inline AETHER_MAYBE_UNUSED void _aether_udrop_bignum_BN(const void* p) {
    _aether_vdrop_bignum_BN((bignum_BN volatile*)p);
}
static inline AETHER_MAYBE_UNUSED void _aether_vstore_bignum_BN(bignum_BN volatile* dst, bignum_BN src) {
    bignum_BN _ae_v = *dst; _aether_store_bignum_BN(&_ae_v, src); *dst = _ae_v;
}
static inline AETHER_MAYBE_UNUSED bignum_BN _aether_copy_bignum_BN(bignum_BN src) {
    aether_slice_retain(src.mag);
    return src;
}
static inline AETHER_MAYBE_UNUSED void _aether_dup_each_bignum_BN(bignum_BN* into, bignum_BN const volatile* src, int n) {
    for (int _k = 0; _k < n; _k++) into[_k] = _aether_copy_bignum_BN(src[_k]);
}
static inline AETHER_MAYBE_UNUSED bignum_BN _aether_move_bignum_BN(bignum_BN* s) {
    bignum_BN v = *s;
    (void)aether_slice_take((AetherSlice*)&(s->mag));
    return v;
}
static inline AETHER_MAYBE_UNUSED bignum_BN _aether_volatile_move_bignum_BN(bignum_BN volatile* s) {
    bignum_BN v = *s; bignum_BN w = v; (void)_aether_move_bignum_BN(&w); *s = w; return v;
}
static inline AETHER_MAYBE_UNUSED void _aether_cell_drop_bignum_BN(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _aether_drop_bignum_BN((bignum_BN*)(void*)cell); free(h); }
}

typedef struct { void* _0; int _1; } _tuple_ptr_int;
typedef struct { AetherSlice _0; int _1; } _tuple_AetherSlice_int;
typedef struct { void* _0; void* _1; } _tuple_ptr_ptr;
typedef struct { void* _0; const char* _1; } _tuple_ptr_string;

/* Ownership of composite values (#2921): retain and drop every part. */
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_AetherSlice_int(_tuple_AetherSlice_int* p);
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_AetherSlice_int(_tuple_AetherSlice_int* p);
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_AetherSlice_int(_tuple_AetherSlice_int* p);
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_ptr_string(_tuple_ptr_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_ptr_string(_tuple_ptr_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_ptr_string(_tuple_ptr_string* p);
static inline AETHER_MAYBE_UNUSED void _ae_retain_arr4_str(const char** p);
static inline AETHER_MAYBE_UNUSED void _ae_drop_arr4_str(const char** p);
static inline AETHER_MAYBE_UNUSED void _ae_publish_arr4_str(const char** p);
static inline AETHER_MAYBE_UNUSED void _ae_retain__tuple_AetherSlice_int(_tuple_AetherSlice_int* p) {
    aether_slice_retain(p->_0);
}
static inline AETHER_MAYBE_UNUSED void _ae_drop__tuple_AetherSlice_int(_tuple_AetherSlice_int* p) {
    aether_slice_release((AetherSlice*)&(p->_0));
}
static inline AETHER_MAYBE_UNUSED void _ae_publish__tuple_AetherSlice_int(_tuple_AetherSlice_int* p) {
    aether_slice_publish(p->_0);
}
static AETHER_MAYBE_UNUSED void _ae_drop_unwind__tuple_AetherSlice_int(const void* p) {
    _ae_drop__tuple_AetherSlice_int((_tuple_AetherSlice_int*)(void*)p);
}
static AETHER_MAYBE_UNUSED void _ae_cell_release__tuple_AetherSlice_int(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _ae_drop__tuple_AetherSlice_int((_tuple_AetherSlice_int*)(void*)cell); free(h); }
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
static inline AETHER_MAYBE_UNUSED void _ae_retain_arr4_str(const char** p) {
  for (int _i = 0; _i < 4; _i++) {
    p[_i] = aether_uniform_heap_str(p[_i], 0);
  }
}
static inline AETHER_MAYBE_UNUSED void _ae_drop_arr4_str(const char** p) {
  for (int _i = 0; _i < 4; _i++) {
    aether_heap_str_free(p[_i]); p[_i] = (const char*)0;
  }
}
static inline AETHER_MAYBE_UNUSED void _ae_publish_arr4_str(const char** p) {
  for (int _i = 0; _i < 4; _i++) {
    aether_string_publish(p[_i]);
  }
}
static AETHER_MAYBE_UNUSED void _ae_drop_unwind_arr4_str(const void* p) {
    _ae_drop_arr4_str((const char**)(void*)p);
}
static AETHER_MAYBE_UNUSED void _ae_cell_release_arr4_str(const void* cell) {
    if (!cell) return;
    _AeCellHeader* h = (_AeCellHeader*)cell - 1;
    if (_aether_cell_last(h)) { _ae_drop_arr4_str((const char**)(void*)cell); free(h); }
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
// Forward declarations
AetherSlice decompose(void*);
static inline AETHER_MAYBE_UNUSED bignum_BN* bignum_bn_alloc(int, AetherSlice, int);
static inline AETHER_MAYBE_UNUSED bignum_BN* bignum_bn_zero(void);
static inline AETHER_MAYBE_UNUSED int64_t bignum_limb(AetherSlice, int);
static AETHER_MAYBE_UNUSED bignum_BN* bignum_bn_from_mag_checked(int, AetherSlice, int);
static AETHER_MAYBE_UNUSED AetherSlice bignum_mag_clone(AetherSlice, int);
static inline AETHER_MAYBE_UNUSED void* bignum_from_int(int64_t);
static inline AETHER_MAYBE_UNUSED int bignum_is_zero(void*);
static AETHER_MAYBE_UNUSED int bignum_compare_mag(AetherSlice, int, AetherSlice, int);
static inline AETHER_MAYBE_UNUSED int bignum_compare(void*, void*);
static AETHER_MAYBE_UNUSED _tuple_AetherSlice_int bignum_mag_add(AetherSlice, int, AetherSlice, int);
static AETHER_MAYBE_UNUSED _tuple_AetherSlice_int bignum_mag_sub(AetherSlice, int, AetherSlice, int);
static inline AETHER_MAYBE_UNUSED void* bignum_add(void*, void*);
static inline AETHER_MAYBE_UNUSED void* bignum_negate(void*);
static inline AETHER_MAYBE_UNUSED void* bignum_clone(void*);
static AETHER_MAYBE_UNUSED void bignum_mag_multiply(AetherSlice, int, AetherSlice, int, AetherSlice, int);
static inline AETHER_MAYBE_UNUSED int bignum_karatsuba_threshold(void);
static AETHER_MAYBE_UNUSED AetherSlice bignum_le_from_mag(AetherSlice, int);
static AETHER_MAYBE_UNUSED AetherSlice bignum_mag_from_le(AetherSlice, int);
static inline AETHER_MAYBE_UNUSED int64_t bignum_le_limb(AetherSlice, int, int);
static AETHER_MAYBE_UNUSED AetherSlice bignum_le_schoolbook(AetherSlice, int, AetherSlice, int);
static AETHER_MAYBE_UNUSED int64_t bignum_le_add_into(AetherSlice, int, AetherSlice, int, int);
static AETHER_MAYBE_UNUSED AetherSlice bignum_le_karatsuba(AetherSlice, int, AetherSlice, int);
static inline AETHER_MAYBE_UNUSED AetherSlice bignum_le_mul_maybe_zero(AetherSlice, int, AetherSlice, int);
static AETHER_MAYBE_UNUSED void bignum_le_sub_into(AetherSlice, int, AetherSlice, int);
static inline AETHER_MAYBE_UNUSED void* bignum_multiply(void*, void*);
static inline AETHER_MAYBE_UNUSED int64_t bignum_ul(AetherSlice, int);
static inline AETHER_MAYBE_UNUSED int bignum_qhat_too_big(int64_t, int64_t, int64_t, int64_t);
static inline AETHER_MAYBE_UNUSED int64_t bignum_join(int64_t, int64_t);
static AETHER_MAYBE_UNUSED _tuple_ptr_ptr bignum_mag_divmod_bn(AetherSlice, int, AetherSlice, int);
static inline AETHER_MAYBE_UNUSED void* bignum_divide(void*, void*);
static inline AETHER_MAYBE_UNUSED void* bignum_remainder(void*, void*);
static inline AETHER_MAYBE_UNUSED void bignum_free(void*);
static AETHER_MAYBE_UNUSED int64_t bignum_mag_divmod_small(AetherSlice, int, int64_t);
static AETHER_MAYBE_UNUSED int bignum_mag_is_zero(AetherSlice, int);
static AETHER_MAYBE_UNUSED const char* bignum_to_decimal(void*);
static AETHER_MAYBE_UNUSED void bignum_append_dec_padded(void*, int64_t);
static AETHER_MAYBE_UNUSED void bignum_append_dec_nolead(void*, int64_t);
static AETHER_MAYBE_UNUSED _tuple_ptr_string bignum_from_decimal(const char*);
static inline AETHER_MAYBE_UNUSED const char* ae_string_join(StringSeq*, const char*);
static AETHER_MAYBE_UNUSED StringSeq* string_seq_from_strings(AetherSlice);
static inline AETHER_MAYBE_UNUSED int64_t bits_lsr64(int64_t, int);
static inline AETHER_MAYBE_UNUSED int bits_clz32(int);
static inline AETHER_MAYBE_UNUSED int64_t bits_udiv64(int64_t, int64_t);
static inline AETHER_MAYBE_UNUSED int64_t bits_urem64(int64_t, int64_t);
static inline AETHER_MAYBE_UNUSED int bits_ucmp64(int64_t, int64_t);
static inline AETHER_MAYBE_UNUSED int64_t bits_wrapping_mul64(int64_t, int64_t);
static inline AETHER_MAYBE_UNUSED void* strbuilder_new(int);
static inline AETHER_MAYBE_UNUSED int strbuilder_append_byte(void*, int);
static inline AETHER_MAYBE_UNUSED const char* strbuilder_finish(void*);

// Extern C function: calloc (libc-provided, declaration skipped)
// Extern C function: free (libc-provided, declaration skipped)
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

// Extern C function: aether_strbuilder_new
void* aether_strbuilder_new(int);

// Extern C function: aether_strbuilder_append
int aether_strbuilder_append(void*, const char*);

// Extern C function: aether_strbuilder_append_string_n
int aether_strbuilder_append_string_n(void*, const char*, int);

// Extern C function: aether_strbuilder_append_bytes
int aether_strbuilder_append_bytes(void*, void*, int);

// Extern C function: aether_strbuilder_append_byte
int aether_strbuilder_append_byte(void*, int);

// Extern C function: aether_strbuilder_append_int
int aether_strbuilder_append_int(void*, int);

// Extern C function: aether_strbuilder_append_long
int aether_strbuilder_append_long(void*, int64_t);

// Extern C function: aether_strbuilder_append_hex
int aether_strbuilder_append_hex(void*, int64_t, int);

// Extern C function: aether_strbuilder_append_codepoint
int aether_strbuilder_append_codepoint(void*, int);

// Extern C function: aether_strbuilder_length
int aether_strbuilder_length(void*);

// Extern C function: aether_strbuilder_capacity
int aether_strbuilder_capacity(void*);

// Extern C function: aether_strbuilder_reserve
int aether_strbuilder_reserve(void*, int);

// Extern C function: aether_strbuilder_truncate
int aether_strbuilder_truncate(void*, int);

// Extern C function: aether_strbuilder_clear
int aether_strbuilder_clear(void*);

// Extern C function: aether_strbuilder_finish
const char* aether_strbuilder_finish(void*);

// Extern C function: aether_strbuilder_finish_with_length
_tuple_ptr_int aether_strbuilder_finish_with_length(void*);

// Extern C function: aether_strbuilder_free
void aether_strbuilder_free(void*);

// Extern C function: aether_strbuilder_append_format
int aether_strbuilder_append_format(void*, const char*, ...);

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

// Extern C function: free (libc-provided, declaration skipped)
// Extern C function: aether_string_length_inline (@c_import, header owns the prototype)
// Extern C function: aether_string_char_at_inline (@c_import, header owns the prototype)
// Extern C function: string_seq_cons_adopt
StringSeq* string_seq_cons_adopt(const char*, StringSeq*);

// Extern C function: aether_strbuilder_append_format
int aether_strbuilder_append_format(void*, const char*, ...);


static void _ae_defer_0(const void* _p);
static void _ae_defer_1(const void* _p);
static void _ae_defer_2(const void* _p);
static void _ae_defer_3(const void* _p);
static void _ae_defer_4(const void* _p);
static void _ae_defer_5(const void* _p);
static void _ae_defer_6(const void* _p);
static void _ae_defer_7(const void* _p);
static void _ae_defer_8(const void* _p);
static void _ae_defer_9(const void* _p);
static void _ae_defer_10(const void* _p);
static void _ae_defer_11(const void* _p);
static void _ae_defer_12(const void* _p);
static void _ae_defer_13(const void* _p);
static void _ae_defer_14(const void* _p);
static void _ae_defer_15(const void* _p);
static void _ae_defer_16(const void* _p);
static void _ae_defer_17(const void* _p);
static void _ae_defer_18(const void* _p);
static void _ae_defer_19(const void* _p);
static void _ae_defer_20(const void* _p);
static void _ae_defer_21(const void* _p);
static void _ae_defer_22(const void* _p);
static void _ae_defer_23(const void* _p);
static void _ae_defer_24(const void* _p);
static void _ae_defer_25(const void* _p);
static void _ae_defer_26(const void* _p);
static void _ae_defer_27(const void* _p);
static void _ae_defer_28(const void* _p);
static void _ae_defer_29(const void* _p);
static void _ae_defer_30(const void* _p);
static void _ae_defer_31(const void* _p);
static void _ae_defer_32(const void* _p);
static void _ae_defer_33(const void* _p);
static void _ae_defer_34(const void* _p);
static void _ae_defer_35(const void* _p);
static void _ae_defer_36(const void* _p);
static void _ae_defer_37(const void* _p);
static void _ae_defer_38(const void* _p);
static void _ae_defer_39(const void* _p);
static void _ae_defer_40(const void* _p);
static void _ae_defer_41(const void* _p);
static void _ae_defer_42(const void* _p);
static void _ae_defer_43(const void* _p);
static void _ae_defer_44(const void* _p);
static void _ae_defer_45(const void* _p);
static void _ae_defer_46(const void* _p);
static void _ae_defer_47(const void* _p);
static void _ae_defer_48(const void* _p);
static void _ae_defer_49(const void* _p);
static void _ae_defer_50(const void* _p);
static void _ae_defer_51(const void* _p);
static void _ae_defer_52(const void* _p);
static void _ae_defer_53(const void* _p);
static void _ae_defer_54(const void* _p);
static void _ae_defer_55(const void* _p);
static void _ae_owned_drop_bignum_free(void* _p);
// Import: std.bignum
// Import: std.string
#line 18 "examples/08-rosetta/25-prime-decomposition.ae"
AetherSlice decompose(void* n) {
    void* rest = NULL;
    int _aeo_rest = aether_unwind_track_owned_place((const void*)&rest, _ae_owned_drop_bignum_free);
    void* d = NULL;
    int _aeo_d = aether_unwind_track_owned_place((const void*)&d, _ae_owned_drop_bignum_free);
    void* one = NULL;
    int _aeo_one = aether_unwind_track_owned_place((const void*)&one, _ae_owned_drop_bignum_free);
    void* square = NULL;
    int _aeo_square = aether_unwind_track_owned_place((const void*)&square, _ae_owned_drop_bignum_free);
    void* r = NULL;
    int _aeo_r = aether_unwind_track_owned_place((const void*)&r, _ae_owned_drop_bignum_free);
#line 19 "examples/08-rosetta/25-prime-decomposition.ae"
AetherSlice factors = aether_slice_make((void*)0, 0);
    (void)factors;
    void* _ae_dfc0[1] = { (void*)&factors }; int _ae_dt0 = aether_unwind_track((const void*)_ae_dfc0, _ae_defer_0);
    (void)_ae_dt0;
#line 20 "examples/08-rosetta/25-prime-decomposition.ae"
    { void* _ae_on = (void*)(((void*)(bignum_clone(n)))); void* _ae_oo = rest; rest = _ae_on; if (_ae_oo) bignum_free(_ae_oo); }
#line 21 "examples/08-rosetta/25-prime-decomposition.ae"
    { void* _ae_on = (void*)(((void*)(bignum_from_int(2)))); void* _ae_oo = d; d = _ae_on; if (_ae_oo) bignum_free(_ae_oo); }
#line 22 "examples/08-rosetta/25-prime-decomposition.ae"
    { void* _ae_on = (void*)(((void*)(bignum_from_int(1)))); void* _ae_oo = one; one = _ae_on; if (_ae_oo) bignum_free(_ae_oo); }
const char* _ae_puv0; AetherSlice* _ae_pup1; while (true) {
        {
#line 24 "examples/08-rosetta/25-prime-decomposition.ae"
            { void* _ae_on = (void*)(((void*)(bignum_multiply(d, d)))); void* _ae_oo = square; square = _ae_on; if (_ae_oo) bignum_free(_ae_oo); }
#line 25 "examples/08-rosetta/25-prime-decomposition.ae"
if (bignum_compare(square, rest) > 0) {
                {
#line 26 "examples/08-rosetta/25-prime-decomposition.ae"
                    break;
                }
            }
#line 28 "examples/08-rosetta/25-prime-decomposition.ae"
            { void* _ae_on = (void*)(((void*)(bignum_remainder(rest, d)))); void* _ae_oo = r; r = _ae_on; if (_ae_oo) bignum_free(_ae_oo); }
#line 29 "examples/08-rosetta/25-prime-decomposition.ae"
if (bignum_is_zero(r) == 1) {
                {
#line 30 "examples/08-rosetta/25-prime-decomposition.ae"
(_ae_puv0 = (const char*)(bignum_to_decimal(d)), _ae_pup1 = (AetherSlice*)&(factors), *_ae_pup1 = aether_slice_grow1(*_ae_pup1, sizeof(const char*), &_ae_sops_str, 0, "examples/08-rosetta/25-prime-decomposition.ae", 30), ((const char**)_ae_pup1->ptr)[_ae_pup1->len - 1] = _ae_puv0, aether_string_publish(((const char**)_ae_pup1->ptr)[_ae_pup1->len - 1]));
#line 31 "examples/08-rosetta/25-prime-decomposition.ae"
                    { void* _ae_on = (void*)(((void*)(bignum_divide(rest, d)))); void* _ae_oo = rest; rest = _ae_on; if (_ae_oo) bignum_free(_ae_oo); }
                }
#line 32 "examples/08-rosetta/25-prime-decomposition.ae"
            } else {
                {
#line 33 "examples/08-rosetta/25-prime-decomposition.ae"
                    { void* _ae_on = (void*)(((void*)(bignum_add(d, one)))); void* _ae_oo = d; d = _ae_on; if (_ae_oo) bignum_free(_ae_oo); }
                }
            }
        }
    }
const char* _ae_puv2; AetherSlice* _ae_pup3; 
#line 36 "examples/08-rosetta/25-prime-decomposition.ae"
if (bignum_compare(rest, one) > 0) {
        {
#line 37 "examples/08-rosetta/25-prime-decomposition.ae"
(_ae_puv2 = (const char*)(bignum_to_decimal(rest)), _ae_pup3 = (AetherSlice*)&(factors), *_ae_pup3 = aether_slice_grow1(*_ae_pup3, sizeof(const char*), &_ae_sops_str, 0, "examples/08-rosetta/25-prime-decomposition.ae", 37), ((const char**)_ae_pup3->ptr)[_ae_pup3->len - 1] = _ae_puv2, aether_string_publish(((const char**)_ae_pup3->ptr)[_ae_pup3->len - 1]));
        }
    }
#line 39 "examples/08-rosetta/25-prime-decomposition.ae"
    {
        AetherSlice _builder_ret = aether_slice_take((AetherSlice*)&(factors));
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt0, (const void*)_ae_dfc0);
#line 19 "examples/08-rosetta/25-prime-decomposition.ae"
aether_slice_release((AetherSlice*)&(factors));
        }
        /* deferred */ if (_aeo_r) aether_unwind_forget((const void*)&r); if (r) { bignum_free((void*)r); r = NULL; }
        /* deferred */ if (_aeo_square) aether_unwind_forget((const void*)&square); if (square) { bignum_free((void*)square); square = NULL; }
        /* deferred */ if (_aeo_one) aether_unwind_forget((const void*)&one); if (one) { bignum_free((void*)one); one = NULL; }
        /* deferred */ if (_aeo_d) aether_unwind_forget((const void*)&d); if (d) { bignum_free((void*)d); d = NULL; }
        /* deferred */ if (_aeo_rest) aether_unwind_forget((const void*)&rest); if (rest) { bignum_free((void*)rest); rest = NULL; }
        return _builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt0, (const void*)_ae_dfc0);
aether_slice_release((AetherSlice*)&(factors));
    }
    /* deferred */ if (_aeo_r) aether_unwind_forget((const void*)&r); if (r) { bignum_free((void*)r); r = NULL; }
    /* deferred */ if (_aeo_square) aether_unwind_forget((const void*)&square); if (square) { bignum_free((void*)square); square = NULL; }
    /* deferred */ if (_aeo_one) aether_unwind_forget((const void*)&one); if (one) { bignum_free((void*)one); one = NULL; }
    /* deferred */ if (_aeo_d) aether_unwind_forget((const void*)&d); if (d) { bignum_free((void*)d); d = NULL; }
    /* deferred */ if (_aeo_rest) aether_unwind_forget((const void*)&rest); if (rest) { bignum_free((void*)rest); rest = NULL; }
}

// Import: std.bits
// Import: std.strbuilder
// Import: std.bytes
#line 79 "std/bignum/module.ae"
static inline AETHER_MAYBE_UNUSED bignum_BN* bignum_bn_alloc(int s, AetherSlice mag, int len) {
    void* _ae_dfc1[1] = { (void*)&mag }; int _ae_dt1 = aether_slice_journal((const void*)_ae_dfc1, *(AetherSlice*)&mag, _ae_defer_1);
    (void)_ae_dt1;
#line 80 "std/bignum/module.ae"
bignum_BN* n = ((bignum_BN*)(calloc(1, ((int)sizeof(struct bignum_BN)))));
#line 81 "std/bignum/module.ae"
(n->sign = s);
#line 82 "std/bignum/module.ae"
(n->mag = aether_slice_set_shared((AetherSlice*)&(n->mag), aether_slice_take((AetherSlice*)&(mag))));
#line 83 "std/bignum/module.ae"
(n->len = len);
#line 84 "std/bignum/module.ae"
    {
        bignum_BN* _builder_ret = n;
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt1, (const void*)_ae_dfc1);
aether_slice_release((AetherSlice*)&(mag));
        }
        return _builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt1, (const void*)_ae_dfc1);
aether_slice_release((AetherSlice*)&(mag));
    }
}

#line 88 "std/bignum/module.ae"
static inline AETHER_MAYBE_UNUSED bignum_BN* bignum_bn_zero(void) {
#line 89 "std/bignum/module.ae"
    {
        bignum_BN* _builder_ret = bignum_bn_alloc(0, aether_slice_make((void*)0, 0), 0);
        return _builder_ret;
    }
}

#line 93 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED int64_t bignum_limb__aether_view(AetherSlice mag, int i) {
#line 94 "std/bignum/module.ae"
    {
        int64_t _builder_ret = ((int64_t)(*(int*)aether_slice_view_at(mag, (int64_t)(i), sizeof(int))) & 0xFFFFFFFF);
        return _builder_ret;
    }
}

#line 93 "std/bignum/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t bignum_limb(AetherSlice mag, int i) {
    if (mag.len == AETHER_SLICE_UNBOUNDED) return bignum_limb__aether_view(mag, i);
#line 94 "std/bignum/module.ae"
    {
        int64_t _builder_ret = ((int64_t)(*(int*)aether_slice_at(mag, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 94)) & 0xFFFFFFFF);
        return _builder_ret;
    }
}

#line 102 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED bignum_BN* bignum_bn_from_mag_checked__aether_view(int signum, AetherSlice mag, int len) {
    void* _ae_dfc2[1] = { (void*)&mag }; int _ae_dt2 = aether_slice_journal((const void*)_ae_dfc2, *(AetherSlice*)&mag, _ae_defer_2);
    (void)_ae_dt2;
#line 103 "std/bignum/module.ae"
int i = 0;
while (i < len) {
        {
#line 105 "std/bignum/module.ae"
if (((int64_t)(*(int*)aether_slice_view_at(mag, (int64_t)(i), sizeof(int))) & 0xFFFFFFFF) != 0) {
                {
#line 106 "std/bignum/module.ae"
                    break;
                }
            }
#line 108 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 110 "std/bignum/module.ae"
if (i == len) {
        {
#line 112 "std/bignum/module.ae"
aether_slice_free(aether_slice_take((AetherSlice*)&(mag)), "std/bignum/module.ae", 112);
#line 113 "std/bignum/module.ae"
            {
                bignum_BN* _builder_ret = bignum_bn_zero();
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt2, (const void*)_ae_dfc2);
aether_slice_release((AetherSlice*)&(mag));
                }
                return _builder_ret;
            }
        }
    }
#line 115 "std/bignum/module.ae"
if (i == 0) {
        {
#line 117 "std/bignum/module.ae"
            {
                bignum_BN* _builder_ret = bignum_bn_alloc(signum, aether_slice_take((AetherSlice*)&(mag)), len);
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt2, (const void*)_ae_dfc2);
aether_slice_release((AetherSlice*)&(mag));
                }
                return _builder_ret;
            }
        }
    }
#line 120 "std/bignum/module.ae"
int newlen = (len - i);
#line 121 "std/bignum/module.ae"
AetherSlice nm = aether_slice_alloc((int64_t)(newlen), sizeof(int), NULL);
    (void)nm;
    void* _ae_dfc3[1] = { (void*)&nm }; int _ae_dt3 = aether_slice_journal((const void*)_ae_dfc3, *(AetherSlice*)&nm, _ae_defer_3);
    (void)_ae_dt3;
#line 122 "std/bignum/module.ae"
int j = 0;
while (j < newlen) {
        {
#line 124 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(nm, (int64_t)(j), sizeof(int), "std/bignum/module.ae", 124)) = (*(int*)aether_slice_view_at(mag, (int64_t)((i + j)), sizeof(int))));
#line 125 "std/bignum/module.ae"
j = (j + 1);
        }
    }
#line 127 "std/bignum/module.ae"
aether_slice_free(aether_slice_take((AetherSlice*)&(mag)), "std/bignum/module.ae", 127);
#line 128 "std/bignum/module.ae"
    {
        bignum_BN* _builder_ret = bignum_bn_alloc(signum, aether_slice_take((AetherSlice*)&(nm)), newlen);
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt3, (const void*)_ae_dfc3);
#line 121 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(nm));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt2, (const void*)_ae_dfc2);
aether_slice_release((AetherSlice*)&(mag));
        }
        return _builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt3, (const void*)_ae_dfc3);
aether_slice_release((AetherSlice*)&(nm));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt2, (const void*)_ae_dfc2);
aether_slice_release((AetherSlice*)&(mag));
    }
}

#line 102 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED bignum_BN* bignum_bn_from_mag_checked(int signum, AetherSlice mag, int len) {
    if (mag.len == AETHER_SLICE_UNBOUNDED) return bignum_bn_from_mag_checked__aether_view(signum, mag, len);
    void* _ae_dfc4[1] = { (void*)&mag }; int _ae_dt4 = aether_slice_journal((const void*)_ae_dfc4, *(AetherSlice*)&mag, _ae_defer_4);
    (void)_ae_dt4;
#line 103 "std/bignum/module.ae"
int i = 0;
while (i < len) {
        {
#line 105 "std/bignum/module.ae"
if (((int64_t)(*(int*)aether_slice_at(mag, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 105)) & 0xFFFFFFFF) != 0) {
                {
#line 106 "std/bignum/module.ae"
                    break;
                }
            }
#line 108 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 110 "std/bignum/module.ae"
if (i == len) {
        {
#line 112 "std/bignum/module.ae"
aether_slice_free(aether_slice_take((AetherSlice*)&(mag)), "std/bignum/module.ae", 112);
#line 113 "std/bignum/module.ae"
            {
                bignum_BN* _builder_ret = bignum_bn_zero();
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt4, (const void*)_ae_dfc4);
aether_slice_release((AetherSlice*)&(mag));
                }
                return _builder_ret;
            }
        }
    }
#line 115 "std/bignum/module.ae"
if (i == 0) {
        {
#line 117 "std/bignum/module.ae"
            {
                bignum_BN* _builder_ret = bignum_bn_alloc(signum, aether_slice_take((AetherSlice*)&(mag)), len);
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt4, (const void*)_ae_dfc4);
aether_slice_release((AetherSlice*)&(mag));
                }
                return _builder_ret;
            }
        }
    }
#line 120 "std/bignum/module.ae"
int newlen = (len - i);
#line 121 "std/bignum/module.ae"
AetherSlice nm = aether_slice_alloc((int64_t)(newlen), sizeof(int), NULL);
    (void)nm;
    void* _ae_dfc5[1] = { (void*)&nm }; int _ae_dt5 = aether_slice_journal((const void*)_ae_dfc5, *(AetherSlice*)&nm, _ae_defer_5);
    (void)_ae_dt5;
#line 122 "std/bignum/module.ae"
int j = 0;
while (j < newlen) {
        {
#line 124 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(nm, (int64_t)(j), sizeof(int), "std/bignum/module.ae", 124)) = (*(int*)aether_slice_at(mag, (int64_t)((i + j)), sizeof(int), "std/bignum/module.ae", 124)));
#line 125 "std/bignum/module.ae"
j = (j + 1);
        }
    }
#line 127 "std/bignum/module.ae"
aether_slice_free(aether_slice_take((AetherSlice*)&(mag)), "std/bignum/module.ae", 127);
#line 128 "std/bignum/module.ae"
    {
        bignum_BN* _builder_ret = bignum_bn_alloc(signum, aether_slice_take((AetherSlice*)&(nm)), newlen);
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt5, (const void*)_ae_dfc5);
#line 121 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(nm));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt4, (const void*)_ae_dfc4);
aether_slice_release((AetherSlice*)&(mag));
        }
        return _builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt5, (const void*)_ae_dfc5);
aether_slice_release((AetherSlice*)&(nm));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt4, (const void*)_ae_dfc4);
aether_slice_release((AetherSlice*)&(mag));
    }
}

#line 132 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED AetherSlice bignum_mag_clone__aether_view(AetherSlice mag, int len) {
#line 133 "std/bignum/module.ae"
AetherSlice nm = aether_slice_alloc((int64_t)(len), sizeof(int), NULL);
    (void)nm;
    void* _ae_dfc6[1] = { (void*)&nm }; int _ae_dt6 = aether_slice_journal((const void*)_ae_dfc6, *(AetherSlice*)&nm, _ae_defer_6);
    (void)_ae_dt6;
#line 134 "std/bignum/module.ae"
int i = 0;
while (i < len) {
        {
#line 136 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(nm, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 136)) = (*(int*)aether_slice_view_at(mag, (int64_t)(i), sizeof(int))));
#line 137 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 139 "std/bignum/module.ae"
    {
        AetherSlice _builder_ret = aether_slice_take((AetherSlice*)&(nm));
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt6, (const void*)_ae_dfc6);
#line 133 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(nm));
        }
        return _builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt6, (const void*)_ae_dfc6);
aether_slice_release((AetherSlice*)&(nm));
    }
}

#line 132 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED AetherSlice bignum_mag_clone(AetherSlice mag, int len) {
    if (mag.len == AETHER_SLICE_UNBOUNDED) return bignum_mag_clone__aether_view(mag, len);
#line 133 "std/bignum/module.ae"
AetherSlice nm = aether_slice_alloc((int64_t)(len), sizeof(int), NULL);
    (void)nm;
    void* _ae_dfc7[1] = { (void*)&nm }; int _ae_dt7 = aether_slice_journal((const void*)_ae_dfc7, *(AetherSlice*)&nm, _ae_defer_7);
    (void)_ae_dt7;
#line 134 "std/bignum/module.ae"
int i = 0;
while (i < len) {
        {
#line 136 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(nm, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 136)) = (*(int*)aether_slice_at(mag, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 136)));
#line 137 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 139 "std/bignum/module.ae"
    {
        AetherSlice _builder_ret = aether_slice_take((AetherSlice*)&(nm));
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt7, (const void*)_ae_dfc7);
#line 133 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(nm));
        }
        return _builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt7, (const void*)_ae_dfc7);
aether_slice_release((AetherSlice*)&(nm));
    }
}

#line 327 "std/bignum/module.ae"
static inline AETHER_MAYBE_UNUSED void* bignum_from_int(int64_t v) {
#line 328 "std/bignum/module.ae"
if (v == 0) {
        {
#line 329 "std/bignum/module.ae"
            {
                void* _builder_ret = bignum_bn_zero();
                return _builder_ret;
            }
        }
    }
#line 331 "std/bignum/module.ae"
int s = 1;
#line 334 "std/bignum/module.ae"
int64_t umag = v;
#line 335 "std/bignum/module.ae"
if (v < 0) {
        {
#line 336 "std/bignum/module.ae"
s = (-(1));
#line 339 "std/bignum/module.ae"
umag = ((~(v)) + (int64_t)1);
        }
    }
#line 341 "std/bignum/module.ae"
int64_t hi = (bits_lsr64(umag, 32) & 0xFFFFFFFF);
#line 342 "std/bignum/module.ae"
int64_t lo = (umag & 0xFFFFFFFF);
#line 343 "std/bignum/module.ae"
if (hi != 0) {
        {
#line 344 "std/bignum/module.ae"
AetherSlice mag = aether_slice_alloc((int64_t)(2), sizeof(int), NULL);
            (void)mag;
            void* _ae_dfc8[1] = { (void*)&mag }; int _ae_dt8 = aether_unwind_track((const void*)_ae_dfc8, _ae_defer_8);
            (void)_ae_dt8;
#line 345 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(mag, (int64_t)(0), sizeof(int), "std/bignum/module.ae", 345)) = (hi & 0xFFFFFFFF));
#line 346 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(mag, (int64_t)(1), sizeof(int), "std/bignum/module.ae", 346)) = (lo & 0xFFFFFFFF));
#line 347 "std/bignum/module.ae"
            {
                void* _builder_ret = bignum_bn_alloc(s, aether_slice_take((AetherSlice*)&(mag)), 2);
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt8, (const void*)_ae_dfc8);
#line 344 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(mag));
                }
                return _builder_ret;
            }
            /* deferred */ {
                aether_unwind_forget_tok(_ae_dt8, (const void*)_ae_dfc8);
aether_slice_release((AetherSlice*)&(mag));
            }
        }
    }
#line 349 "std/bignum/module.ae"
AetherSlice mag = aether_slice_alloc((int64_t)(1), sizeof(int), NULL);
    (void)mag;
    void* _ae_dfc9[1] = { (void*)&mag }; int _ae_dt9 = aether_unwind_track((const void*)_ae_dfc9, _ae_defer_9);
    (void)_ae_dt9;
#line 350 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(mag, (int64_t)(0), sizeof(int), "std/bignum/module.ae", 350)) = (lo & 0xFFFFFFFF));
#line 351 "std/bignum/module.ae"
    {
        void* _builder_ret = bignum_bn_alloc(s, aether_slice_take((AetherSlice*)&(mag)), 1);
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt9, (const void*)_ae_dfc9);
#line 349 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(mag));
        }
        return _builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt9, (const void*)_ae_dfc9);
aether_slice_release((AetherSlice*)&(mag));
    }
}

#line 356 "std/bignum/module.ae"
static inline AETHER_MAYBE_UNUSED int bignum_is_zero(void* n) {
#line 357 "std/bignum/module.ae"
bignum_BN* bn = ((bignum_BN*)(n));
#line 358 "std/bignum/module.ae"
if (bn->sign == 0) {
        {
#line 359 "std/bignum/module.ae"
            {
                int _builder_ret = 1;
                return _builder_ret;
            }
        }
    }
#line 361 "std/bignum/module.ae"
    {
        int _builder_ret = 0;
        return _builder_ret;
    }
}

#line 452 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED int bignum_compare_mag(AetherSlice x, int xlen, AetherSlice y, int ylen) {
#line 453 "std/bignum/module.ae"
if (xlen != ylen) {
        {
#line 454 "std/bignum/module.ae"
if (xlen < ylen) {
                {
#line 455 "std/bignum/module.ae"
                    {
                        int _builder_ret = (-(1));
                        return _builder_ret;
                    }
                }
            }
#line 457 "std/bignum/module.ae"
            {
                int _builder_ret = 1;
                return _builder_ret;
            }
        }
    }
#line 459 "std/bignum/module.ae"
int i = 0;
    int64_t v1 = 0;
    int64_t v2 = 0;
while (i < xlen) {
        {
#line 461 "std/bignum/module.ae"
v1 = bignum_limb(x, i);
#line 462 "std/bignum/module.ae"
v2 = bignum_limb(y, i);
#line 463 "std/bignum/module.ae"
if (v1 != v2) {
                {
#line 464 "std/bignum/module.ae"
if (v1 < v2) {
                        {
#line 465 "std/bignum/module.ae"
                            {
                                int _builder_ret = (-(1));
                                return _builder_ret;
                            }
                        }
                    }
#line 467 "std/bignum/module.ae"
                    {
                        int _builder_ret = 1;
                        return _builder_ret;
                    }
                }
            }
#line 469 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 471 "std/bignum/module.ae"
    {
        int _builder_ret = 0;
        return _builder_ret;
    }
}

#line 474 "std/bignum/module.ae"
static inline AETHER_MAYBE_UNUSED int bignum_compare(void* a, void* b) {
#line 475 "std/bignum/module.ae"
bignum_BN* ba = ((bignum_BN*)(a));
#line 476 "std/bignum/module.ae"
bignum_BN* bb = ((bignum_BN*)(b));
#line 477 "std/bignum/module.ae"
if (ba->sign < bb->sign) {
        {
#line 478 "std/bignum/module.ae"
            {
                int _builder_ret = (-(1));
                return _builder_ret;
            }
        }
    }
#line 480 "std/bignum/module.ae"
if (ba->sign > bb->sign) {
        {
#line 481 "std/bignum/module.ae"
            {
                int _builder_ret = 1;
                return _builder_ret;
            }
        }
    }
#line 483 "std/bignum/module.ae"
if (ba->sign == 0) {
        {
#line 484 "std/bignum/module.ae"
            {
                int _builder_ret = 0;
                return _builder_ret;
            }
        }
    }
#line 486 "std/bignum/module.ae"
    {
        int _builder_ret = (ba->sign * bignum_compare_mag(ba->mag, ba->len, bb->mag, bb->len));
        return _builder_ret;
    }
}

#line 493 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED _tuple_AetherSlice_int bignum_mag_add(AetherSlice x, int xlen, AetherSlice y, int ylen) {
_tuple_AetherSlice_int _ae_ct4; 
#line 495 "std/bignum/module.ae"
if (xlen < ylen) {
        {
#line 496 "std/bignum/module.ae"
            {
                _tuple_AetherSlice_int _builder_ret = (_ae_ct4 = bignum_mag_add(y, ylen, x, xlen), _ae_ct4);
                return _builder_ret;
            }
        }
    }
#line 498 "std/bignum/module.ae"
AetherSlice res = aether_slice_alloc((int64_t)((xlen + 1)), sizeof(int), NULL);
    (void)res;
    void* _ae_dfc10[1] = { (void*)&res }; int _ae_dt10 = aether_slice_journal((const void*)_ae_dfc10, *(AetherSlice*)&res, _ae_defer_10);
    (void)_ae_dt10;
#line 499 "std/bignum/module.ae"
int64_t m = 0;
#line 500 "std/bignum/module.ae"
int ti = (xlen - 1);
#line 501 "std/bignum/module.ae"
int vi = (ylen - 1);
#line 502 "std/bignum/module.ae"
int ri = xlen;
while (vi >= 0) {
        {
#line 504 "std/bignum/module.ae"
m = (m + bignum_limb(x, ti) + bignum_limb(y, vi));
#line 505 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(res, (int64_t)(ri), sizeof(int), "std/bignum/module.ae", 505)) = (m & 0xFFFFFFFF));
#line 506 "std/bignum/module.ae"
m = bits_lsr64(m, 32);
#line 507 "std/bignum/module.ae"
ti = (ti - 1);
#line 508 "std/bignum/module.ae"
vi = (vi - 1);
#line 509 "std/bignum/module.ae"
ri = (ri - 1);
        }
    }
while (ti >= 0) {
        {
#line 512 "std/bignum/module.ae"
m = (m + bignum_limb(x, ti));
#line 513 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(res, (int64_t)(ri), sizeof(int), "std/bignum/module.ae", 513)) = (m & 0xFFFFFFFF));
#line 514 "std/bignum/module.ae"
m = bits_lsr64(m, 32);
#line 515 "std/bignum/module.ae"
ti = (ti - 1);
#line 516 "std/bignum/module.ae"
ri = (ri - 1);
        }
    }
#line 519 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(res, (int64_t)(0), sizeof(int), "std/bignum/module.ae", 519)) = (m & 0xFFFFFFFF));
#line 520 "std/bignum/module.ae"
    {
        _tuple_AetherSlice_int _builder_ret = (_tuple_AetherSlice_int){aether_slice_take((AetherSlice*)&(res)), (xlen + 1)};
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt10, (const void*)_ae_dfc10);
#line 498 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(res));
        }
        return _builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt10, (const void*)_ae_dfc10);
aether_slice_release((AetherSlice*)&(res));
    }
}

#line 525 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED _tuple_AetherSlice_int bignum_mag_sub(AetherSlice x, int xlen, AetherSlice y, int ylen) {
#line 526 "std/bignum/module.ae"
AetherSlice res = aether_slice_alloc((int64_t)(xlen), sizeof(int), NULL);
    (void)res;
    void* _ae_dfc11[1] = { (void*)&res }; int _ae_dt11 = aether_slice_journal((const void*)_ae_dfc11, *(AetherSlice*)&res, _ae_defer_11);
    (void)_ae_dt11;
#line 527 "std/bignum/module.ae"
int borrow = 0;
#line 528 "std/bignum/module.ae"
int ti = (xlen - 1);
#line 529 "std/bignum/module.ae"
int vi = (ylen - 1);
    int64_t diff = 0;
while (vi >= 0) {
        {
#line 531 "std/bignum/module.ae"
diff = (bignum_limb(x, ti) - bignum_limb(y, vi) + (int64_t)borrow);
#line 532 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(res, (int64_t)(ti), sizeof(int), "std/bignum/module.ae", 532)) = (diff & 0xFFFFFFFF));
#line 534 "std/bignum/module.ae"
if (diff < 0) {
                {
#line 535 "std/bignum/module.ae"
borrow = (-(1));
                }
#line 536 "std/bignum/module.ae"
            } else {
                {
#line 537 "std/bignum/module.ae"
borrow = 0;
                }
            }
#line 539 "std/bignum/module.ae"
ti = (ti - 1);
#line 540 "std/bignum/module.ae"
vi = (vi - 1);
        }
    }
while (ti >= 0) {
        {
#line 543 "std/bignum/module.ae"
diff = (bignum_limb(x, ti) + (int64_t)borrow);
#line 544 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(res, (int64_t)(ti), sizeof(int), "std/bignum/module.ae", 544)) = (diff & 0xFFFFFFFF));
#line 545 "std/bignum/module.ae"
if (diff < 0) {
                {
#line 546 "std/bignum/module.ae"
borrow = (-(1));
                }
#line 547 "std/bignum/module.ae"
            } else {
                {
#line 548 "std/bignum/module.ae"
borrow = 0;
                }
            }
#line 550 "std/bignum/module.ae"
ti = (ti - 1);
        }
    }
#line 552 "std/bignum/module.ae"
    {
        _tuple_AetherSlice_int _builder_ret = (_tuple_AetherSlice_int){aether_slice_take((AetherSlice*)&(res)), xlen};
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt11, (const void*)_ae_dfc11);
#line 526 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(res));
        }
        return _builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt11, (const void*)_ae_dfc11);
aether_slice_release((AetherSlice*)&(res));
    }
}

#line 557 "std/bignum/module.ae"
static inline AETHER_MAYBE_UNUSED void* bignum_add(void* a, void* b) {
#line 558 "std/bignum/module.ae"
bignum_BN* ba = ((bignum_BN*)(a));
#line 559 "std/bignum/module.ae"
bignum_BN* bb = ((bignum_BN*)(b));
#line 560 "std/bignum/module.ae"
if (ba->sign == 0) {
        {
#line 561 "std/bignum/module.ae"
            {
                void* _builder_ret = bignum_clone(b);
                return _builder_ret;
            }
        }
    }
#line 563 "std/bignum/module.ae"
if (bb->sign == 0) {
        {
#line 564 "std/bignum/module.ae"
            {
                void* _builder_ret = bignum_clone(a);
                return _builder_ret;
            }
        }
    }
_AE_C11_ONLY(int _eo0;) 
#line 566 "std/bignum/module.ae"
if (ba->sign == bb->sign) {
        {
#line 567 "std/bignum/module.ae"
            _tuple_AetherSlice_int _tup0 = bignum_mag_add(ba->mag, ba->len, bb->mag, bb->len);
            AetherSlice mag = _tup0._0;
            int len = _tup0._1;
            void* _ae_dfc12[1] = { (void*)&mag }; int _ae_dt12 = aether_unwind_track((const void*)_ae_dfc12, _ae_defer_12);
            (void)_ae_dt12;
#line 568 "std/bignum/module.ae"
            {
                void* _builder_ret = _AE_SEQ_OPEN _AE_SEQ_LET(_eo0) (ba->sign) _AE_SEQ_NEXT bignum_bn_from_mag_checked(_eo0, aether_slice_copy(mag), len) _AE_SEQ_CLOSE;
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt12, (const void*)_ae_dfc12);
#line 567 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(mag));
                }
                return _builder_ret;
            }
            /* deferred */ {
                aether_unwind_forget_tok(_ae_dt12, (const void*)_ae_dfc12);
aether_slice_release((AetherSlice*)&(mag));
            }
        }
    }
#line 571 "std/bignum/module.ae"
int c = bignum_compare_mag(ba->mag, ba->len, bb->mag, bb->len);
#line 572 "std/bignum/module.ae"
if (c == 0) {
        {
#line 573 "std/bignum/module.ae"
            {
                void* _builder_ret = bignum_bn_zero();
                return _builder_ret;
            }
        }
    }
_AE_C11_ONLY(int _eo1;) 
#line 575 "std/bignum/module.ae"
if (c > 0) {
        {
#line 576 "std/bignum/module.ae"
            _tuple_AetherSlice_int _tup1 = bignum_mag_sub(ba->mag, ba->len, bb->mag, bb->len);
            AetherSlice mag = _tup1._0;
            int len = _tup1._1;
            void* _ae_dfc13[1] = { (void*)&mag }; int _ae_dt13 = aether_unwind_track((const void*)_ae_dfc13, _ae_defer_13);
            (void)_ae_dt13;
#line 577 "std/bignum/module.ae"
            {
                void* _builder_ret = _AE_SEQ_OPEN _AE_SEQ_LET(_eo1) (ba->sign) _AE_SEQ_NEXT bignum_bn_from_mag_checked(_eo1, aether_slice_copy(mag), len) _AE_SEQ_CLOSE;
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt13, (const void*)_ae_dfc13);
#line 576 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(mag));
                }
                return _builder_ret;
            }
            /* deferred */ {
                aether_unwind_forget_tok(_ae_dt13, (const void*)_ae_dfc13);
aether_slice_release((AetherSlice*)&(mag));
            }
        }
    }
#line 579 "std/bignum/module.ae"
    _tuple_AetherSlice_int _tup2 = bignum_mag_sub(bb->mag, bb->len, ba->mag, ba->len);
    AetherSlice mag = _tup2._0;
    int len = _tup2._1;
    void* _ae_dfc14[1] = { (void*)&mag }; int _ae_dt14 = aether_unwind_track((const void*)_ae_dfc14, _ae_defer_14);
    (void)_ae_dt14;
_AE_C11_ONLY(int _eo2;) 
#line 580 "std/bignum/module.ae"
    {
        void* _builder_ret = _AE_SEQ_OPEN _AE_SEQ_LET(_eo2) (bb->sign) _AE_SEQ_NEXT bignum_bn_from_mag_checked(_eo2, aether_slice_copy(mag), len) _AE_SEQ_CLOSE;
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt14, (const void*)_ae_dfc14);
#line 579 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(mag));
        }
        return _builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt14, (const void*)_ae_dfc14);
aether_slice_release((AetherSlice*)&(mag));
    }
}

#line 611 "std/bignum/module.ae"
static inline AETHER_MAYBE_UNUSED void* bignum_negate(void* n) {
#line 612 "std/bignum/module.ae"
bignum_BN* bn = ((bignum_BN*)(n));
#line 613 "std/bignum/module.ae"
if (bn->sign == 0) {
        {
#line 614 "std/bignum/module.ae"
            {
                void* _builder_ret = bignum_bn_zero();
                return _builder_ret;
            }
        }
    }
_AE_C11_ONLY(int _eo3;) _AE_C11_ONLY(AetherSlice _eo4;) 
#line 616 "std/bignum/module.ae"
    {
        void* _builder_ret = _AE_SEQ_OPEN _AE_SEQ_LET(_eo3) ((-(bn->sign))) _AE_SEQ_NEXT _AE_SEQ_LET(_eo4) (bignum_mag_clone(bn->mag, bn->len)) _AE_SEQ_NEXT bignum_bn_alloc(_eo3, _eo4, bn->len) _AE_SEQ_CLOSE;
        return _builder_ret;
    }
}

#line 628 "std/bignum/module.ae"
static inline AETHER_MAYBE_UNUSED void* bignum_clone(void* n) {
#line 629 "std/bignum/module.ae"
bignum_BN* bn = ((bignum_BN*)(n));
#line 630 "std/bignum/module.ae"
if (bn->sign == 0) {
        {
#line 631 "std/bignum/module.ae"
            {
                void* _builder_ret = bignum_bn_zero();
                return _builder_ret;
            }
        }
    }
_AE_C11_ONLY(int _eo5;) _AE_C11_ONLY(AetherSlice _eo6;) 
#line 633 "std/bignum/module.ae"
    {
        void* _builder_ret = _AE_SEQ_OPEN _AE_SEQ_LET(_eo5) (bn->sign) _AE_SEQ_NEXT _AE_SEQ_LET(_eo6) (bignum_mag_clone(bn->mag, bn->len)) _AE_SEQ_NEXT bignum_bn_alloc(_eo5, _eo6, bn->len) _AE_SEQ_CLOSE;
        return _builder_ret;
    }
}

#line 641 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED void bignum_mag_multiply__aether_view(AetherSlice x, int xlen, AetherSlice y, int ylen, AetherSlice z, int zlen) {
#line 642 "std/bignum/module.ae"
int i = zlen;
#line 643 "std/bignum/module.ae"
int xbase = (xlen - ylen);
    int64_t a = 0;
    int64_t val = 0;
    int j = 0;
while (i > 0) {
        {
#line 645 "std/bignum/module.ae"
i = (i - 1);
#line 646 "std/bignum/module.ae"
a = bignum_limb(z, i);
#line 647 "std/bignum/module.ae"
val = 0;
#line 648 "std/bignum/module.ae"
if (a != 0) {
                {
#line 649 "std/bignum/module.ae"
j = (ylen - 1);
while (j >= 0) {
                        {
#line 651 "std/bignum/module.ae"
val = (val + (a * bignum_limb(y, j)) + bignum_limb(x, (xbase + j)));
#line 652 "std/bignum/module.ae"
((*(int*)aether_slice_view_at_w(x, (int64_t)((xbase + j)), sizeof(int), "std/bignum/module.ae", 652)) = (val & 0xFFFFFFFF));
#line 653 "std/bignum/module.ae"
val = bits_lsr64(val, 32);
#line 654 "std/bignum/module.ae"
j = (j - 1);
                        }
                    }
                }
            }
#line 657 "std/bignum/module.ae"
xbase = (xbase - 1);
#line 658 "std/bignum/module.ae"
if (xbase >= 0) {
                {
#line 659 "std/bignum/module.ae"
((*(int*)aether_slice_view_at_w(x, (int64_t)(xbase), sizeof(int), "std/bignum/module.ae", 659)) = (val & 0xFFFFFFFF));
                }
            }
        }
    }
}

#line 641 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED void bignum_mag_multiply(AetherSlice x, int xlen, AetherSlice y, int ylen, AetherSlice z, int zlen) {
    if (x.len == AETHER_SLICE_UNBOUNDED) { bignum_mag_multiply__aether_view(x, xlen, y, ylen, z, zlen); return; }
#line 642 "std/bignum/module.ae"
int i = zlen;
#line 643 "std/bignum/module.ae"
int xbase = (xlen - ylen);
    int64_t a = 0;
    int64_t val = 0;
    int j = 0;
while (i > 0) {
        {
#line 645 "std/bignum/module.ae"
i = (i - 1);
#line 646 "std/bignum/module.ae"
a = bignum_limb(z, i);
#line 647 "std/bignum/module.ae"
val = 0;
#line 648 "std/bignum/module.ae"
if (a != 0) {
                {
#line 649 "std/bignum/module.ae"
j = (ylen - 1);
while (j >= 0) {
                        {
#line 651 "std/bignum/module.ae"
val = (val + (a * bignum_limb(y, j)) + bignum_limb(x, (xbase + j)));
#line 652 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(x, (int64_t)((xbase + j)), sizeof(int), "std/bignum/module.ae", 652)) = (val & 0xFFFFFFFF));
#line 653 "std/bignum/module.ae"
val = bits_lsr64(val, 32);
#line 654 "std/bignum/module.ae"
j = (j - 1);
                        }
                    }
                }
            }
#line 657 "std/bignum/module.ae"
xbase = (xbase - 1);
#line 658 "std/bignum/module.ae"
if (xbase >= 0) {
                {
#line 659 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(x, (int64_t)(xbase), sizeof(int), "std/bignum/module.ae", 659)) = (val & 0xFFFFFFFF));
                }
            }
        }
    }
}

#line 679 "std/bignum/module.ae"
static inline AETHER_MAYBE_UNUSED int bignum_karatsuba_threshold(void) {
#line 680 "std/bignum/module.ae"
    {
        int _builder_ret = 40;
        return _builder_ret;
    }
}

#line 685 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED AetherSlice bignum_le_from_mag__aether_view(AetherSlice mag, int len) {
#line 686 "std/bignum/module.ae"
AetherSlice out = aether_slice_alloc((int64_t)(len), sizeof(int), NULL);
    (void)out;
    void* _ae_dfc15[1] = { (void*)&out }; int _ae_dt15 = aether_slice_journal((const void*)_ae_dfc15, *(AetherSlice*)&out, _ae_defer_15);
    (void)_ae_dt15;
#line 687 "std/bignum/module.ae"
int i = 0;
while (i < len) {
        {
#line 689 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(out, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 689)) = (*(int*)aether_slice_view_at(mag, (int64_t)((len - 1 - i)), sizeof(int))));
#line 690 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 692 "std/bignum/module.ae"
    {
        AetherSlice _builder_ret = aether_slice_take((AetherSlice*)&(out));
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt15, (const void*)_ae_dfc15);
#line 686 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(out));
        }
        return _builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt15, (const void*)_ae_dfc15);
aether_slice_release((AetherSlice*)&(out));
    }
}

#line 685 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED AetherSlice bignum_le_from_mag(AetherSlice mag, int len) {
    if (mag.len == AETHER_SLICE_UNBOUNDED) return bignum_le_from_mag__aether_view(mag, len);
#line 686 "std/bignum/module.ae"
AetherSlice out = aether_slice_alloc((int64_t)(len), sizeof(int), NULL);
    (void)out;
    void* _ae_dfc16[1] = { (void*)&out }; int _ae_dt16 = aether_slice_journal((const void*)_ae_dfc16, *(AetherSlice*)&out, _ae_defer_16);
    (void)_ae_dt16;
#line 687 "std/bignum/module.ae"
int i = 0;
while (i < len) {
        {
#line 689 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(out, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 689)) = (*(int*)aether_slice_at(mag, (int64_t)((len - 1 - i)), sizeof(int), "std/bignum/module.ae", 689)));
#line 690 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 692 "std/bignum/module.ae"
    {
        AetherSlice _builder_ret = aether_slice_take((AetherSlice*)&(out));
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt16, (const void*)_ae_dfc16);
#line 686 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(out));
        }
        return _builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt16, (const void*)_ae_dfc16);
aether_slice_release((AetherSlice*)&(out));
    }
}

#line 697 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED AetherSlice bignum_mag_from_le__aether_view(AetherSlice le, int len) {
#line 698 "std/bignum/module.ae"
AetherSlice out = aether_slice_alloc((int64_t)(len), sizeof(int), NULL);
    (void)out;
    void* _ae_dfc17[1] = { (void*)&out }; int _ae_dt17 = aether_slice_journal((const void*)_ae_dfc17, *(AetherSlice*)&out, _ae_defer_17);
    (void)_ae_dt17;
#line 699 "std/bignum/module.ae"
int i = 0;
while (i < len) {
        {
#line 701 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(out, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 701)) = (*(int*)aether_slice_view_at(le, (int64_t)((len - 1 - i)), sizeof(int))));
#line 702 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 704 "std/bignum/module.ae"
    {
        AetherSlice _builder_ret = aether_slice_take((AetherSlice*)&(out));
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt17, (const void*)_ae_dfc17);
#line 698 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(out));
        }
        return _builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt17, (const void*)_ae_dfc17);
aether_slice_release((AetherSlice*)&(out));
    }
}

#line 697 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED AetherSlice bignum_mag_from_le(AetherSlice le, int len) {
    if (le.len == AETHER_SLICE_UNBOUNDED) return bignum_mag_from_le__aether_view(le, len);
#line 698 "std/bignum/module.ae"
AetherSlice out = aether_slice_alloc((int64_t)(len), sizeof(int), NULL);
    (void)out;
    void* _ae_dfc18[1] = { (void*)&out }; int _ae_dt18 = aether_slice_journal((const void*)_ae_dfc18, *(AetherSlice*)&out, _ae_defer_18);
    (void)_ae_dt18;
#line 699 "std/bignum/module.ae"
int i = 0;
while (i < len) {
        {
#line 701 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(out, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 701)) = (*(int*)aether_slice_at(le, (int64_t)((len - 1 - i)), sizeof(int), "std/bignum/module.ae", 701)));
#line 702 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 704 "std/bignum/module.ae"
    {
        AetherSlice _builder_ret = aether_slice_take((AetherSlice*)&(out));
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt18, (const void*)_ae_dfc18);
#line 698 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(out));
        }
        return _builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt18, (const void*)_ae_dfc18);
aether_slice_release((AetherSlice*)&(out));
    }
}

#line 708 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED int64_t bignum_le_limb__aether_view(AetherSlice a, int alen, int i) {
#line 709 "std/bignum/module.ae"
if (i < 0) {
        {
#line 710 "std/bignum/module.ae"
            {
                int64_t _builder_ret = 0;
                return _builder_ret;
            }
        }
    }
#line 712 "std/bignum/module.ae"
if (i >= alen) {
        {
#line 713 "std/bignum/module.ae"
            {
                int64_t _builder_ret = 0;
                return _builder_ret;
            }
        }
    }
#line 715 "std/bignum/module.ae"
    {
        int64_t _builder_ret = ((int64_t)(*(int*)aether_slice_view_at(a, (int64_t)(i), sizeof(int))) & 0xFFFFFFFF);
        return _builder_ret;
    }
}

#line 708 "std/bignum/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t bignum_le_limb(AetherSlice a, int alen, int i) {
    if (a.len == AETHER_SLICE_UNBOUNDED) return bignum_le_limb__aether_view(a, alen, i);
#line 709 "std/bignum/module.ae"
if (i < 0) {
        {
#line 710 "std/bignum/module.ae"
            {
                int64_t _builder_ret = 0;
                return _builder_ret;
            }
        }
    }
#line 712 "std/bignum/module.ae"
if (i >= alen) {
        {
#line 713 "std/bignum/module.ae"
            {
                int64_t _builder_ret = 0;
                return _builder_ret;
            }
        }
    }
#line 715 "std/bignum/module.ae"
    {
        int64_t _builder_ret = ((int64_t)(*(int*)aether_slice_at(a, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 715)) & 0xFFFFFFFF);
        return _builder_ret;
    }
}

#line 719 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED AetherSlice bignum_le_schoolbook(AetherSlice x, int xn, AetherSlice y, int yn) {
#line 720 "std/bignum/module.ae"
AetherSlice res = aether_slice_alloc((int64_t)((xn + yn)), sizeof(int), NULL);
    (void)res;
    void* _ae_dfc19[1] = { (void*)&res }; int _ae_dt19 = aether_slice_journal((const void*)_ae_dfc19, *(AetherSlice*)&res, _ae_defer_19);
    (void)_ae_dt19;
#line 721 "std/bignum/module.ae"
int i = 0;
    int64_t a = 0;
    int64_t carry = 0;
    int j = 0;
    int64_t v = 0;
while (i < xn) {
        {
#line 723 "std/bignum/module.ae"
a = bignum_le_limb(x, xn, i);
#line 724 "std/bignum/module.ae"
if (a != 0) {
                {
#line 725 "std/bignum/module.ae"
carry = 0;
#line 726 "std/bignum/module.ae"
j = 0;
while (j < yn) {
                        {
#line 728 "std/bignum/module.ae"
v = ((a * bignum_le_limb(y, yn, j)) + ((int64_t)(*(int*)aether_slice_at(res, (int64_t)((i + j)), sizeof(int), "std/bignum/module.ae", 728)) & 0xFFFFFFFF) + carry);
#line 729 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(res, (int64_t)((i + j)), sizeof(int), "std/bignum/module.ae", 729)) = (v & 0xFFFFFFFF));
#line 730 "std/bignum/module.ae"
carry = bits_lsr64(v, 32);
#line 731 "std/bignum/module.ae"
j = (j + 1);
                        }
                    }
#line 733 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(res, (int64_t)((i + yn)), sizeof(int), "std/bignum/module.ae", 733)) = (carry & 0xFFFFFFFF));
                }
            }
#line 735 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 737 "std/bignum/module.ae"
    {
        AetherSlice _builder_ret = aether_slice_take((AetherSlice*)&(res));
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt19, (const void*)_ae_dfc19);
#line 720 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(res));
        }
        return _builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt19, (const void*)_ae_dfc19);
aether_slice_release((AetherSlice*)&(res));
    }
}

#line 742 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED int64_t bignum_le_add_into__aether_view(AetherSlice dst, int dlen, AetherSlice src, int slen, int off) {
#line 743 "std/bignum/module.ae"
int64_t carry = 0;
#line 744 "std/bignum/module.ae"
int i = 0;
    int64_t v = 0;
while (i < slen) {
        {
#line 746 "std/bignum/module.ae"
v = (((int64_t)(*(int*)aether_slice_view_at(dst, (int64_t)((off + i)), sizeof(int))) & 0xFFFFFFFF) + ((int64_t)(*(int*)aether_slice_view_at(src, (int64_t)(i), sizeof(int))) & 0xFFFFFFFF) + carry);
#line 747 "std/bignum/module.ae"
((*(int*)aether_slice_view_at_w(dst, (int64_t)((off + i)), sizeof(int), "std/bignum/module.ae", 747)) = (v & 0xFFFFFFFF));
#line 748 "std/bignum/module.ae"
carry = bits_lsr64(v, 32);
#line 749 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 751 "std/bignum/module.ae"
int k = (off + slen);
while (carry != 0) {
        {
#line 753 "std/bignum/module.ae"
if (k >= dlen) {
                {
#line 754 "std/bignum/module.ae"
                    break;
                }
            }
#line 756 "std/bignum/module.ae"
v = (((int64_t)(*(int*)aether_slice_view_at(dst, (int64_t)(k), sizeof(int))) & 0xFFFFFFFF) + carry);
#line 757 "std/bignum/module.ae"
((*(int*)aether_slice_view_at_w(dst, (int64_t)(k), sizeof(int), "std/bignum/module.ae", 757)) = (v & 0xFFFFFFFF));
#line 758 "std/bignum/module.ae"
carry = bits_lsr64(v, 32);
#line 759 "std/bignum/module.ae"
k = (k + 1);
        }
    }
#line 761 "std/bignum/module.ae"
    {
        int64_t _builder_ret = carry;
        return _builder_ret;
    }
}

#line 742 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED int64_t bignum_le_add_into(AetherSlice dst, int dlen, AetherSlice src, int slen, int off) {
    if (dst.len == AETHER_SLICE_UNBOUNDED && src.len == AETHER_SLICE_UNBOUNDED) return bignum_le_add_into__aether_view(dst, dlen, src, slen, off);
#line 743 "std/bignum/module.ae"
int64_t carry = 0;
#line 744 "std/bignum/module.ae"
int i = 0;
    int64_t v = 0;
while (i < slen) {
        {
#line 746 "std/bignum/module.ae"
v = (((int64_t)(*(int*)aether_slice_at(dst, (int64_t)((off + i)), sizeof(int), "std/bignum/module.ae", 746)) & 0xFFFFFFFF) + ((int64_t)(*(int*)aether_slice_at(src, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 746)) & 0xFFFFFFFF) + carry);
#line 747 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(dst, (int64_t)((off + i)), sizeof(int), "std/bignum/module.ae", 747)) = (v & 0xFFFFFFFF));
#line 748 "std/bignum/module.ae"
carry = bits_lsr64(v, 32);
#line 749 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 751 "std/bignum/module.ae"
int k = (off + slen);
while (carry != 0) {
        {
#line 753 "std/bignum/module.ae"
if (k >= dlen) {
                {
#line 754 "std/bignum/module.ae"
                    break;
                }
            }
#line 756 "std/bignum/module.ae"
v = (((int64_t)(*(int*)aether_slice_at(dst, (int64_t)(k), sizeof(int), "std/bignum/module.ae", 756)) & 0xFFFFFFFF) + carry);
#line 757 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(dst, (int64_t)(k), sizeof(int), "std/bignum/module.ae", 757)) = (v & 0xFFFFFFFF));
#line 758 "std/bignum/module.ae"
carry = bits_lsr64(v, 32);
#line 759 "std/bignum/module.ae"
k = (k + 1);
        }
    }
#line 761 "std/bignum/module.ae"
    {
        int64_t _builder_ret = carry;
        return _builder_ret;
    }
}

#line 766 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED AetherSlice bignum_le_karatsuba__aether_view(AetherSlice x, int xn, AetherSlice y, int yn) {
#line 767 "std/bignum/module.ae"
int nmin = xn;
#line 768 "std/bignum/module.ae"
if (yn < nmin) {
        {
#line 769 "std/bignum/module.ae"
nmin = yn;
        }
    }
#line 771 "std/bignum/module.ae"
if (nmin < bignum_karatsuba_threshold()) {
        {
#line 772 "std/bignum/module.ae"
            {
                AetherSlice _builder_ret = bignum_le_schoolbook(x, xn, y, yn);
                return _builder_ret;
            }
        }
    }
#line 775 "std/bignum/module.ae"
int nmax = xn;
#line 776 "std/bignum/module.ae"
if (yn > nmax) {
        {
#line 777 "std/bignum/module.ae"
nmax = yn;
        }
    }
#line 779 "std/bignum/module.ae"
int half = ((nmax + 1) / 2);
#line 781 "std/bignum/module.ae"
int xl_len = half;
#line 782 "std/bignum/module.ae"
if (xn < half) {
        {
#line 783 "std/bignum/module.ae"
xl_len = xn;
        }
    }
#line 785 "std/bignum/module.ae"
int xh_len = (xn - xl_len);
#line 786 "std/bignum/module.ae"
int yl_len = half;
#line 787 "std/bignum/module.ae"
if (yn < half) {
        {
#line 788 "std/bignum/module.ae"
yl_len = yn;
        }
    }
#line 790 "std/bignum/module.ae"
int yh_len = (yn - yl_len);
#line 794 "std/bignum/module.ae"
AetherSlice xl = aether_slice_alloc((int64_t)(xl_len), sizeof(int), NULL);
    (void)xl;
    void* _ae_dfc20[1] = { (void*)&xl }; int _ae_dt20 = aether_slice_journal((const void*)_ae_dfc20, *(AetherSlice*)&xl, _ae_defer_20);
    (void)_ae_dt20;
#line 795 "std/bignum/module.ae"
int i = 0;
while (i < xl_len) {
        {
#line 797 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(xl, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 797)) = (*(int*)aether_slice_view_at(x, (int64_t)(i), sizeof(int))));
#line 798 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 800 "std/bignum/module.ae"
AetherSlice yl = aether_slice_alloc((int64_t)(yl_len), sizeof(int), NULL);
    (void)yl;
    void* _ae_dfc21[1] = { (void*)&yl }; int _ae_dt21 = aether_slice_journal((const void*)_ae_dfc21, *(AetherSlice*)&yl, _ae_defer_21);
    (void)_ae_dt21;
#line 801 "std/bignum/module.ae"
i = 0;
while (i < yl_len) {
        {
#line 803 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(yl, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 803)) = (*(int*)aether_slice_view_at(y, (int64_t)(i), sizeof(int))));
#line 804 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 807 "std/bignum/module.ae"
AetherSlice xh = aether_slice_alloc((int64_t)(xh_len), sizeof(int), NULL);
    (void)xh;
    void* _ae_dfc22[1] = { (void*)&xh }; int _ae_dt22 = aether_slice_journal((const void*)_ae_dfc22, *(AetherSlice*)&xh, _ae_defer_22);
    (void)_ae_dt22;
#line 808 "std/bignum/module.ae"
i = 0;
while (i < xh_len) {
        {
#line 810 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(xh, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 810)) = (*(int*)aether_slice_view_at(x, (int64_t)((half + i)), sizeof(int))));
#line 811 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 813 "std/bignum/module.ae"
AetherSlice yh = aether_slice_alloc((int64_t)(yh_len), sizeof(int), NULL);
    (void)yh;
    void* _ae_dfc23[1] = { (void*)&yh }; int _ae_dt23 = aether_slice_journal((const void*)_ae_dfc23, *(AetherSlice*)&yh, _ae_defer_23);
    (void)_ae_dt23;
#line 814 "std/bignum/module.ae"
i = 0;
while (i < yh_len) {
        {
#line 816 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(yh, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 816)) = (*(int*)aether_slice_view_at(y, (int64_t)((half + i)), sizeof(int))));
#line 817 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 821 "std/bignum/module.ae"
AetherSlice z0 = bignum_le_karatsuba(xl, xl_len, yl, yl_len);
    (void)z0;
    void* _ae_dfc24[1] = { (void*)&z0 }; int _ae_dt24 = aether_slice_journal((const void*)_ae_dfc24, *(AetherSlice*)&z0, _ae_defer_24);
    (void)_ae_dt24;
#line 822 "std/bignum/module.ae"
AetherSlice z2 = bignum_le_mul_maybe_zero(xh, xh_len, yh, yh_len);
    (void)z2;
    void* _ae_dfc25[1] = { (void*)&z2 }; int _ae_dt25 = aether_slice_journal((const void*)_ae_dfc25, *(AetherSlice*)&z2, _ae_defer_25);
    (void)_ae_dt25;
#line 825 "std/bignum/module.ae"
int sx_len = xl_len;
#line 826 "std/bignum/module.ae"
if (xh_len > sx_len) {
        {
#line 827 "std/bignum/module.ae"
sx_len = xh_len;
        }
    }
#line 829 "std/bignum/module.ae"
sx_len = (sx_len + 1);
#line 830 "std/bignum/module.ae"
AetherSlice sx = aether_slice_alloc((int64_t)(sx_len), sizeof(int), NULL);
    (void)sx;
    void* _ae_dfc26[1] = { (void*)&sx }; int _ae_dt26 = aether_slice_journal((const void*)_ae_dfc26, *(AetherSlice*)&sx, _ae_defer_26);
    (void)_ae_dt26;
#line 831 "std/bignum/module.ae"
i = 0;
while (i < xl_len) {
        {
#line 833 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(sx, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 833)) = (*(int*)aether_slice_at(xl, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 833)));
#line 834 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 836 "std/bignum/module.ae"
bignum_le_add_into(sx, sx_len, xh, xh_len, 0);
#line 838 "std/bignum/module.ae"
int sy_len = yl_len;
#line 839 "std/bignum/module.ae"
if (yh_len > sy_len) {
        {
#line 840 "std/bignum/module.ae"
sy_len = yh_len;
        }
    }
#line 842 "std/bignum/module.ae"
sy_len = (sy_len + 1);
#line 843 "std/bignum/module.ae"
AetherSlice sy = aether_slice_alloc((int64_t)(sy_len), sizeof(int), NULL);
    (void)sy;
    void* _ae_dfc27[1] = { (void*)&sy }; int _ae_dt27 = aether_slice_journal((const void*)_ae_dfc27, *(AetherSlice*)&sy, _ae_defer_27);
    (void)_ae_dt27;
#line 844 "std/bignum/module.ae"
i = 0;
while (i < yl_len) {
        {
#line 846 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(sy, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 846)) = (*(int*)aether_slice_at(yl, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 846)));
#line 847 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 849 "std/bignum/module.ae"
bignum_le_add_into(sy, sy_len, yh, yh_len, 0);
#line 852 "std/bignum/module.ae"
AetherSlice z1 = bignum_le_karatsuba(sx, sx_len, sy, sy_len);
    (void)z1;
    void* _ae_dfc28[1] = { (void*)&z1 }; int _ae_dt28 = aether_slice_journal((const void*)_ae_dfc28, *(AetherSlice*)&z1, _ae_defer_28);
    (void)_ae_dt28;
#line 853 "std/bignum/module.ae"
int z1len = (sx_len + sy_len);
#line 854 "std/bignum/module.ae"
bignum_le_sub_into(z1, z1len, z0, (xl_len + yl_len));
#line 855 "std/bignum/module.ae"
bignum_le_sub_into(z1, z1len, z2, (xh_len + yh_len));
#line 858 "std/bignum/module.ae"
int reslen = (xn + yn);
#line 859 "std/bignum/module.ae"
AetherSlice res = aether_slice_alloc((int64_t)(reslen), sizeof(int), NULL);
    (void)res;
    void* _ae_dfc29[1] = { (void*)&res }; int _ae_dt29 = aether_slice_journal((const void*)_ae_dfc29, *(AetherSlice*)&res, _ae_defer_29);
    (void)_ae_dt29;
#line 861 "std/bignum/module.ae"
bignum_le_add_into(res, reslen, z0, (xl_len + yl_len), 0);
#line 863 "std/bignum/module.ae"
bignum_le_add_into(res, reslen, z1, z1len, half);
#line 865 "std/bignum/module.ae"
bignum_le_add_into(res, reslen, z2, (xh_len + yh_len), (2 * half));
#line 867 "std/bignum/module.ae"
aether_slice_free(aether_slice_take((AetherSlice*)&(xl)), "std/bignum/module.ae", 867);
aether_slice_free(aether_slice_take((AetherSlice*)&(xh)), "std/bignum/module.ae", 867);
aether_slice_free(aether_slice_take((AetherSlice*)&(yl)), "std/bignum/module.ae", 867);
aether_slice_free(aether_slice_take((AetherSlice*)&(yh)), "std/bignum/module.ae", 867);
#line 868 "std/bignum/module.ae"
aether_slice_free(aether_slice_take((AetherSlice*)&(sx)), "std/bignum/module.ae", 868);
aether_slice_free(aether_slice_take((AetherSlice*)&(sy)), "std/bignum/module.ae", 868);
#line 869 "std/bignum/module.ae"
aether_slice_free(aether_slice_take((AetherSlice*)&(z0)), "std/bignum/module.ae", 869);
aether_slice_free(aether_slice_take((AetherSlice*)&(z1)), "std/bignum/module.ae", 869);
aether_slice_free(aether_slice_take((AetherSlice*)&(z2)), "std/bignum/module.ae", 869);
#line 870 "std/bignum/module.ae"
    {
        AetherSlice _builder_ret = aether_slice_copy(res);
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt29, (const void*)_ae_dfc29);
#line 859 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(res));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt28, (const void*)_ae_dfc28);
#line 852 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(z1));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt27, (const void*)_ae_dfc27);
#line 843 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(sy));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt26, (const void*)_ae_dfc26);
#line 830 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(sx));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt25, (const void*)_ae_dfc25);
#line 822 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(z2));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt24, (const void*)_ae_dfc24);
#line 821 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(z0));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt23, (const void*)_ae_dfc23);
#line 813 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(yh));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt22, (const void*)_ae_dfc22);
#line 807 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(xh));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt21, (const void*)_ae_dfc21);
#line 800 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(yl));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt20, (const void*)_ae_dfc20);
#line 794 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(xl));
        }
        return _builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt29, (const void*)_ae_dfc29);
#line 859 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(res));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt28, (const void*)_ae_dfc28);
#line 852 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(z1));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt27, (const void*)_ae_dfc27);
#line 843 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(sy));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt26, (const void*)_ae_dfc26);
#line 830 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(sx));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt25, (const void*)_ae_dfc25);
#line 822 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(z2));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt24, (const void*)_ae_dfc24);
#line 821 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(z0));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt23, (const void*)_ae_dfc23);
#line 813 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(yh));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt22, (const void*)_ae_dfc22);
#line 807 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(xh));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt21, (const void*)_ae_dfc21);
#line 800 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(yl));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt20, (const void*)_ae_dfc20);
#line 794 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(xl));
    }
}

#line 766 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED AetherSlice bignum_le_karatsuba(AetherSlice x, int xn, AetherSlice y, int yn) {
    if (x.len == AETHER_SLICE_UNBOUNDED && y.len == AETHER_SLICE_UNBOUNDED) return bignum_le_karatsuba__aether_view(x, xn, y, yn);
#line 767 "std/bignum/module.ae"
int nmin = xn;
#line 768 "std/bignum/module.ae"
if (yn < nmin) {
        {
#line 769 "std/bignum/module.ae"
nmin = yn;
        }
    }
#line 771 "std/bignum/module.ae"
if (nmin < bignum_karatsuba_threshold()) {
        {
#line 772 "std/bignum/module.ae"
            {
                AetherSlice _builder_ret = bignum_le_schoolbook(x, xn, y, yn);
                return _builder_ret;
            }
        }
    }
#line 775 "std/bignum/module.ae"
int nmax = xn;
#line 776 "std/bignum/module.ae"
if (yn > nmax) {
        {
#line 777 "std/bignum/module.ae"
nmax = yn;
        }
    }
#line 779 "std/bignum/module.ae"
int half = ((nmax + 1) / 2);
#line 781 "std/bignum/module.ae"
int xl_len = half;
#line 782 "std/bignum/module.ae"
if (xn < half) {
        {
#line 783 "std/bignum/module.ae"
xl_len = xn;
        }
    }
#line 785 "std/bignum/module.ae"
int xh_len = (xn - xl_len);
#line 786 "std/bignum/module.ae"
int yl_len = half;
#line 787 "std/bignum/module.ae"
if (yn < half) {
        {
#line 788 "std/bignum/module.ae"
yl_len = yn;
        }
    }
#line 790 "std/bignum/module.ae"
int yh_len = (yn - yl_len);
#line 794 "std/bignum/module.ae"
AetherSlice xl = aether_slice_alloc((int64_t)(xl_len), sizeof(int), NULL);
    (void)xl;
    void* _ae_dfc30[1] = { (void*)&xl }; int _ae_dt30 = aether_slice_journal((const void*)_ae_dfc30, *(AetherSlice*)&xl, _ae_defer_30);
    (void)_ae_dt30;
#line 795 "std/bignum/module.ae"
int i = 0;
while (i < xl_len) {
        {
#line 797 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(xl, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 797)) = (*(int*)aether_slice_at(x, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 797)));
#line 798 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 800 "std/bignum/module.ae"
AetherSlice yl = aether_slice_alloc((int64_t)(yl_len), sizeof(int), NULL);
    (void)yl;
    void* _ae_dfc31[1] = { (void*)&yl }; int _ae_dt31 = aether_slice_journal((const void*)_ae_dfc31, *(AetherSlice*)&yl, _ae_defer_31);
    (void)_ae_dt31;
#line 801 "std/bignum/module.ae"
i = 0;
while (i < yl_len) {
        {
#line 803 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(yl, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 803)) = (*(int*)aether_slice_at(y, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 803)));
#line 804 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 807 "std/bignum/module.ae"
AetherSlice xh = aether_slice_alloc((int64_t)(xh_len), sizeof(int), NULL);
    (void)xh;
    void* _ae_dfc32[1] = { (void*)&xh }; int _ae_dt32 = aether_slice_journal((const void*)_ae_dfc32, *(AetherSlice*)&xh, _ae_defer_32);
    (void)_ae_dt32;
#line 808 "std/bignum/module.ae"
i = 0;
while (i < xh_len) {
        {
#line 810 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(xh, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 810)) = (*(int*)aether_slice_at(x, (int64_t)((half + i)), sizeof(int), "std/bignum/module.ae", 810)));
#line 811 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 813 "std/bignum/module.ae"
AetherSlice yh = aether_slice_alloc((int64_t)(yh_len), sizeof(int), NULL);
    (void)yh;
    void* _ae_dfc33[1] = { (void*)&yh }; int _ae_dt33 = aether_slice_journal((const void*)_ae_dfc33, *(AetherSlice*)&yh, _ae_defer_33);
    (void)_ae_dt33;
#line 814 "std/bignum/module.ae"
i = 0;
while (i < yh_len) {
        {
#line 816 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(yh, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 816)) = (*(int*)aether_slice_at(y, (int64_t)((half + i)), sizeof(int), "std/bignum/module.ae", 816)));
#line 817 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 821 "std/bignum/module.ae"
AetherSlice z0 = bignum_le_karatsuba(xl, xl_len, yl, yl_len);
    (void)z0;
    void* _ae_dfc34[1] = { (void*)&z0 }; int _ae_dt34 = aether_slice_journal((const void*)_ae_dfc34, *(AetherSlice*)&z0, _ae_defer_34);
    (void)_ae_dt34;
#line 822 "std/bignum/module.ae"
AetherSlice z2 = bignum_le_mul_maybe_zero(xh, xh_len, yh, yh_len);
    (void)z2;
    void* _ae_dfc35[1] = { (void*)&z2 }; int _ae_dt35 = aether_slice_journal((const void*)_ae_dfc35, *(AetherSlice*)&z2, _ae_defer_35);
    (void)_ae_dt35;
#line 825 "std/bignum/module.ae"
int sx_len = xl_len;
#line 826 "std/bignum/module.ae"
if (xh_len > sx_len) {
        {
#line 827 "std/bignum/module.ae"
sx_len = xh_len;
        }
    }
#line 829 "std/bignum/module.ae"
sx_len = (sx_len + 1);
#line 830 "std/bignum/module.ae"
AetherSlice sx = aether_slice_alloc((int64_t)(sx_len), sizeof(int), NULL);
    (void)sx;
    void* _ae_dfc36[1] = { (void*)&sx }; int _ae_dt36 = aether_slice_journal((const void*)_ae_dfc36, *(AetherSlice*)&sx, _ae_defer_36);
    (void)_ae_dt36;
#line 831 "std/bignum/module.ae"
i = 0;
while (i < xl_len) {
        {
#line 833 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(sx, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 833)) = (*(int*)aether_slice_at(xl, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 833)));
#line 834 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 836 "std/bignum/module.ae"
bignum_le_add_into(sx, sx_len, xh, xh_len, 0);
#line 838 "std/bignum/module.ae"
int sy_len = yl_len;
#line 839 "std/bignum/module.ae"
if (yh_len > sy_len) {
        {
#line 840 "std/bignum/module.ae"
sy_len = yh_len;
        }
    }
#line 842 "std/bignum/module.ae"
sy_len = (sy_len + 1);
#line 843 "std/bignum/module.ae"
AetherSlice sy = aether_slice_alloc((int64_t)(sy_len), sizeof(int), NULL);
    (void)sy;
    void* _ae_dfc37[1] = { (void*)&sy }; int _ae_dt37 = aether_slice_journal((const void*)_ae_dfc37, *(AetherSlice*)&sy, _ae_defer_37);
    (void)_ae_dt37;
#line 844 "std/bignum/module.ae"
i = 0;
while (i < yl_len) {
        {
#line 846 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(sy, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 846)) = (*(int*)aether_slice_at(yl, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 846)));
#line 847 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 849 "std/bignum/module.ae"
bignum_le_add_into(sy, sy_len, yh, yh_len, 0);
#line 852 "std/bignum/module.ae"
AetherSlice z1 = bignum_le_karatsuba(sx, sx_len, sy, sy_len);
    (void)z1;
    void* _ae_dfc38[1] = { (void*)&z1 }; int _ae_dt38 = aether_slice_journal((const void*)_ae_dfc38, *(AetherSlice*)&z1, _ae_defer_38);
    (void)_ae_dt38;
#line 853 "std/bignum/module.ae"
int z1len = (sx_len + sy_len);
#line 854 "std/bignum/module.ae"
bignum_le_sub_into(z1, z1len, z0, (xl_len + yl_len));
#line 855 "std/bignum/module.ae"
bignum_le_sub_into(z1, z1len, z2, (xh_len + yh_len));
#line 858 "std/bignum/module.ae"
int reslen = (xn + yn);
#line 859 "std/bignum/module.ae"
AetherSlice res = aether_slice_alloc((int64_t)(reslen), sizeof(int), NULL);
    (void)res;
    void* _ae_dfc39[1] = { (void*)&res }; int _ae_dt39 = aether_slice_journal((const void*)_ae_dfc39, *(AetherSlice*)&res, _ae_defer_39);
    (void)_ae_dt39;
#line 861 "std/bignum/module.ae"
bignum_le_add_into(res, reslen, z0, (xl_len + yl_len), 0);
#line 863 "std/bignum/module.ae"
bignum_le_add_into(res, reslen, z1, z1len, half);
#line 865 "std/bignum/module.ae"
bignum_le_add_into(res, reslen, z2, (xh_len + yh_len), (2 * half));
#line 867 "std/bignum/module.ae"
aether_slice_free(aether_slice_take((AetherSlice*)&(xl)), "std/bignum/module.ae", 867);
aether_slice_free(aether_slice_take((AetherSlice*)&(xh)), "std/bignum/module.ae", 867);
aether_slice_free(aether_slice_take((AetherSlice*)&(yl)), "std/bignum/module.ae", 867);
aether_slice_free(aether_slice_take((AetherSlice*)&(yh)), "std/bignum/module.ae", 867);
#line 868 "std/bignum/module.ae"
aether_slice_free(aether_slice_take((AetherSlice*)&(sx)), "std/bignum/module.ae", 868);
aether_slice_free(aether_slice_take((AetherSlice*)&(sy)), "std/bignum/module.ae", 868);
#line 869 "std/bignum/module.ae"
aether_slice_free(aether_slice_take((AetherSlice*)&(z0)), "std/bignum/module.ae", 869);
aether_slice_free(aether_slice_take((AetherSlice*)&(z1)), "std/bignum/module.ae", 869);
aether_slice_free(aether_slice_take((AetherSlice*)&(z2)), "std/bignum/module.ae", 869);
#line 870 "std/bignum/module.ae"
    {
        AetherSlice _builder_ret = aether_slice_copy(res);
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt39, (const void*)_ae_dfc39);
#line 859 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(res));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt38, (const void*)_ae_dfc38);
#line 852 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(z1));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt37, (const void*)_ae_dfc37);
#line 843 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(sy));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt36, (const void*)_ae_dfc36);
#line 830 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(sx));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt35, (const void*)_ae_dfc35);
#line 822 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(z2));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt34, (const void*)_ae_dfc34);
#line 821 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(z0));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt33, (const void*)_ae_dfc33);
#line 813 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(yh));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt32, (const void*)_ae_dfc32);
#line 807 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(xh));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt31, (const void*)_ae_dfc31);
#line 800 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(yl));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt30, (const void*)_ae_dfc30);
#line 794 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(xl));
        }
        return _builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt39, (const void*)_ae_dfc39);
#line 859 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(res));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt38, (const void*)_ae_dfc38);
#line 852 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(z1));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt37, (const void*)_ae_dfc37);
#line 843 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(sy));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt36, (const void*)_ae_dfc36);
#line 830 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(sx));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt35, (const void*)_ae_dfc35);
#line 822 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(z2));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt34, (const void*)_ae_dfc34);
#line 821 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(z0));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt33, (const void*)_ae_dfc33);
#line 813 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(yh));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt32, (const void*)_ae_dfc32);
#line 807 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(xh));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt31, (const void*)_ae_dfc31);
#line 800 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(yl));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt30, (const void*)_ae_dfc30);
#line 794 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(xl));
    }
}

#line 876 "std/bignum/module.ae"
static inline AETHER_MAYBE_UNUSED AetherSlice bignum_le_mul_maybe_zero(AetherSlice x, int xn, AetherSlice y, int yn) {
#line 877 "std/bignum/module.ae"
if (xn == 0) {
        {
#line 878 "std/bignum/module.ae"
            {
                AetherSlice _builder_ret = aether_slice_alloc((int64_t)(yn), sizeof(int), NULL);
                return _builder_ret;
            }
        }
    }
#line 880 "std/bignum/module.ae"
if (yn == 0) {
        {
#line 881 "std/bignum/module.ae"
            {
                AetherSlice _builder_ret = aether_slice_alloc((int64_t)(xn), sizeof(int), NULL);
                return _builder_ret;
            }
        }
    }
#line 883 "std/bignum/module.ae"
    {
        AetherSlice _builder_ret = bignum_le_karatsuba(x, xn, y, yn);
        return _builder_ret;
    }
}

#line 888 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED void bignum_le_sub_into__aether_view(AetherSlice dst, int dlen, AetherSlice src, int slen) {
#line 889 "std/bignum/module.ae"
int64_t borrow = 0;
#line 890 "std/bignum/module.ae"
int i = 0;
    int64_t v = 0;
while (i < slen) {
        {
#line 892 "std/bignum/module.ae"
v = (((int64_t)(*(int*)aether_slice_view_at(dst, (int64_t)(i), sizeof(int))) & 0xFFFFFFFF) - ((int64_t)(*(int*)aether_slice_view_at(src, (int64_t)(i), sizeof(int))) & 0xFFFFFFFF) - borrow);
#line 893 "std/bignum/module.ae"
((*(int*)aether_slice_view_at_w(dst, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 893)) = (v & 0xFFFFFFFF));
#line 894 "std/bignum/module.ae"
if (v < 0) {
                {
#line 895 "std/bignum/module.ae"
borrow = 1;
                }
#line 896 "std/bignum/module.ae"
            } else {
                {
#line 897 "std/bignum/module.ae"
borrow = 0;
                }
            }
#line 899 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 901 "std/bignum/module.ae"
int k = slen;
while (borrow != 0) {
        {
#line 903 "std/bignum/module.ae"
if (k >= dlen) {
                {
#line 904 "std/bignum/module.ae"
                    break;
                }
            }
#line 906 "std/bignum/module.ae"
v = (((int64_t)(*(int*)aether_slice_view_at(dst, (int64_t)(k), sizeof(int))) & 0xFFFFFFFF) - borrow);
#line 907 "std/bignum/module.ae"
((*(int*)aether_slice_view_at_w(dst, (int64_t)(k), sizeof(int), "std/bignum/module.ae", 907)) = (v & 0xFFFFFFFF));
#line 908 "std/bignum/module.ae"
if (v < 0) {
                {
#line 909 "std/bignum/module.ae"
borrow = 1;
                }
#line 910 "std/bignum/module.ae"
            } else {
                {
#line 911 "std/bignum/module.ae"
borrow = 0;
                }
            }
#line 913 "std/bignum/module.ae"
k = (k + 1);
        }
    }
}

#line 888 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED void bignum_le_sub_into(AetherSlice dst, int dlen, AetherSlice src, int slen) {
    if (dst.len == AETHER_SLICE_UNBOUNDED && src.len == AETHER_SLICE_UNBOUNDED) { bignum_le_sub_into__aether_view(dst, dlen, src, slen); return; }
#line 889 "std/bignum/module.ae"
int64_t borrow = 0;
#line 890 "std/bignum/module.ae"
int i = 0;
    int64_t v = 0;
while (i < slen) {
        {
#line 892 "std/bignum/module.ae"
v = (((int64_t)(*(int*)aether_slice_at(dst, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 892)) & 0xFFFFFFFF) - ((int64_t)(*(int*)aether_slice_at(src, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 892)) & 0xFFFFFFFF) - borrow);
#line 893 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(dst, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 893)) = (v & 0xFFFFFFFF));
#line 894 "std/bignum/module.ae"
if (v < 0) {
                {
#line 895 "std/bignum/module.ae"
borrow = 1;
                }
#line 896 "std/bignum/module.ae"
            } else {
                {
#line 897 "std/bignum/module.ae"
borrow = 0;
                }
            }
#line 899 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 901 "std/bignum/module.ae"
int k = slen;
while (borrow != 0) {
        {
#line 903 "std/bignum/module.ae"
if (k >= dlen) {
                {
#line 904 "std/bignum/module.ae"
                    break;
                }
            }
#line 906 "std/bignum/module.ae"
v = (((int64_t)(*(int*)aether_slice_at(dst, (int64_t)(k), sizeof(int), "std/bignum/module.ae", 906)) & 0xFFFFFFFF) - borrow);
#line 907 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(dst, (int64_t)(k), sizeof(int), "std/bignum/module.ae", 907)) = (v & 0xFFFFFFFF));
#line 908 "std/bignum/module.ae"
if (v < 0) {
                {
#line 909 "std/bignum/module.ae"
borrow = 1;
                }
#line 910 "std/bignum/module.ae"
            } else {
                {
#line 911 "std/bignum/module.ae"
borrow = 0;
                }
            }
#line 913 "std/bignum/module.ae"
k = (k + 1);
        }
    }
}

#line 917 "std/bignum/module.ae"
static inline AETHER_MAYBE_UNUSED void* bignum_multiply(void* a, void* b) {
#line 918 "std/bignum/module.ae"
bignum_BN* ba = ((bignum_BN*)(a));
#line 919 "std/bignum/module.ae"
bignum_BN* bb = ((bignum_BN*)(b));
#line 920 "std/bignum/module.ae"
if (ba->sign == 0) {
        {
#line 921 "std/bignum/module.ae"
            {
                void* _builder_ret = bignum_bn_zero();
                return _builder_ret;
            }
        }
    }
#line 923 "std/bignum/module.ae"
if (bb->sign == 0) {
        {
#line 924 "std/bignum/module.ae"
            {
                void* _builder_ret = bignum_bn_zero();
                return _builder_ret;
            }
        }
    }
#line 926 "std/bignum/module.ae"
int rsign = 1;
#line 927 "std/bignum/module.ae"
if (ba->sign != bb->sign) {
        {
#line 928 "std/bignum/module.ae"
rsign = (-(1));
        }
    }
#line 932 "std/bignum/module.ae"
int nmin = ba->len;
#line 933 "std/bignum/module.ae"
if (bb->len < nmin) {
        {
#line 934 "std/bignum/module.ae"
nmin = bb->len;
        }
    }
#line 936 "std/bignum/module.ae"
if (nmin >= bignum_karatsuba_threshold()) {
        {
#line 937 "std/bignum/module.ae"
AetherSlice xle = bignum_le_from_mag(ba->mag, ba->len);
            (void)xle;
            void* _ae_dfc40[1] = { (void*)&xle }; int _ae_dt40 = aether_slice_journal((const void*)_ae_dfc40, *(AetherSlice*)&xle, _ae_defer_40);
            (void)_ae_dt40;
#line 938 "std/bignum/module.ae"
AetherSlice yle = bignum_le_from_mag(bb->mag, bb->len);
            (void)yle;
            void* _ae_dfc41[1] = { (void*)&yle }; int _ae_dt41 = aether_slice_journal((const void*)_ae_dfc41, *(AetherSlice*)&yle, _ae_defer_41);
            (void)_ae_dt41;
#line 939 "std/bignum/module.ae"
AetherSlice zle = bignum_le_karatsuba(xle, ba->len, yle, bb->len);
            (void)zle;
            void* _ae_dfc42[1] = { (void*)&zle }; int _ae_dt42 = aether_slice_journal((const void*)_ae_dfc42, *(AetherSlice*)&zle, _ae_defer_42);
            (void)_ae_dt42;
#line 940 "std/bignum/module.ae"
int reslen = (ba->len + bb->len);
#line 941 "std/bignum/module.ae"
AetherSlice res = bignum_mag_from_le(zle, reslen);
            (void)res;
            void* _ae_dfc43[1] = { (void*)&res }; int _ae_dt43 = aether_unwind_track((const void*)_ae_dfc43, _ae_defer_43);
            (void)_ae_dt43;
#line 942 "std/bignum/module.ae"
aether_slice_free(aether_slice_take((AetherSlice*)&(xle)), "std/bignum/module.ae", 942);
aether_slice_free(aether_slice_take((AetherSlice*)&(yle)), "std/bignum/module.ae", 942);
aether_slice_free(aether_slice_take((AetherSlice*)&(zle)), "std/bignum/module.ae", 942);
#line 943 "std/bignum/module.ae"
            {
                void* _builder_ret = bignum_bn_from_mag_checked(rsign, aether_slice_take((AetherSlice*)&(res)), reslen);
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt43, (const void*)_ae_dfc43);
#line 941 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(res));
                }
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt42, (const void*)_ae_dfc42);
#line 939 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(zle));
                }
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt41, (const void*)_ae_dfc41);
#line 938 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(yle));
                }
                /* deferred */ {
                    aether_unwind_forget_tok(_ae_dt40, (const void*)_ae_dfc40);
#line 937 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(xle));
                }
                return _builder_ret;
            }
            /* deferred */ {
                aether_unwind_forget_tok(_ae_dt43, (const void*)_ae_dfc43);
#line 941 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(res));
            }
            /* deferred */ {
                aether_unwind_forget_tok(_ae_dt42, (const void*)_ae_dfc42);
#line 939 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(zle));
            }
            /* deferred */ {
                aether_unwind_forget_tok(_ae_dt41, (const void*)_ae_dfc41);
#line 938 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(yle));
            }
            /* deferred */ {
                aether_unwind_forget_tok(_ae_dt40, (const void*)_ae_dfc40);
#line 937 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(xle));
            }
        }
    }
#line 945 "std/bignum/module.ae"
int reslen = (ba->len + bb->len);
#line 946 "std/bignum/module.ae"
AetherSlice res = aether_slice_alloc((int64_t)(reslen), sizeof(int), NULL);
    (void)res;
    void* _ae_dfc44[1] = { (void*)&res }; int _ae_dt44 = aether_unwind_track((const void*)_ae_dfc44, _ae_defer_44);
    (void)_ae_dt44;
#line 947 "std/bignum/module.ae"
bignum_mag_multiply(res, reslen, ba->mag, ba->len, bb->mag, bb->len);
#line 948 "std/bignum/module.ae"
    {
        void* _builder_ret = bignum_bn_from_mag_checked(rsign, aether_slice_copy(res), reslen);
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt44, (const void*)_ae_dfc44);
#line 946 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(res));
        }
        return _builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt44, (const void*)_ae_dfc44);
aether_slice_release((AetherSlice*)&(res));
    }
}

#line 978 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED int64_t bignum_ul__aether_view(AetherSlice a, int i) {
#line 979 "std/bignum/module.ae"
    {
        int64_t _builder_ret = ((int64_t)(*(int*)aether_slice_view_at(a, (int64_t)(i), sizeof(int))) & 0xFFFFFFFF);
        return _builder_ret;
    }
}

#line 978 "std/bignum/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t bignum_ul(AetherSlice a, int i) {
    if (a.len == AETHER_SLICE_UNBOUNDED) return bignum_ul__aether_view(a, i);
#line 979 "std/bignum/module.ae"
    {
        int64_t _builder_ret = ((int64_t)(*(int*)aether_slice_at(a, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 979)) & 0xFFFFFFFF);
        return _builder_ret;
    }
}

#line 985 "std/bignum/module.ae"
static inline AETHER_MAYBE_UNUSED int bignum_qhat_too_big(int64_t qhat, int64_t rhat, int64_t vnext, int64_t next) {
#line 986 "std/bignum/module.ae"
if (bits_ucmp64(qhat, 4294967296) >= 0) {
        {
#line 987 "std/bignum/module.ae"
            {
                int _builder_ret = 1;
                return _builder_ret;
            }
        }
    }
_AE_C11_ONLY(int64_t _eo7;) 
#line 989 "std/bignum/module.ae"
if (_AE_SEQ_OPEN _AE_SEQ_LET(_eo7) (bits_wrapping_mul64(qhat, vnext)) _AE_SEQ_NEXT bits_ucmp64(_eo7, bignum_join(rhat, next)) _AE_SEQ_CLOSE > 0) {
        {
#line 990 "std/bignum/module.ae"
            {
                int _builder_ret = 1;
                return _builder_ret;
            }
        }
    }
#line 992 "std/bignum/module.ae"
    {
        int _builder_ret = 0;
        return _builder_ret;
    }
}

#line 998 "std/bignum/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t bignum_join(int64_t hi, int64_t lo) {
#line 999 "std/bignum/module.ae"
    {
        int64_t _builder_ret = (bits_wrapping_mul64(hi, 4294967296) | lo);
        return _builder_ret;
    }
}

#line 1006 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED _tuple_ptr_ptr bignum_mag_divmod_bn(AetherSlice num, int numlen, AetherSlice den, int denlen) {
#line 1007 "std/bignum/module.ae"
int m = numlen;
#line 1008 "std/bignum/module.ae"
int n = denlen;
#line 1009 "std/bignum/module.ae"
AetherSlice u = bignum_le_from_mag(num, m);
    (void)u;
    void* _ae_dfc45[1] = { (void*)&u }; int _ae_dt45 = aether_slice_journal((const void*)_ae_dfc45, *(AetherSlice*)&u, _ae_defer_45);
    (void)_ae_dt45;
#line 1010 "std/bignum/module.ae"
AetherSlice v = bignum_le_from_mag(den, n);
    (void)v;
    void* _ae_dfc46[1] = { (void*)&v }; int _ae_dt46 = aether_slice_journal((const void*)_ae_dfc46, *(AetherSlice*)&v, _ae_defer_46);
    (void)_ae_dt46;
#line 1011 "std/bignum/module.ae"
int qlen = (m - n + 1);
#line 1012 "std/bignum/module.ae"
AetherSlice q = aether_slice_alloc((int64_t)(qlen), sizeof(int), NULL);
    (void)q;
    void* _ae_dfc47[1] = { (void*)&q }; int _ae_dt47 = aether_slice_journal((const void*)_ae_dfc47, *(AetherSlice*)&q, _ae_defer_47);
    (void)_ae_dt47;
#line 1013 "std/bignum/module.ae"
AetherSlice r = aether_slice_alloc((int64_t)(n), sizeof(int), NULL);
    (void)r;
    void* _ae_dfc48[1] = { (void*)&r }; int _ae_dt48 = aether_slice_journal((const void*)_ae_dfc48, *(AetherSlice*)&r, _ae_defer_48);
    (void)_ae_dt48;
#line 1014 "std/bignum/module.ae"
int64_t b = 4294967296;
#line 1015 "std/bignum/module.ae"
int64_t mask = 0xFFFFFFFF;
_AE_C11_ONLY(int64_t _eo8;) _AE_C11_ONLY(int64_t _eo9;) _AE_C11_ONLY(int64_t _eo10;) 
#line 1017 "std/bignum/module.ae"
    int j = 0;
if (n == 1) {
        {
#line 1020 "std/bignum/module.ae"
int64_t d = bignum_ul(v, 0);
#line 1021 "std/bignum/module.ae"
int64_t k = 0;
#line 1022 "std/bignum/module.ae"
j = (m - 1);
            int64_t cur = 0;
while (j >= 0) {
                {
#line 1024 "std/bignum/module.ae"
cur = bignum_join(k, bignum_ul(u, j));
#line 1025 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(q, (int64_t)(j), sizeof(int), "std/bignum/module.ae", 1025)) = (bits_udiv64(cur, d) & mask));
#line 1026 "std/bignum/module.ae"
k = bits_urem64(cur, d);
#line 1027 "std/bignum/module.ae"
j = (j - 1);
                }
            }
#line 1029 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(r, (int64_t)(0), sizeof(int), "std/bignum/module.ae", 1029)) = (k & mask));
        }
#line 1030 "std/bignum/module.ae"
    } else {
        {
#line 1035 "std/bignum/module.ae"
int sh = bits_clz32((*(int*)aether_slice_at(v, (int64_t)((n - 1)), sizeof(int), "std/bignum/module.ae", 1035)));
#line 1036 "std/bignum/module.ae"
AetherSlice vn = aether_slice_alloc((int64_t)(n), sizeof(int), NULL);
            (void)vn;
            void* _ae_dfc49[1] = { (void*)&vn }; int _ae_dt49 = aether_slice_journal((const void*)_ae_dfc49, *(AetherSlice*)&vn, _ae_defer_49);
            (void)_ae_dt49;
#line 1037 "std/bignum/module.ae"
int i = (n - 1);
while (i > 0) {
                {
#line 1039 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(vn, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 1039)) = (_AE_SEQ_OPEN _AE_SEQ_LET(_eo8) (((int64_t)(((uint64_t)(bignum_ul(v, i))) << ((sh) & 63)))) _AE_SEQ_NEXT (_eo8 | bits_lsr64(bignum_ul(v, (i - 1)), (32 - sh))) _AE_SEQ_CLOSE & mask));
#line 1040 "std/bignum/module.ae"
i = (i - 1);
                }
            }
#line 1042 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(vn, (int64_t)(0), sizeof(int), "std/bignum/module.ae", 1042)) = (((int64_t)(((uint64_t)(bignum_ul(v, 0))) << ((sh) & 63))) & mask));
#line 1043 "std/bignum/module.ae"
AetherSlice un = aether_slice_alloc((int64_t)((m + 1)), sizeof(int), NULL);
            (void)un;
            void* _ae_dfc50[1] = { (void*)&un }; int _ae_dt50 = aether_slice_journal((const void*)_ae_dfc50, *(AetherSlice*)&un, _ae_defer_50);
            (void)_ae_dt50;
#line 1044 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(un, (int64_t)(m), sizeof(int), "std/bignum/module.ae", 1044)) = bits_lsr64(bignum_ul(u, (m - 1)), (32 - sh)));
#line 1045 "std/bignum/module.ae"
i = (m - 1);
while (i > 0) {
                {
#line 1047 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(un, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 1047)) = (_AE_SEQ_OPEN _AE_SEQ_LET(_eo9) (((int64_t)(((uint64_t)(bignum_ul(u, i))) << ((sh) & 63)))) _AE_SEQ_NEXT (_eo9 | bits_lsr64(bignum_ul(u, (i - 1)), (32 - sh))) _AE_SEQ_CLOSE & mask));
#line 1048 "std/bignum/module.ae"
i = (i - 1);
                }
            }
#line 1050 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(un, (int64_t)(0), sizeof(int), "std/bignum/module.ae", 1050)) = (((int64_t)(((uint64_t)(bignum_ul(u, 0))) << ((sh) & 63))) & mask));
#line 1052 "std/bignum/module.ae"
int64_t vtop = bignum_ul(vn, (n - 1));
#line 1053 "std/bignum/module.ae"
int64_t vnext = bignum_ul(vn, (n - 2));
#line 1054 "std/bignum/module.ae"
j = (m - n);
            int64_t top = 0;
            int64_t qhat = 0;
            int64_t rhat = 0;
            int64_t k = 0;
            int64_t t = 0;
            int64_t p = 0;
while (j >= 0) {
                {
#line 1058 "std/bignum/module.ae"
top = bignum_join(bignum_ul(un, (j + n)), bignum_ul(un, (j + n - 1)));
#line 1059 "std/bignum/module.ae"
qhat = bits_udiv64(top, vtop);
#line 1060 "std/bignum/module.ae"
rhat = bits_urem64(top, vtop);
while (bignum_qhat_too_big(qhat, rhat, vnext, bignum_ul(un, (j + n - 2))) == 1) {
                        {
#line 1062 "std/bignum/module.ae"
qhat = (qhat - (int64_t)1);
#line 1063 "std/bignum/module.ae"
rhat = (rhat + vtop);
#line 1064 "std/bignum/module.ae"
if (rhat >= b) {
                                {
#line 1065 "std/bignum/module.ae"
                                    break;
                                }
                            }
                        }
                    }
#line 1071 "std/bignum/module.ae"
k = 0;
#line 1072 "std/bignum/module.ae"
t = 0;
#line 1073 "std/bignum/module.ae"
i = 0;
while (i < n) {
                        {
#line 1075 "std/bignum/module.ae"
p = bits_wrapping_mul64(qhat, bignum_ul(vn, i));
#line 1076 "std/bignum/module.ae"
t = (bignum_ul(un, (i + j)) - k - (p & mask));
#line 1077 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(un, (int64_t)((i + j)), sizeof(int), "std/bignum/module.ae", 1077)) = (t & mask));
#line 1078 "std/bignum/module.ae"
k = (bits_lsr64(p, 32) - (t >> (int64_t)32));
#line 1079 "std/bignum/module.ae"
i = (i + 1);
                        }
                    }
#line 1081 "std/bignum/module.ae"
t = (bignum_ul(un, (j + n)) - k);
#line 1082 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(un, (int64_t)((j + n)), sizeof(int), "std/bignum/module.ae", 1082)) = (t & mask));
#line 1085 "std/bignum/module.ae"
if (t < 0) {
                        {
#line 1086 "std/bignum/module.ae"
qhat = (qhat - (int64_t)1);
#line 1087 "std/bignum/module.ae"
k = 0;
#line 1088 "std/bignum/module.ae"
i = 0;
while (i < n) {
                                {
#line 1090 "std/bignum/module.ae"
t = (bignum_ul(un, (i + j)) + bignum_ul(vn, i) + k);
#line 1091 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(un, (int64_t)((i + j)), sizeof(int), "std/bignum/module.ae", 1091)) = (t & mask));
#line 1092 "std/bignum/module.ae"
k = bits_lsr64(t, 32);
#line 1093 "std/bignum/module.ae"
i = (i + 1);
                                }
                            }
#line 1095 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(un, (int64_t)((j + n)), sizeof(int), "std/bignum/module.ae", 1095)) = ((bignum_ul(un, (j + n)) + k) & mask));
                        }
                    }
#line 1097 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(q, (int64_t)(j), sizeof(int), "std/bignum/module.ae", 1097)) = (qhat & mask));
#line 1098 "std/bignum/module.ae"
j = (j - 1);
                }
            }
#line 1103 "std/bignum/module.ae"
int64_t low = bits_lsr64(mask, (32 - sh));
#line 1104 "std/bignum/module.ae"
i = 0;
while (i < (n - 1)) {
                {
#line 1106 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(r, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 1106)) = _AE_SEQ_OPEN _AE_SEQ_LET(_eo10) (bits_lsr64(bignum_ul(un, i), sh)) _AE_SEQ_NEXT (_eo10 | ((int64_t)(((uint64_t)((bignum_ul(un, (i + 1)) & low))) << ((((int64_t)32 - (int64_t)sh)) & 63)))) _AE_SEQ_CLOSE);
#line 1107 "std/bignum/module.ae"
i = (i + 1);
                }
            }
#line 1109 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(r, (int64_t)((n - 1)), sizeof(int), "std/bignum/module.ae", 1109)) = bits_lsr64(bignum_ul(un, (n - 1)), sh));
#line 1110 "std/bignum/module.ae"
aether_slice_free(aether_slice_take((AetherSlice*)&(vn)), "std/bignum/module.ae", 1110);
#line 1111 "std/bignum/module.ae"
aether_slice_free(aether_slice_take((AetherSlice*)&(un)), "std/bignum/module.ae", 1111);
            /* deferred */ {
                aether_unwind_forget_tok(_ae_dt50, (const void*)_ae_dfc50);
#line 1043 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(un));
            }
            /* deferred */ {
                aether_unwind_forget_tok(_ae_dt49, (const void*)_ae_dfc49);
#line 1036 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(vn));
            }
        }
    }
#line 1113 "std/bignum/module.ae"
aether_slice_free(aether_slice_take((AetherSlice*)&(u)), "std/bignum/module.ae", 1113);
#line 1114 "std/bignum/module.ae"
aether_slice_free(aether_slice_take((AetherSlice*)&(v)), "std/bignum/module.ae", 1114);
#line 1115 "std/bignum/module.ae"
AetherSlice qbe = bignum_mag_from_le(q, qlen);
    (void)qbe;
    void* _ae_dfc51[1] = { (void*)&qbe }; int _ae_dt51 = aether_slice_journal((const void*)_ae_dfc51, *(AetherSlice*)&qbe, _ae_defer_51);
    (void)_ae_dt51;
#line 1116 "std/bignum/module.ae"
AetherSlice rbe = bignum_mag_from_le(r, n);
    (void)rbe;
    void* _ae_dfc52[1] = { (void*)&rbe }; int _ae_dt52 = aether_slice_journal((const void*)_ae_dfc52, *(AetherSlice*)&rbe, _ae_defer_52);
    (void)_ae_dt52;
#line 1117 "std/bignum/module.ae"
aether_slice_free(aether_slice_take((AetherSlice*)&(q)), "std/bignum/module.ae", 1117);
#line 1118 "std/bignum/module.ae"
aether_slice_free(aether_slice_take((AetherSlice*)&(r)), "std/bignum/module.ae", 1118);
#line 1119 "std/bignum/module.ae"
    {
        _AE_AUTO(bignum_BN*) _eo11 = (bignum_bn_from_mag_checked(1, aether_slice_take((AetherSlice*)&(qbe)), qlen)); _tuple_ptr_ptr _builder_ret = (_tuple_ptr_ptr){_eo11, bignum_bn_from_mag_checked(1, aether_slice_take((AetherSlice*)&(rbe)), n)};
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt52, (const void*)_ae_dfc52);
#line 1116 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(rbe));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt51, (const void*)_ae_dfc51);
#line 1115 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(qbe));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt48, (const void*)_ae_dfc48);
#line 1013 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(r));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt47, (const void*)_ae_dfc47);
#line 1012 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(q));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt46, (const void*)_ae_dfc46);
#line 1010 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(v));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt45, (const void*)_ae_dfc45);
#line 1009 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(u));
        }
        return _builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt52, (const void*)_ae_dfc52);
#line 1116 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(rbe));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt51, (const void*)_ae_dfc51);
#line 1115 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(qbe));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt48, (const void*)_ae_dfc48);
#line 1013 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(r));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt47, (const void*)_ae_dfc47);
#line 1012 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(q));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt46, (const void*)_ae_dfc46);
#line 1010 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(v));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt45, (const void*)_ae_dfc45);
#line 1009 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(u));
    }
}

#line 1122 "std/bignum/module.ae"
static inline AETHER_MAYBE_UNUSED void* bignum_divide(void* a, void* b) {
#line 1123 "std/bignum/module.ae"
bignum_BN* bb = ((bignum_BN*)(b));
#line 1124 "std/bignum/module.ae"
if (bb->sign == 0) {
        {
#line 1125 "std/bignum/module.ae"
            {
                void* _builder_ret = bignum_bn_zero();
                return _builder_ret;
            }
        }
    }
#line 1127 "std/bignum/module.ae"
bignum_BN* ba = ((bignum_BN*)(a));
#line 1128 "std/bignum/module.ae"
if (ba->sign == 0) {
        {
#line 1129 "std/bignum/module.ae"
            {
                void* _builder_ret = bignum_bn_zero();
                return _builder_ret;
            }
        }
    }
#line 1131 "std/bignum/module.ae"
if (bignum_compare_mag(ba->mag, ba->len, bb->mag, bb->len) < 0) {
        {
#line 1132 "std/bignum/module.ae"
            {
                void* _builder_ret = bignum_bn_zero();
                return _builder_ret;
            }
        }
    }
#line 1134 "std/bignum/module.ae"
    _tuple_ptr_ptr _tup3 = bignum_mag_divmod_bn(ba->mag, ba->len, bb->mag, bb->len);
    void* q = _tup3._0;
    void* r = _tup3._1;
#line 1135 "std/bignum/module.ae"
bignum_free(r);
#line 1136 "std/bignum/module.ae"
bignum_BN* bq = ((bignum_BN*)(q));
#line 1137 "std/bignum/module.ae"
if (bq->sign != 0) {
        {
#line 1138 "std/bignum/module.ae"
if (ba->sign != bb->sign) {
                {
#line 1139 "std/bignum/module.ae"
(bq->sign = (-(1)));
                }
            }
        }
    }
#line 1142 "std/bignum/module.ae"
    {
        void* _builder_ret = q;
        return _builder_ret;
    }
}

#line 1145 "std/bignum/module.ae"
static inline AETHER_MAYBE_UNUSED void* bignum_remainder(void* a, void* b) {
#line 1146 "std/bignum/module.ae"
bignum_BN* bb = ((bignum_BN*)(b));
#line 1147 "std/bignum/module.ae"
if (bb->sign == 0) {
        {
#line 1148 "std/bignum/module.ae"
            {
                void* _builder_ret = bignum_bn_zero();
                return _builder_ret;
            }
        }
    }
#line 1150 "std/bignum/module.ae"
bignum_BN* ba = ((bignum_BN*)(a));
#line 1151 "std/bignum/module.ae"
if (ba->sign == 0) {
        {
#line 1152 "std/bignum/module.ae"
            {
                void* _builder_ret = bignum_bn_zero();
                return _builder_ret;
            }
        }
    }
#line 1154 "std/bignum/module.ae"
if (bignum_compare_mag(ba->mag, ba->len, bb->mag, bb->len) < 0) {
        {
#line 1155 "std/bignum/module.ae"
            {
                void* _builder_ret = bignum_clone(a);
                return _builder_ret;
            }
        }
    }
#line 1157 "std/bignum/module.ae"
    _tuple_ptr_ptr _tup4 = bignum_mag_divmod_bn(ba->mag, ba->len, bb->mag, bb->len);
    void* q = _tup4._0;
    void* r = _tup4._1;
#line 1158 "std/bignum/module.ae"
bignum_free(q);
#line 1159 "std/bignum/module.ae"
bignum_BN* br = ((bignum_BN*)(r));
#line 1160 "std/bignum/module.ae"
if (br->sign != 0) {
        {
#line 1162 "std/bignum/module.ae"
if (ba->sign < 0) {
                {
#line 1163 "std/bignum/module.ae"
(br->sign = (-(1)));
                }
            }
        }
    }
#line 1166 "std/bignum/module.ae"
    {
        void* _builder_ret = r;
        return _builder_ret;
    }
}

#line 2001 "std/bignum/module.ae"
static inline AETHER_MAYBE_UNUSED void bignum_free(void* n) {
#line 2002 "std/bignum/module.ae"
if (n == NULL) {
        {
#line 2003 "std/bignum/module.ae"
            return;
        }
    }
#line 2005 "std/bignum/module.ae"
bignum_BN* bn = ((bignum_BN*)(n));
#line 2006 "std/bignum/module.ae"
if (((int*)(bn->mag).ptr) != NULL) {
        {
#line 2007 "std/bignum/module.ae"
aether_slice_free(aether_slice_take((AetherSlice*)&(bn->mag)), "std/bignum/module.ae", 2007);
        }
    }
#line 2009 "std/bignum/module.ae"
free(n);
}

#line 2034 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED int64_t bignum_mag_divmod_small__aether_view(AetherSlice mag, int len, int64_t d) {
#line 2037 "std/bignum/module.ae"
int64_t rem = 0;
#line 2038 "std/bignum/module.ae"
int i = 0;
    int64_t cur = 0;
    int64_t q = 0;
while (i < len) {
        {
#line 2040 "std/bignum/module.ae"
cur = (((int64_t)(((uint64_t)(rem)) << 32)) | bignum_limb(mag, i));
#line 2041 "std/bignum/module.ae"
q = _ae_div_i64(cur, d, "division_by_zero: division by zero at " "std/bignum/module.ae" ":2041:17");
#line 2042 "std/bignum/module.ae"
rem = (cur - (q * d));
#line 2043 "std/bignum/module.ae"
((*(int*)aether_slice_view_at_w(mag, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 2043)) = q);
#line 2044 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 2046 "std/bignum/module.ae"
    {
        int64_t _builder_ret = rem;
        return _builder_ret;
    }
}

#line 2034 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED int64_t bignum_mag_divmod_small(AetherSlice mag, int len, int64_t d) {
    if (mag.len == AETHER_SLICE_UNBOUNDED) return bignum_mag_divmod_small__aether_view(mag, len, d);
#line 2037 "std/bignum/module.ae"
int64_t rem = 0;
#line 2038 "std/bignum/module.ae"
int i = 0;
    int64_t cur = 0;
    int64_t q = 0;
while (i < len) {
        {
#line 2040 "std/bignum/module.ae"
cur = (((int64_t)(((uint64_t)(rem)) << 32)) | bignum_limb(mag, i));
#line 2041 "std/bignum/module.ae"
q = _ae_div_i64(cur, d, "division_by_zero: division by zero at " "std/bignum/module.ae" ":2041:17");
#line 2042 "std/bignum/module.ae"
rem = (cur - (q * d));
#line 2043 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(mag, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 2043)) = q);
#line 2044 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 2046 "std/bignum/module.ae"
    {
        int64_t _builder_ret = rem;
        return _builder_ret;
    }
}

#line 2050 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED int bignum_mag_is_zero(AetherSlice mag, int len) {
#line 2051 "std/bignum/module.ae"
int i = 0;
while (i < len) {
        {
#line 2053 "std/bignum/module.ae"
if (bignum_limb(mag, i) != 0) {
                {
#line 2054 "std/bignum/module.ae"
                    {
                        int _builder_ret = 0;
                        return _builder_ret;
                    }
                }
            }
#line 2056 "std/bignum/module.ae"
i = (i + 1);
        }
    }
#line 2058 "std/bignum/module.ae"
    {
        int _builder_ret = 1;
        return _builder_ret;
    }
}

#line 2064 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED const char* bignum_to_decimal(void* n) {
#line 2065 "std/bignum/module.ae"
bignum_BN* bn = ((bignum_BN*)(n));
#line 2066 "std/bignum/module.ae"
if (bn->sign == 0) {
        {
#line 2067 "std/bignum/module.ae"
            {
                const char* _builder_ret = ((const char*)&_ae_slit_af63ad4c86019caf);
                return _builder_ret;
            }
        }
    }
#line 2071 "std/bignum/module.ae"
AetherSlice work = bignum_mag_clone(bn->mag, bn->len);
    (void)work;
    void* _ae_dfc53[1] = { (void*)&work }; int _ae_dt53 = aether_slice_journal((const void*)_ae_dfc53, *(AetherSlice*)&work, _ae_defer_53);
    (void)_ae_dt53;
#line 2072 "std/bignum/module.ae"
int len = bn->len;
#line 2076 "std/bignum/module.ae"
AetherSlice chunks = aether_slice_alloc((int64_t)(((bn->len * 2) + 2)), sizeof(int), NULL);
    (void)chunks;
    void* _ae_dfc54[1] = { (void*)&chunks }; int _ae_dt54 = aether_slice_journal((const void*)_ae_dfc54, *(AetherSlice*)&chunks, _ae_defer_54);
    (void)_ae_dt54;
#line 2077 "std/bignum/module.ae"
int count = 0;
    int64_t r = 0;
while (bignum_mag_is_zero(work, len) == 0) {
        {
#line 2079 "std/bignum/module.ae"
r = bignum_mag_divmod_small(work, len, 1000000000);
#line 2080 "std/bignum/module.ae"
((*(int*)aether_slice_at_w(chunks, (int64_t)(count), sizeof(int), "std/bignum/module.ae", 2080)) = r);
#line 2081 "std/bignum/module.ae"
count = (count + 1);
        }
    }
#line 2083 "std/bignum/module.ae"
aether_slice_free(aether_slice_take((AetherSlice*)&(work)), "std/bignum/module.ae", 2083);
#line 2085 "std/bignum/module.ae"
void* sb = strbuilder_new(((count * 9) + 2));
#line 2086 "std/bignum/module.ae"
if (bn->sign < 0) {
        {
#line 2087 "std/bignum/module.ae"
strbuilder_append_byte(sb, 45);
        }
    }
#line 2091 "std/bignum/module.ae"
int i = (count - 1);
    int64_t v = 0;
while (i >= 0) {
        {
#line 2093 "std/bignum/module.ae"
v = ((int64_t)(*(int*)aether_slice_at(chunks, (int64_t)(i), sizeof(int), "std/bignum/module.ae", 2093)) & 0xFFFFFFFF);
#line 2094 "std/bignum/module.ae"
if (i == (count - 1)) {
                {
#line 2095 "std/bignum/module.ae"
bignum_append_dec_nolead(sb, v);
                }
#line 2096 "std/bignum/module.ae"
            } else {
                {
#line 2097 "std/bignum/module.ae"
bignum_append_dec_padded(sb, v);
                }
            }
#line 2099 "std/bignum/module.ae"
i = (i - 1);
        }
    }
#line 2101 "std/bignum/module.ae"
aether_slice_free(aether_slice_take((AetherSlice*)&(chunks)), "std/bignum/module.ae", 2101);
#line 2102 "std/bignum/module.ae"
    {
        const char* _builder_ret = (const char*)(strbuilder_finish(sb));
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt54, (const void*)_ae_dfc54);
#line 2076 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(chunks));
        }
        /* deferred */ {
            aether_unwind_forget_tok(_ae_dt53, (const void*)_ae_dfc53);
#line 2071 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(work));
        }
        return _builder_ret;
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt54, (const void*)_ae_dfc54);
#line 2076 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(chunks));
    }
    /* deferred */ {
        aether_unwind_forget_tok(_ae_dt53, (const void*)_ae_dfc53);
#line 2071 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(work));
    }
}

#line 2106 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED void bignum_append_dec_padded(void* sb, int64_t v) {
#line 2107 "std/bignum/module.ae"
int div = 100000000;
#line 2108 "std/bignum/module.ae"
int64_t x = v;
while (div > 0) {
        {
#line 2110 "std/bignum/module.ae"
strbuilder_append_byte(sb, ((int64_t)48 + _ae_div_i64(x, div, "division_by_zero: division by zero at " "std/bignum/module.ae" ":2110:44")));
#line 2111 "std/bignum/module.ae"
x = (x - (_ae_div_i64(x, div, "division_by_zero: division by zero at " "std/bignum/module.ae" ":2111:20") * (int64_t)div));
#line 2112 "std/bignum/module.ae"
div = (div / 10);
        }
    }
}

#line 2117 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED void bignum_append_dec_nolead(void* sb, int64_t v) {
#line 2118 "std/bignum/module.ae"
if (v == 0) {
        {
#line 2119 "std/bignum/module.ae"
strbuilder_append_byte(sb, 48);
#line 2120 "std/bignum/module.ae"
            return;
        }
    }
#line 2122 "std/bignum/module.ae"
int div = 1;
while (_ae_div_i64(v, div, "division_by_zero: division by zero at " "std/bignum/module.ae" ":2123:13") >= 10) {
        {
#line 2124 "std/bignum/module.ae"
div = (div * 10);
        }
    }
#line 2126 "std/bignum/module.ae"
int64_t x = v;
while (div > 0) {
        {
#line 2128 "std/bignum/module.ae"
strbuilder_append_byte(sb, ((int64_t)48 + _ae_div_i64(x, div, "division_by_zero: division by zero at " "std/bignum/module.ae" ":2128:44")));
#line 2129 "std/bignum/module.ae"
x = (x - (_ae_div_i64(x, div, "division_by_zero: division by zero at " "std/bignum/module.ae" ":2129:20") * (int64_t)div));
#line 2130 "std/bignum/module.ae"
div = (div / 10);
        }
    }
}

#line 2141 "std/bignum/module.ae"
static AETHER_MAYBE_UNUSED _tuple_ptr_string bignum_from_decimal(const char* s) {
#line 2142 "std/bignum/module.ae"
int n = aether_string_length_inline(s);
#line 2143 "std/bignum/module.ae"
if (n == 0) {
        {
#line 2144 "std/bignum/module.ae"
            {
                _tuple_ptr_string _builder_ret = (_tuple_ptr_string){NULL, ((const char*)&_ae_slit_8b94d91efca6bc76)};
                return _builder_ret;
            }
        }
    }
#line 2146 "std/bignum/module.ae"
int neg = 0;
#line 2147 "std/bignum/module.ae"
int start = 0;
#line 2148 "std/bignum/module.ae"
if (aether_string_char_at_inline(s, 0) == 45) {
        {
#line 2149 "std/bignum/module.ae"
neg = 1;
#line 2150 "std/bignum/module.ae"
start = 1;
#line 2151 "std/bignum/module.ae"
if (n == 1) {
                {
#line 2152 "std/bignum/module.ae"
                    {
                        _tuple_ptr_string _builder_ret = (_tuple_ptr_string){NULL, ((const char*)&_ae_slit_98cdd83cf9454e49)};
                        return _builder_ret;
                    }
                }
            }
        }
    }
#line 2156 "std/bignum/module.ae"
void* acc = bignum_from_int(0);
#line 2157 "std/bignum/module.ae"
int i = start;
    int acc_digits = 0;
    int chunk = 0;
    int c = 0;
    int scale = 0;
    int k = 0;
    void* scale_bn = NULL;
    void* scaled = NULL;
    void* chunk_bn = NULL;
while (i < n) {
        {
#line 2160 "std/bignum/module.ae"
acc_digits = 0;
#line 2161 "std/bignum/module.ae"
chunk = 0;
while ((i < n) && (acc_digits < 9)) {
                {
#line 2163 "std/bignum/module.ae"
c = aether_string_char_at_inline(s, i);
#line 2164 "std/bignum/module.ae"
if ((c < 48) || (c > 57)) {
                        {
#line 2165 "std/bignum/module.ae"
bignum_free(acc);
#line 2166 "std/bignum/module.ae"
                            {
                                _tuple_ptr_string _builder_ret = (_tuple_ptr_string){NULL, ((const char*)&_ae_slit_570a9a9bbd8346fe)};
                                return _builder_ret;
                            }
                        }
                    }
#line 2168 "std/bignum/module.ae"
chunk = ((chunk * 10) + (c - 48));
#line 2169 "std/bignum/module.ae"
acc_digits = (acc_digits + 1);
#line 2170 "std/bignum/module.ae"
i = (i + 1);
                }
            }
#line 2174 "std/bignum/module.ae"
scale = 1;
#line 2175 "std/bignum/module.ae"
k = 0;
while (k < acc_digits) {
                {
#line 2177 "std/bignum/module.ae"
scale = (scale * 10);
#line 2178 "std/bignum/module.ae"
k = (k + 1);
                }
            }
#line 2180 "std/bignum/module.ae"
scale_bn = bignum_from_int(scale);
#line 2181 "std/bignum/module.ae"
scaled = bignum_multiply(acc, scale_bn);
#line 2182 "std/bignum/module.ae"
bignum_free(scale_bn);
#line 2183 "std/bignum/module.ae"
bignum_free(acc);
#line 2184 "std/bignum/module.ae"
chunk_bn = bignum_from_int(chunk);
#line 2185 "std/bignum/module.ae"
acc = bignum_add(scaled, chunk_bn);
#line 2186 "std/bignum/module.ae"
bignum_free(scaled);
#line 2187 "std/bignum/module.ae"
bignum_free(chunk_bn);
        }
    }
#line 2189 "std/bignum/module.ae"
if (neg == 1) {
        {
#line 2190 "std/bignum/module.ae"
void* neg_acc = bignum_negate(acc);
#line 2191 "std/bignum/module.ae"
bignum_free(acc);
#line 2192 "std/bignum/module.ae"
            {
                _tuple_ptr_string _builder_ret = (_tuple_ptr_string){neg_acc, ((const char*)&_ae_slit_cbf29ce484222325)};
                return _builder_ret;
            }
        }
    }
#line 2194 "std/bignum/module.ae"
    {
        _tuple_ptr_string _builder_ret = (_tuple_ptr_string){acc, ((const char*)&_ae_slit_cbf29ce484222325)};
        return _builder_ret;
    }
}

#line 526 "std/string/module.ae"
static inline AETHER_MAYBE_UNUSED const char* ae_string_join(StringSeq* s, const char* sep) {
#line 527 "std/string/module.ae"
    {
        const char* _builder_ret = (const char*)(aether_string_adopt(string_seq_join(s, sep)));
        return _builder_ret;
    }
}

#line 908 "std/string/module.ae"
static AETHER_MAYBE_UNUSED StringSeq* string_seq_from_strings__aether_view(AetherSlice items) {
#line 909 "std/string/module.ae"
    StringSeq* s = string_seq_empty();
    aether_unwind_track((const void*)&s, _aether_seq_drop_unwind);
#line 910 "std/string/module.ae"
int i = ((aether_slice_len_int(items)) - 1);
while (i >= 0) {
        {
#line 912 "std/string/module.ae"
            { StringSeq* _ae_old = s; s = string_seq_cons_adopt((aether_uniform_heap_str((const char*)((*(const char**)aether_slice_view_at(items, (int64_t)(i), sizeof(const char*)))), 0)), string_seq_retain(s));
    string_seq_free(_ae_old); _ae_old = (StringSeq*)0;
            }
#line 913 "std/string/module.ae"
i = (i - 1);
        }
    }
#line 915 "std/string/module.ae"
    {
        StringSeq* _builder_ret = string_seq_retain(s);
        aether_unwind_forget((const void*)&s);
        /* deferred */
    string_seq_free((*(StringSeq**)&s)); (*(StringSeq**)&s) = (StringSeq*)0;
        return _builder_ret;
    }
    aether_unwind_forget((const void*)&s);
    /* deferred */
    string_seq_free((*(StringSeq**)&s)); (*(StringSeq**)&s) = (StringSeq*)0;
}

#line 908 "std/string/module.ae"
static AETHER_MAYBE_UNUSED StringSeq* string_seq_from_strings(AetherSlice items) {
    if (items.len == AETHER_SLICE_UNBOUNDED) return string_seq_from_strings__aether_view(items);
#line 909 "std/string/module.ae"
    StringSeq* s = string_seq_empty();
    aether_unwind_track((const void*)&s, _aether_seq_drop_unwind);
#line 910 "std/string/module.ae"
int i = ((aether_slice_len_int(items)) - 1);
while (i >= 0) {
        {
#line 912 "std/string/module.ae"
            { StringSeq* _ae_old = s; s = string_seq_cons_adopt((aether_uniform_heap_str((const char*)((*(const char**)aether_slice_at(items, (int64_t)(i), sizeof(const char*), "std/string/module.ae", 912))), 0)), string_seq_retain(s));
    string_seq_free(_ae_old); _ae_old = (StringSeq*)0;
            }
#line 913 "std/string/module.ae"
i = (i - 1);
        }
    }
#line 915 "std/string/module.ae"
    {
        StringSeq* _builder_ret = string_seq_retain(s);
        aether_unwind_forget((const void*)&s);
        /* deferred */
    string_seq_free((*(StringSeq**)&s)); (*(StringSeq**)&s) = (StringSeq*)0;
        return _builder_ret;
    }
    aether_unwind_forget((const void*)&s);
    /* deferred */
    string_seq_free((*(StringSeq**)&s)); (*(StringSeq**)&s) = (StringSeq*)0;
}

#line 56 "std/bits/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t bits_lsr64(int64_t x, int n) {
#line 57 "std/bits/module.ae"
    {
        int64_t _builder_ret = aether_bits_lsr64(x, n);
        return _builder_ret;
    }
}

#line 84 "std/bits/module.ae"
static inline AETHER_MAYBE_UNUSED int bits_clz32(int x) {
#line 85 "std/bits/module.ae"
    {
        int _builder_ret = aether_bits_clz32(x);
        return _builder_ret;
    }
}

#line 98 "std/bits/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t bits_udiv64(int64_t a, int64_t b) {
#line 99 "std/bits/module.ae"
    {
        int64_t _builder_ret = aether_bits_udiv64(a, b);
        return _builder_ret;
    }
}

#line 101 "std/bits/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t bits_urem64(int64_t a, int64_t b) {
#line 102 "std/bits/module.ae"
    {
        int64_t _builder_ret = aether_bits_urem64(a, b);
        return _builder_ret;
    }
}

#line 106 "std/bits/module.ae"
static inline AETHER_MAYBE_UNUSED int bits_ucmp64(int64_t a, int64_t b) {
#line 107 "std/bits/module.ae"
    {
        int _builder_ret = aether_bits_ucmp64(a, b);
        return _builder_ret;
    }
}

#line 119 "std/bits/module.ae"
static inline AETHER_MAYBE_UNUSED int64_t bits_wrapping_mul64(int64_t a, int64_t b) {
#line 120 "std/bits/module.ae"
    {
        int64_t _builder_ret = aether_bits_wrapping_mul64(a, b);
        return _builder_ret;
    }
}

#line 70 "std/strbuilder/module.ae"
static inline AETHER_MAYBE_UNUSED void* strbuilder_new(int cap_hint) {
#line 71 "std/strbuilder/module.ae"
    {
        void* _builder_ret = aether_strbuilder_new(cap_hint);
        return _builder_ret;
    }
}

#line 105 "std/strbuilder/module.ae"
static inline AETHER_MAYBE_UNUSED int strbuilder_append_byte(void* b, int c) {
#line 106 "std/strbuilder/module.ae"
    {
        int _builder_ret = aether_strbuilder_append_byte(b, c);
        return _builder_ret;
    }
}

#line 193 "std/strbuilder/module.ae"
static inline AETHER_MAYBE_UNUSED const char* strbuilder_finish(void* b) {
#line 194 "std/strbuilder/module.ae"
    {
        const char* _builder_ret = (const char*)(aether_string_adopt(aether_strbuilder_finish(b)));
        return _builder_ret;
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
    
    const char* text = NULL;
    aether_unwind_track_str_place((const void*)&text, NULL);
    void* n = NULL;
    int _aeo_n = aether_unwind_track_owned_place((const void*)&n, _ae_owned_drop_bignum_free);
StringSeq* _ae_cat0 = {0};     {
#line 43 "examples/08-rosetta/25-prime-decomposition.ae"
        {
const char* _fi_xs_0[4] = {((const char*)&_ae_slit_07f89407b4ba0c0a), ((const char*)&_ae_slit_ec75ca32794b12a7), ((const char*)&_ae_slit_9af1e709d1def473), ((const char*)&_ae_slit_4894feee80e0f9e7)};
            (void)_fi_xs_0;
            (void)_fi_xs_0;
int64_t _fi_n_0 = (4);
            (void)_fi_n_0;
            {
int64_t _fi_i_0 = 0;
                (void)_fi_i_0;
                for (; (_fi_i_0 < _fi_n_0); (++(_fi_i_0))) {
                    {
{ const char* _ae_new = aether_uniform_heap_str((const char*)(_fi_xs_0[aether_array_index((int64_t)(_fi_i_0), 4, "examples/08-rosetta/25-prime-decomposition.ae", 43)]), 0); const char* _tmp_old = text; text = _ae_new; aether_heap_str_free(_tmp_old); }
#line 44 "examples/08-rosetta/25-prime-decomposition.ae"
                        _tuple_ptr_string _tup5 = bignum_from_decimal(text);
                        void* parsed = _tup5._0;
                        if (_tup5._1) aether_heap_str_free(_tup5._1);
#line 45 "examples/08-rosetta/25-prime-decomposition.ae"
                        { void* _ae_on = (void*)(((void*)(parsed))); void* _ae_oo = n; n = _ae_on; if (_ae_oo) bignum_free(_ae_oo); }
#line 46 "examples/08-rosetta/25-prime-decomposition.ae"
AetherSlice factors = decompose(n);
                        (void)factors;
                        void* _ae_dfc55[1] = { (void*)&factors }; int _ae_dt55 = aether_slice_journal((const void*)_ae_dfc55, *(AetherSlice*)&factors, _ae_defer_55);
                        (void)_ae_dt55;
#line 47 "examples/08-rosetta/25-prime-decomposition.ae"
{ const char* _ad_0 = (const char*)(text); const char* _ad_1 = (const char*)(ae_string_join((aether_unwind_track((const void*)&_ae_cat0, _aether_seq_drop_unwind), string_seq_free(_ae_cat0), _ae_cat0 = string_seq_from_strings(factors), _ae_cat0), ((const char*)&_ae_slit_c38ed617ce95df3d))); _aether_interp_print("%s = %s\n", (const void*)(_ad_0), (const void*)(_ad_1)); aether_heap_str_free(_ad_1); };
                        aether_unwind_forget((const void*)&_ae_cat0);
                        /* deferred */
    string_seq_free((*(StringSeq**)&_ae_cat0)); (*(StringSeq**)&_ae_cat0) = (StringSeq*)0;
                        /* deferred */ {
                            aether_unwind_forget_tok(_ae_dt55, (const void*)_ae_dfc55);
#line 46 "examples/08-rosetta/25-prime-decomposition.ae"
aether_slice_release((AetherSlice*)&(factors));
                        }
                    }
                }
            }
        }
    }
    /* deferred */ if (_aeo_n) aether_unwind_forget((const void*)&n); if (n) { bignum_free((void*)n); n = NULL; }
    /* deferred */ aether_unwind_forget((const void*)&text); aether_heap_str_free(text); text = NULL;
    return aether_main_status(0);
}

// Deferred statements a panic runs (#2923)
static void _ae_defer_0(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice factors; memcpy(&factors, _c[0], sizeof(factors));
#line 19 "examples/08-rosetta/25-prime-decomposition.ae"
aether_slice_release((AetherSlice*)&(factors));
    memcpy(_c[0], &factors, sizeof(factors));
}
static void _ae_defer_1(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice mag; memcpy(&mag, _c[0], sizeof(mag));
aether_slice_release((AetherSlice*)&(mag));
    memcpy(_c[0], &mag, sizeof(mag));
}
static void _ae_defer_2(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice mag; memcpy(&mag, _c[0], sizeof(mag));
aether_slice_release((AetherSlice*)&(mag));
    memcpy(_c[0], &mag, sizeof(mag));
}
static void _ae_defer_3(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice nm; memcpy(&nm, _c[0], sizeof(nm));
#line 121 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(nm));
    memcpy(_c[0], &nm, sizeof(nm));
}
static void _ae_defer_4(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice mag; memcpy(&mag, _c[0], sizeof(mag));
aether_slice_release((AetherSlice*)&(mag));
    memcpy(_c[0], &mag, sizeof(mag));
}
static void _ae_defer_5(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice nm; memcpy(&nm, _c[0], sizeof(nm));
#line 121 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(nm));
    memcpy(_c[0], &nm, sizeof(nm));
}
static void _ae_defer_6(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice nm; memcpy(&nm, _c[0], sizeof(nm));
#line 133 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(nm));
    memcpy(_c[0], &nm, sizeof(nm));
}
static void _ae_defer_7(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice nm; memcpy(&nm, _c[0], sizeof(nm));
#line 133 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(nm));
    memcpy(_c[0], &nm, sizeof(nm));
}
static void _ae_defer_8(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice mag; memcpy(&mag, _c[0], sizeof(mag));
#line 344 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(mag));
    memcpy(_c[0], &mag, sizeof(mag));
}
static void _ae_defer_9(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice mag; memcpy(&mag, _c[0], sizeof(mag));
#line 349 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(mag));
    memcpy(_c[0], &mag, sizeof(mag));
}
static void _ae_defer_10(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice res; memcpy(&res, _c[0], sizeof(res));
#line 498 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(res));
    memcpy(_c[0], &res, sizeof(res));
}
static void _ae_defer_11(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice res; memcpy(&res, _c[0], sizeof(res));
#line 526 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(res));
    memcpy(_c[0], &res, sizeof(res));
}
static void _ae_defer_12(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice mag; memcpy(&mag, _c[0], sizeof(mag));
#line 567 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(mag));
    memcpy(_c[0], &mag, sizeof(mag));
}
static void _ae_defer_13(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice mag; memcpy(&mag, _c[0], sizeof(mag));
#line 576 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(mag));
    memcpy(_c[0], &mag, sizeof(mag));
}
static void _ae_defer_14(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice mag; memcpy(&mag, _c[0], sizeof(mag));
#line 579 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(mag));
    memcpy(_c[0], &mag, sizeof(mag));
}
static void _ae_defer_15(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice out; memcpy(&out, _c[0], sizeof(out));
#line 686 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(out));
    memcpy(_c[0], &out, sizeof(out));
}
static void _ae_defer_16(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice out; memcpy(&out, _c[0], sizeof(out));
#line 686 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(out));
    memcpy(_c[0], &out, sizeof(out));
}
static void _ae_defer_17(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice out; memcpy(&out, _c[0], sizeof(out));
#line 698 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(out));
    memcpy(_c[0], &out, sizeof(out));
}
static void _ae_defer_18(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice out; memcpy(&out, _c[0], sizeof(out));
#line 698 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(out));
    memcpy(_c[0], &out, sizeof(out));
}
static void _ae_defer_19(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice res; memcpy(&res, _c[0], sizeof(res));
#line 720 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(res));
    memcpy(_c[0], &res, sizeof(res));
}
static void _ae_defer_20(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice xl; memcpy(&xl, _c[0], sizeof(xl));
#line 794 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(xl));
    memcpy(_c[0], &xl, sizeof(xl));
}
static void _ae_defer_21(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice yl; memcpy(&yl, _c[0], sizeof(yl));
#line 800 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(yl));
    memcpy(_c[0], &yl, sizeof(yl));
}
static void _ae_defer_22(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice xh; memcpy(&xh, _c[0], sizeof(xh));
#line 807 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(xh));
    memcpy(_c[0], &xh, sizeof(xh));
}
static void _ae_defer_23(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice yh; memcpy(&yh, _c[0], sizeof(yh));
#line 813 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(yh));
    memcpy(_c[0], &yh, sizeof(yh));
}
static void _ae_defer_24(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice z0; memcpy(&z0, _c[0], sizeof(z0));
#line 821 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(z0));
    memcpy(_c[0], &z0, sizeof(z0));
}
static void _ae_defer_25(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice z2; memcpy(&z2, _c[0], sizeof(z2));
#line 822 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(z2));
    memcpy(_c[0], &z2, sizeof(z2));
}
static void _ae_defer_26(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice sx; memcpy(&sx, _c[0], sizeof(sx));
#line 830 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(sx));
    memcpy(_c[0], &sx, sizeof(sx));
}
static void _ae_defer_27(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice sy; memcpy(&sy, _c[0], sizeof(sy));
#line 843 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(sy));
    memcpy(_c[0], &sy, sizeof(sy));
}
static void _ae_defer_28(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice z1; memcpy(&z1, _c[0], sizeof(z1));
#line 852 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(z1));
    memcpy(_c[0], &z1, sizeof(z1));
}
static void _ae_defer_29(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice res; memcpy(&res, _c[0], sizeof(res));
#line 859 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(res));
    memcpy(_c[0], &res, sizeof(res));
}
static void _ae_defer_30(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice xl; memcpy(&xl, _c[0], sizeof(xl));
#line 794 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(xl));
    memcpy(_c[0], &xl, sizeof(xl));
}
static void _ae_defer_31(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice yl; memcpy(&yl, _c[0], sizeof(yl));
#line 800 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(yl));
    memcpy(_c[0], &yl, sizeof(yl));
}
static void _ae_defer_32(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice xh; memcpy(&xh, _c[0], sizeof(xh));
#line 807 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(xh));
    memcpy(_c[0], &xh, sizeof(xh));
}
static void _ae_defer_33(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice yh; memcpy(&yh, _c[0], sizeof(yh));
#line 813 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(yh));
    memcpy(_c[0], &yh, sizeof(yh));
}
static void _ae_defer_34(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice z0; memcpy(&z0, _c[0], sizeof(z0));
#line 821 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(z0));
    memcpy(_c[0], &z0, sizeof(z0));
}
static void _ae_defer_35(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice z2; memcpy(&z2, _c[0], sizeof(z2));
#line 822 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(z2));
    memcpy(_c[0], &z2, sizeof(z2));
}
static void _ae_defer_36(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice sx; memcpy(&sx, _c[0], sizeof(sx));
#line 830 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(sx));
    memcpy(_c[0], &sx, sizeof(sx));
}
static void _ae_defer_37(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice sy; memcpy(&sy, _c[0], sizeof(sy));
#line 843 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(sy));
    memcpy(_c[0], &sy, sizeof(sy));
}
static void _ae_defer_38(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice z1; memcpy(&z1, _c[0], sizeof(z1));
#line 852 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(z1));
    memcpy(_c[0], &z1, sizeof(z1));
}
static void _ae_defer_39(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice res; memcpy(&res, _c[0], sizeof(res));
#line 859 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(res));
    memcpy(_c[0], &res, sizeof(res));
}
static void _ae_defer_40(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice xle; memcpy(&xle, _c[0], sizeof(xle));
#line 937 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(xle));
    memcpy(_c[0], &xle, sizeof(xle));
}
static void _ae_defer_41(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice yle; memcpy(&yle, _c[0], sizeof(yle));
#line 938 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(yle));
    memcpy(_c[0], &yle, sizeof(yle));
}
static void _ae_defer_42(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice zle; memcpy(&zle, _c[0], sizeof(zle));
#line 939 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(zle));
    memcpy(_c[0], &zle, sizeof(zle));
}
static void _ae_defer_43(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice res; memcpy(&res, _c[0], sizeof(res));
#line 941 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(res));
    memcpy(_c[0], &res, sizeof(res));
}
static void _ae_defer_44(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice res; memcpy(&res, _c[0], sizeof(res));
#line 946 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(res));
    memcpy(_c[0], &res, sizeof(res));
}
static void _ae_defer_45(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice u; memcpy(&u, _c[0], sizeof(u));
#line 1009 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(u));
    memcpy(_c[0], &u, sizeof(u));
}
static void _ae_defer_46(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice v; memcpy(&v, _c[0], sizeof(v));
#line 1010 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(v));
    memcpy(_c[0], &v, sizeof(v));
}
static void _ae_defer_47(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice q; memcpy(&q, _c[0], sizeof(q));
#line 1012 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(q));
    memcpy(_c[0], &q, sizeof(q));
}
static void _ae_defer_48(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice r; memcpy(&r, _c[0], sizeof(r));
#line 1013 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(r));
    memcpy(_c[0], &r, sizeof(r));
}
static void _ae_defer_49(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice vn; memcpy(&vn, _c[0], sizeof(vn));
#line 1036 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(vn));
    memcpy(_c[0], &vn, sizeof(vn));
}
static void _ae_defer_50(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice un; memcpy(&un, _c[0], sizeof(un));
#line 1043 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(un));
    memcpy(_c[0], &un, sizeof(un));
}
static void _ae_defer_51(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice qbe; memcpy(&qbe, _c[0], sizeof(qbe));
#line 1115 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(qbe));
    memcpy(_c[0], &qbe, sizeof(qbe));
}
static void _ae_defer_52(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice rbe; memcpy(&rbe, _c[0], sizeof(rbe));
#line 1116 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(rbe));
    memcpy(_c[0], &rbe, sizeof(rbe));
}
static void _ae_defer_53(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice work; memcpy(&work, _c[0], sizeof(work));
#line 2071 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(work));
    memcpy(_c[0], &work, sizeof(work));
}
static void _ae_defer_54(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice chunks; memcpy(&chunks, _c[0], sizeof(chunks));
#line 2076 "std/bignum/module.ae"
aether_slice_release((AetherSlice*)&(chunks));
    memcpy(_c[0], &chunks, sizeof(chunks));
}
static void _ae_defer_55(const void* _p) {
    void* const* _c = (void* const*)_p; (void)_c;
    AetherSlice factors; memcpy(&factors, _c[0], sizeof(factors));
#line 46 "examples/08-rosetta/25-prime-decomposition.ae"
aether_slice_release((AetherSlice*)&(factors));
    memcpy(_c[0], &factors, sizeof(factors));
}

// The drops of owned places a panic runs (#3413)
static void _ae_owned_drop_bignum_free(void* _p) { bignum_free((void*)_p); }
