#include "../../dist/mdk.hpp"
#include <windows.h>
#include <stdio.h>

int main() {
    HMODULE hNtDll = mdk::win32::GetModuleHandleW(L"ntdll.dll");
    HMODULE hNtDll2 = GetModuleHandleW(L"ntdll.dll");

    printf("ntdll.dll Handle Found using MDK: %p\n", (PVOID)hNtDll);
    printf("ntdll.dll Handle Found using WinAPI: %p\n", (PVOID)hNtDll2);

    // ---

    HMODULE hKernel32 = mdk::win32::GetModuleHandleW(L"kernel32.dll");
    HMODULE hKernel322 = GetModuleHandleW(L"kernel32.dll");

    printf("kernel32.dll Handle Found using MDK: %p\n", (PVOID)hKernel32);
    printf("kernel32.dll Handle Found using WinAPI: %p\n", (PVOID)hKernel322);


    // ---

    HMODULE hSelf = mdk::win32::GetModuleHandleW(NULL);
    HMODULE hSelf2 = GetModuleHandleW(NULL);

    printf("Self Handle Found using MDK: %p\n", (PVOID)hSelf);
    printf("Self Handle Found using WinAPI: %p\n", (PVOID)hSelf2);

    // ---

    HMODULE hNtDllA = mdk::win32::GetModuleHandleA("ntdll.dll");
    HMODULE hNtDll2A = GetModuleHandleA("ntdll.dll");

    printf("ntdll.dll Handle Found using MDK (A): %p\n", (PVOID)hNtDllA);
    printf("ntdll.dll Handle Found using WinAPI (A): %p\n", (PVOID)hNtDll2A);

    // ---

    HMODULE hKernel32A = mdk::win32::GetModuleHandleA("kernel32.dll");
    HMODULE hKernel322A = GetModuleHandleA("kernel32.dll");

    printf("kernel32.dll Handle Found using MDK (A): %p\n", (PVOID)hKernel32A);
    printf("kernel32.dll Handle Found using WinAPI (A): %p\n", (PVOID)hKernel322A);

    // ---

    HMODULE hSelfA = mdk::win32::GetModuleHandleA(NULL);
    HMODULE hSelf2A = GetModuleHandleA(NULL);

    printf("Self Handle Found using MDK (A): %p\n", (PVOID)hSelfA);
    printf("Self Handle Found using WinAPI (A): %p\n", (PVOID)hSelf2A);

    // ---

    return 0;
}