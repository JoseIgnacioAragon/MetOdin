#include "metaprogram.cpp"
enum RunResultKind : u8 {
	RunResult_None,
	RunResult_Value,
	RunResult_Code,
};

#if defined(_MSC_VER)
#define RUN_NOINLINE __declspec(noinline)
#else
#define RUN_NOINLINE __attribute__((noinline))
#endif

#if defined(GB_SYSTEM_WINDOWS) || (defined(GB_SYSTEM_LINUX) && defined(GB_ARCH_64_BIT))
#if defined(GB_SYSTEM_LINUX)
#include <sys/mman.h>
#include <dlfcn.h>
#include <pthread.h>
#include <setjmp.h>
#include <signal.h>
#include <cpuid.h>

#if !defined(__forceinline)
#define __forceinline __attribute__((always_inline)) inline
#endif
#if !defined(__assume)
#define __assume(x) do { if (!(x)) __builtin_unreachable(); } while (0)
#endif

static inline u16 _byteswap_ushort(u16 x) { return __builtin_bswap16(x); }
static inline u32 _byteswap_ulong(u32 x) { return __builtin_bswap32(x); }
static inline u64 _byteswap_uint64(u64 x) { return __builtin_bswap64(x); }
static inline u64 __popcnt64(u64 x) { return cast(u64)__builtin_popcountll(x); }

static inline unsigned char _BitScanForward64(unsigned long *index, u64 mask) {
	if (mask == 0) return 0;
	*index = cast(unsigned long)__builtin_ctzll(mask);
	return 1;
}

static inline unsigned char _BitScanReverse64(unsigned long *index, u64 mask) {
	if (mask == 0) return 0;
	*index = cast(unsigned long)(63 - __builtin_clzll(mask));
	return 1;
}

static inline u64 _umul128(u64 a, u64 b, u64 *hi) {
	unsigned __int128 r = cast(unsigned __int128)a * cast(unsigned __int128)b;
	*hi = cast(u64)(r >> 64);
	return cast(u64)r;
}

static inline i64 _mul128(i64 a, i64 b, i64 *hi) {
	__int128 r = cast(__int128)a * cast(__int128)b;
	*hi = cast(i64)(r >> 64);
	return cast(i64)r;
}

#define PF_COMPARE_EXCHANGE128 14
static inline bool IsProcessorFeaturePresent(int feature) {
	if (feature == PF_COMPARE_EXCHANGE128) {
		unsigned int eax = 0, ebx = 0, ecx = 0, edx = 0;
		if (__get_cpuid(1, &eax, &ebx, &ecx, &edx)) {
			return (ecx & (1u << 13)) != 0;
		}
	}
	return false;
}
#endif
#include "run_interpreter.cpp"
#include "run_bytecode.cpp"
#include "run_declarations.cpp"
#include "run_lane_group.cpp"
#else
gb_internal bool run_interpret(Ast *, Type *, RunResultKind, Ast *site, String *) {
	error(site, "#run and #insert are only supported on Windows and Linux x86-64");
	return false;
}
#endif

#include "run.cpp"


struct lbModule;
gb_internal LLVMValueRef run_emit_struct_field_attributes(lbModule *m, Type *type);
gb_internal LLVMValueRef run_emit_enum_field_attributes(lbModule *m, Type *type);
