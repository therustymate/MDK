#ifdef _WIN32

#include "../wintypes/sdk.hpp"
#include "../crt/string/cmp.hpp"
#include "../crt/string/len.hpp"

#pragma once

/*
 * KVM Test [December 6 2026]: win_GetProcAddress.exe
 * ---------------------------------------------------------------
 * ntdll.dll Handle Found using MDK: 00007ffdda100000
 * ntdll.dll Handle Found using WinAPI: 00007ffdda100000
 * NtCreateFile NTAPI Found using MDK: 00007ffdda2627e0
 * NtCreateFile NTAPI Found using WinAPI: 00007ffdda2627e0
 * ---------------------------------------------------------------
 * NtCreateFile using MDK:      00007ffdda2627e0
 * NtCreateFile using WINAPI:   00007ffdda2627e0
 * 
 * All Pass.
 */

namespace mdk::win32 {

    [[nodiscard]]
    inline FARPROC GetProcAddress(HMODULE hModule, const char* lpProcName) {
        // IMAGE_DOS_HEADER -> IMAGE_DIRECTORY_ENTRY_EXPORT
        unsigned char* base = reinterpret_cast<unsigned char*>(hModule);
        IMAGE_DOS_HEADER* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
        
        if (dos->e_magic != IMAGE_DOS_SIGNATURE) { // Verify magic bytes: 0x5A4D (MZ).
            return nullptr; // The given data does not contain a valid DOS header.
        }

        IMAGE_NT_HEADERS64* nt = reinterpret_cast<IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
        IMAGE_DATA_DIRECTORY export_data_dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT];

        if (export_data_dir.VirtualAddress == 0)    { return nullptr; }
        if (export_data_dir.Size == 0)              { return nullptr; }

        IMAGE_EXPORT_DIRECTORY* export_dir = reinterpret_cast<IMAGE_EXPORT_DIRECTORY*>(base + export_data_dir.VirtualAddress);

        DWORD*  functions       = reinterpret_cast<DWORD*>(base + export_dir->AddressOfFunctions);
        DWORD*  names           = reinterpret_cast<DWORD*>(base + export_dir->AddressOfNames);
        WORD*   nameOrdinals    = reinterpret_cast<WORD*>(base + export_dir->AddressOfNameOrdinals);

        for (DWORD i = 0; i < export_dir->NumberOfNames; i++) {
            char* funcName = reinterpret_cast<char*>(base + names[i]);
            WORD ordinalIdx = nameOrdinals[i];
            DWORD funcRVA = functions[ordinalIdx];

            if (mdk::c_strncmp(lpProcName, funcName, mdk::c_strlen(funcName)) == 0) {
                return reinterpret_cast<FARPROC>(base + funcRVA);
            }
        }

        return nullptr;
    }

}

#endif