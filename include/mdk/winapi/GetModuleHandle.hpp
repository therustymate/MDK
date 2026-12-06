#ifdef _WIN32

#pragma once

#include "../wintypes/sdk.hpp"
#include "../wintypes/peb.hpp"
#include "../crt/string/cmp.hpp"
#include "../crt/string/len.hpp"
#include "../crt/string/to.hpp"

/*
 * KVM Test [December 6 2026]: win_GetModuleHandle.exe
 * ---------------------------------------------------------------
 * ntdll.dll Handle Found using MDK: 00007ffdda100000
 * ntdll.dll Handle Found using WinAPI: 00007ffdda100000
 * kernel32.dll Handle Found using MDK: 00007ffdd9730000
 * kernel32.dll Handle Found using WinAPI: 00007ffdd9730000
 * Self Handle Found using MDK: 00007ff69ede0000
 * Self Handle Found using WinAPI: 00007ff69ede0000
 * ntdll.dll Handle Found using MDK (A): 00007ffdda100000
 * ntdll.dll Handle Found using WinAPI (A): 00007ffdda100000
 * kernel32.dll Handle Found using MDK (A): 00007ffdd9730000
 * kernel32.dll Handle Found using WinAPI (A): 00007ffdd9730000
 * Self Handle Found using MDK (A): 00007ff69ede0000
 * Self Handle Found using WinAPI (A): 00007ff69ede0000
 * ---------------------------------------------------------------
 * API          MDK WINAPI          WINAPI                  CHAR && WCHAR
 * ntdll.dll    00007ffdda100000    00007ffdda100000        PASS
 * kernel32.dll 00007ffdd9730000    00007ffdd9730000        PASS
 * [self]       00007ff69ede0000    00007ff69ede0000        PASS
 * 
 * All Pass.
 */

namespace mdk::win32 {

    using mdk::win32::MDK_PPEB;
    using mdk::win32::MDK_PLDR_DATA_TABLE_ENTRY;

    [[nodiscard]]
    inline HMODULE GetModuleHandleW(const wchar_t* lpModuleName) {
        auto pPEB = reinterpret_cast<MDK_PPEB>(__readgsqword(0x60));
        auto pDTE = reinterpret_cast<MDK_PLDR_DATA_TABLE_ENTRY>(pPEB->Ldr->InMemoryOrderModuleList.Flink);
        auto pListHead = reinterpret_cast<PLIST_ENTRY>(&pPEB->Ldr->InMemoryOrderModuleList);
        auto pListNode = reinterpret_cast<PLIST_ENTRY>(pListHead->Flink);

        if (lpModuleName == nullptr) {
            return reinterpret_cast<HMODULE>(pPEB->ImageBaseAddress);
        }

        for (; pListNode != pListHead; pListNode = pListNode->Flink) {
            pDTE = CONTAINING_RECORD(pListNode, MDK_LDR_DATA_TABLE_ENTRY, InMemoryOrderLinks);

            if (pDTE->BaseDllName.Length == 0)          { continue; }
            if (pDTE->BaseDllName.Buffer == nullptr)    { continue; }

            auto name = reinterpret_cast<const wchar_t*>(pDTE->BaseDllName.Buffer);
            auto leng = (size_t)(pDTE->BaseDllName.Length);
            auto size = leng / sizeof(wchar_t);

            if (leng % sizeof(wchar_t) != 0)            { continue; }
            if (mdk::c_wcslen(lpModuleName) != size)      { continue; }

            if (mdk::c_wcsnicmp(lpModuleName, name, size) == 0) {
                return (HMODULE)(pDTE->DllBase);
            }
        }

        return nullptr;
    }

    [[nodiscard]]
    inline HMODULE GetModuleHandleA(const char* lpModuleName) {
        if (lpModuleName == nullptr) {
            auto pPEB = reinterpret_cast<MDK_PPEB>(__readgsqword(0x60));
            return reinterpret_cast<HMODULE>(pPEB->ImageBaseAddress);
        }
        wchar_t moduleNameW[MAX_PATH]{};
        const auto length = mdk::c_mbstowcs(moduleNameW, lpModuleName, MAX_PATH);
        if (length == mdk::conversion_error) { return nullptr; }
        if (length == 0) { return nullptr; }
        if (length == MAX_PATH) { return nullptr; }
        return mdk::win32::GetModuleHandleW(moduleNameW);
    }

}

#endif