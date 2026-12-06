#pragma once

#define MDK_COMPILER_UNKNOWN       0
#define MDK_COMPILER_MSVC          1
#define MDK_COMPILER_GCC           2
#define MDK_COMPILER_CLANG         3
#define MDK_COMPILER_APPLE_CLANG   4
#define MDK_COMPILER_INTEL         5
#define MDK_COMPILER_INTEL_LLVM    6

#if defined(__INTEL_LLVM_COMPILER)

    #define MDK_COMPILER MDK_COMPILER_INTEL_LLVM
    #define MDK_COMPILER_NAME "Intel LLVM"
    #define MDK_COMPILER_VERSION_MAJOR (__INTEL_LLVM_COMPILER / 10000)
    #define MDK_COMPILER_VERSION_MINOR (__INTEL_LLVM_COMPILER / 100 % 100)
    #define MDK_COMPILER_VERSION_PATCH (__INTEL_LLVM_COMPILER % 100)

#elif defined(__INTEL_COMPILER)

    #define MDK_COMPILER MDK_COMPILER_INTEL
    #define MDK_COMPILER_NAME "Intel Classic"

    #if __INTEL_COMPILER >= 2021
        #define MDK_COMPILER_VERSION_MAJOR __INTEL_COMPILER
        #define MDK_COMPILER_VERSION_MINOR __INTEL_COMPILER_UPDATE
        #define MDK_COMPILER_VERSION_PATCH 0
    #else
        #define MDK_COMPILER_VERSION_MAJOR (__INTEL_COMPILER / 100)
        #define MDK_COMPILER_VERSION_MINOR (__INTEL_COMPILER / 10 % 10)
        #define MDK_COMPILER_VERSION_PATCH (__INTEL_COMPILER % 10)
    #endif

#elif defined(__clang__) && defined(__apple_build_version__)

    #define MDK_COMPILER MDK_COMPILER_APPLE_CLANG
    #define MDK_COMPILER_NAME "Apple Clang"
    #define MDK_COMPILER_VERSION_MAJOR __clang_major__
    #define MDK_COMPILER_VERSION_MINOR __clang_minor__
    #define MDK_COMPILER_VERSION_PATCH __clang_patchlevel__

#elif defined(__clang__)

    #define MDK_COMPILER MDK_COMPILER_CLANG
    #define MDK_COMPILER_NAME "Clang"
    #define MDK_COMPILER_VERSION_MAJOR __clang_major__
    #define MDK_COMPILER_VERSION_MINOR __clang_minor__
    #define MDK_COMPILER_VERSION_PATCH __clang_patchlevel__

#elif defined(_MSC_VER)

    #define MDK_COMPILER MDK_COMPILER_MSVC
    #define MDK_COMPILER_NAME "MSVC"
    #define MDK_COMPILER_VERSION_MAJOR (_MSC_VER / 100)
    #define MDK_COMPILER_VERSION_MINOR (_MSC_VER % 100)
    #define MDK_COMPILER_VERSION_PATCH (_MSC_FULL_VER % 100000)

#elif defined(__GNUC__)

    #define MDK_COMPILER MDK_COMPILER_GCC
    #define MDK_COMPILER_NAME "GCC"
    #define MDK_COMPILER_VERSION_MAJOR __GNUC__
    #define MDK_COMPILER_VERSION_MINOR __GNUC_MINOR__
    #define MDK_COMPILER_VERSION_PATCH __GNUC_PATCHLEVEL__

#else

    #define MDK_COMPILER MDK_COMPILER_UNKNOWN
    #define MDK_COMPILER_NAME "Unknown"
    #define MDK_COMPILER_VERSION_MAJOR 0
    #define MDK_COMPILER_VERSION_MINOR 0
    #define MDK_COMPILER_VERSION_PATCH 0

#endif

#define MDK_COMPILER_VERSION_ENCODE(major, minor, patch) \
    ((((major) + 0ULL) << 48) | \
     (((minor) + 0ULL) << 32) | \
      ((patch) + 0ULL))

#define MDK_COMPILER_VERSION_NUMBER \
    MDK_COMPILER_VERSION_ENCODE( \
        MDK_COMPILER_VERSION_MAJOR, \
        MDK_COMPILER_VERSION_MINOR, \
        MDK_COMPILER_VERSION_PATCH \
    )

namespace mdk {

    enum class CompilerType : unsigned {
        Unknown    = MDK_COMPILER_UNKNOWN,
        MSVC       = MDK_COMPILER_MSVC,
        GCC        = MDK_COMPILER_GCC,
        Clang      = MDK_COMPILER_CLANG,
        AppleClang = MDK_COMPILER_APPLE_CLANG,
        Intel      = MDK_COMPILER_INTEL,
        IntelLLVM  = MDK_COMPILER_INTEL_LLVM
    };

    struct Compiler {
        CompilerType type;
        const char* name;

        unsigned major;
        unsigned minor;
        unsigned patch;

        constexpr Compiler(
            CompilerType type,
            const char* name,
            unsigned major,
            unsigned minor,
            unsigned patch
        ) noexcept
            : type(type),
              name(name),
              major(major),
              minor(minor),
              patch(patch) {}

        constexpr unsigned long long encode() const noexcept {
            return MDK_COMPILER_VERSION_ENCODE(
                major,
                minor,
                patch
            );
        }
    };

    [[nodiscard]]
    constexpr Compiler compiler() noexcept {
        return Compiler(
            static_cast<CompilerType>(MDK_COMPILER),
            MDK_COMPILER_NAME,
            MDK_COMPILER_VERSION_MAJOR,
            MDK_COMPILER_VERSION_MINOR,
            MDK_COMPILER_VERSION_PATCH
        );
    }

    [[nodiscard]]
    constexpr CompilerType compiler_type() noexcept {
        return static_cast<CompilerType>(MDK_COMPILER);
    }

    [[nodiscard]]
    constexpr const char* compiler_name() noexcept {
        return MDK_COMPILER_NAME;
    }

}