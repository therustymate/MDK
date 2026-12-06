#include "../../dist/mdk.hpp"
#include <windows.h>
#include <stdio.h>

int main() {
    HMODULE hNtDll = mdk::win32::GetModuleHandleW(L"ntdll.dll");
    HMODULE hNtDll2 = GetModuleHandleW(L"ntdll.dll");

    printf("ntdll.dll Handle Found using MDK: %p\n", (PVOID)hNtDll);
    printf("ntdll.dll Handle Found using WinAPI: %p\n", (PVOID)hNtDll2);

    FARPROC pNtCreateFile = mdk::win32::GetProcAddress(hNtDll, "NtCreateFile");
    FARPROC pNtCreateFile2 = GetProcAddress(hNtDll2, "NtCreateFile");

    printf("NtCreateFile NTAPI Found using MDK: %p\n", (PVOID)pNtCreateFile);
    printf("NtCreateFile NTAPI Found using WinAPI: %p\n", (PVOID)pNtCreateFile2);

    return 0;
}