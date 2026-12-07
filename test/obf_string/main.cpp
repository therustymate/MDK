#include "../../dist/mdk.hpp"
#include <cstdio>
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif

int main() {
#ifdef _WIN32
    _setmode(_fileno(stdout), _O_U16TEXT);
#endif
    std::wprintf(L"MDK_PRNG_XOR_OBFA: %ls\n", MDK_PRNG_XOR_OBFA(L"Hello World!").c_str());
    std::wprintf(L"MDK_PRNG_XOR_OBFW: %ls\n", MDK_PRNG_XOR_OBFW(L"Hello World!").c_str());
}