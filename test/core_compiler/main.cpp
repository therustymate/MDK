#include <cstdio>
#include "../../dist/mdk.hpp"

// Compile-time compiler check
#if MDK_COMPILER == MDK_COMPILER_UNKNOWN
    #error Unsupported compiler
#endif

#if MDK_COMPILER == MDK_COMPILER_MSVC
    // MSVC-specific implementation
#elif MDK_COMPILER == MDK_COMPILER_GCC
    // GCC-specific implementation
#elif MDK_COMPILER == MDK_COMPILER_CLANG
    // Clang-specific implementation
#endif

// C++ interface
constexpr auto compiler = mdk::compiler();

static_assert(
    compiler.type != mdk::CompilerType::Unknown,
    "Unsupported compiler"
);

constexpr const char* name = mdk::compiler_name();

int main() {
    printf("COMPILER NAME:     %s\n", compiler.name);
    printf("COMPILER VERSION:  %u.%u.%u\n",
        compiler.major,
        compiler.minor,
        compiler.patch
    );

    printf("COMPILER ID:       %u\n",
        static_cast<unsigned>(compiler.type)
    );

    printf("COMPILER ENCODED:  0x%016llX\n", compiler.encode());

    return 0;
}