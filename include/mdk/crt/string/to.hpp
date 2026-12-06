#pragma once

#include <cstddef>
#include <cstdint>

namespace mdk {

    inline constexpr std::size_t conversion_error = static_cast<std::size_t>(-1);

    static_assert(sizeof(wchar_t) == 2 || sizeof(wchar_t) == 4);

    namespace detail {

        template <bool Write>
        constexpr std::size_t encode_utf8(char* dst, const wchar_t* src, std::size_t n) noexcept {
            std::size_t out = 0;

            while (true) {
                if constexpr (Write) {
                    if (out == n) { return out; }
                }

                auto cp = static_cast<std::uint32_t>(*src++);

                if (cp < 0x80) {
                    if constexpr (Write) {
                        dst[out] = static_cast<char>(cp);
                    }

                    if (cp == 0) { return out; }

                    ++out;
                    continue;
                }

                if constexpr (sizeof(wchar_t) == 2) {
                    if (cp >= 0xD800 && cp <= 0xDBFF) {
                        const auto lo = static_cast<std::uint32_t>(*src);

                        if (lo < 0xDC00 || lo > 0xDFFF) { return conversion_error; }

                        ++src;
                        cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                    }
                }

                if (cp > 0x10FFFF || (cp >= 0xD800 && cp <= 0xDFFF)) {
                    return conversion_error;
                }

                const std::size_t size = cp < 0x800 ? 2 : cp < 0x10000 ? 3 : 4;

                if constexpr (Write) {
                    if (size > n - out) { return out; }

                    if (size == 2) {
                        dst[out]     = static_cast<char>(0xC0 | (cp >> 6));
                        dst[out + 1] = static_cast<char>(0x80 | (cp & 0x3F));
                    } else if (size == 3) {
                        dst[out]     = static_cast<char>(0xE0 | (cp >> 12));
                        dst[out + 1] = static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
                        dst[out + 2] = static_cast<char>(0x80 | (cp & 0x3F));
                    } else {
                        dst[out]     = static_cast<char>(0xF0 | (cp >> 18));
                        dst[out + 1] = static_cast<char>(0x80 | ((cp >> 12) & 0x3F));
                        dst[out + 2] = static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
                        dst[out + 3] = static_cast<char>(0x80 | (cp & 0x3F));
                    }
                } else {
                    if (out >= conversion_error - size) { return conversion_error; }
                }

                out += size;
            }
        }

        template <bool Write>
        constexpr std::size_t decode_utf8(wchar_t* dst, const char* src, std::size_t n) noexcept {
            std::size_t out = 0;

            while (true) {
                if constexpr (Write) {
                    if (out == n) { return out; }
                }

                const auto byte = static_cast<unsigned char>(*src++);

                if (byte == 0) {
                    if constexpr (Write) {
                        dst[out] = L'\0';
                    }

                    return out;
                }

                if (byte < 0x80) {
                    if constexpr (Write) {
                        dst[out] = static_cast<wchar_t>(byte);
                    }

                    ++out;
                    continue;
                }

                std::uint32_t cp = 0;
                std::uint32_t min = 0;
                unsigned extra = 0;

                if (byte >= 0xC2 && byte <= 0xDF) {
                    cp = byte & 0x1F;
                    min = 0x80;
                    extra = 1;
                } else if (byte >= 0xE0 && byte <= 0xEF) {
                    cp = byte & 0x0F;
                    min = 0x800;
                    extra = 2;
                } else if (byte >= 0xF0 && byte <= 0xF4) {
                    cp = byte & 0x07;
                    min = 0x10000;
                    extra = 3;
                } else {
                    return conversion_error;
                }

                do {
                    const auto c = static_cast<unsigned char>(*src++);

                    if ((c & 0xC0) != 0x80) { return conversion_error; }

                    cp = (cp << 6) | (c & 0x3F);
                } while (--extra);

                if (cp < min || cp > 0x10FFFF || (cp >= 0xD800 && cp <= 0xDFFF)) {
                    return conversion_error;
                }

                if constexpr (sizeof(wchar_t) == 2) {
                    if (cp > 0xFFFF) {
                        if constexpr (Write) {
                            if (n - out < 2) { return out; }

                            cp -= 0x10000;

                            dst[out]     = static_cast<wchar_t>(0xD800 + (cp >> 10));
                            dst[out + 1] = static_cast<wchar_t>(0xDC00 + (cp & 0x3FF));
                        }

                        out += 2;
                        continue;
                    }
                }

                if constexpr (Write) {
                    dst[out] = static_cast<wchar_t>(cp);
                }

                ++out;
            }
        }

    }

    [[nodiscard]]
    constexpr std::size_t c_wcstombs(char* dst, const wchar_t* src, std::size_t n) noexcept {
        if (!src) { return conversion_error; }

        return dst ? detail::encode_utf8<true>(dst, src, n)
                   : detail::encode_utf8<false>(dst, src, n);
    }

    [[nodiscard]]
    constexpr std::size_t c_mbstowcs(wchar_t* dst, const char* src, std::size_t n) noexcept {
        if (!src) { return conversion_error; }

        return dst ? detail::decode_utf8<true>(dst, src, n)
                   : detail::decode_utf8<false>(dst, src, n);
    }

}