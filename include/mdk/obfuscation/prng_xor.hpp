#pragma once

#include <cstdint>
#include <cstddef>
#include <string>

/*
 * Fedora Host Test [December 7 2026]: obf_string
 * MDK_PRNG_XOR_OBFA: Hello World!
 * MDK_PRNG_XOR_OBFW: Hello World!
 */

namespace mdk::obf {
    template<typename T, std::size_t N>
    struct XOR_DATA {
        uint32_t seed;
        T data[N];
    };

    constexpr uint32_t _modulus() {
        return 0x7fffffffu;
    }

    constexpr uint32_t _prng(const uint16_t in) {
        return (in * 48271u) & _modulus();
    }

    template<std::size_t N>
    constexpr uint32_t _seed(const char(&entropy)[N], const uint32_t iv = 0) {
        auto value{iv};
        for (std::size_t i{0}; i < N; i++) {
            value = (value & (~0u << 8)) | ((value & 0xFFu) ^ static_cast<std::uint32_t>(static_cast<unsigned char>(entropy[i])));
            value = value << 8 | value  >> ((sizeof(value) * 8) - 8);
        }
        while (value > _modulus()) value = value >> 1;
        return value << 1 | 1;
    }

    template<typename CharT, std::size_t N>
    constexpr auto _crypt(const CharT(&input)[N], const uint32_t seed = 0) {
        XOR_DATA<CharT, N> blob{};
        blob.seed = seed;
        uint32_t stream = seed;
        for (uint32_t index = 0; index < N; index++) {
            blob.data[index] = static_cast<CharT>(
                static_cast<uint32_t>(input[index]) ^ stream);
            stream = _prng(stream);
        }
        return blob;
    }

    template<typename CharT, std::size_t N>
    std::basic_string<CharT> _decrypt(const XOR_DATA<CharT, N>& blob) {
        const XOR_DATA<CharT, N> plain = _crypt(blob.data, blob.seed);
        return std::basic_string<CharT>{ plain.data };
    }

    #define MDK_PRNG_XOR_OBFA(STRING) ([&] {                \
        constexpr auto _mdk = ::mdk::obf::_crypt(           \
            STRING, ::mdk::obf::_seed(__FILE__, __LINE__)); \
        return ::mdk::obf::_decrypt(_mdk);                  \
    }())

    #define MDK_PRNG_XOR_OBFW(STRING) ([&] {                \
        constexpr auto _mdk = ::mdk::obf::_crypt(           \
            STRING, ::mdk::obf::_seed(__FILE__, __LINE__)); \
        return ::mdk::obf::_decrypt(_mdk);                  \
    }())
}