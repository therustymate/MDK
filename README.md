# MDK
C++ Malware Development Kit for Offensive Security

![GCC](https://img.shields.io/badge/GCC-supported-brightgreen)
![Clang](https://img.shields.io/badge/Clang-supported-brightgreen)
![MinGW-w64](https://img.shields.io/badge/MinGW--w64-supported-brightgreen)
![MSVC](https://img.shields.io/badge/MSVC-unverified-lightgrey)
![Clang-cl](https://img.shields.io/badge/Clang--cl-unverified-lightgrey)

## Disclaimer
> [!WARNING]
> This project and all associated materials are provided **strictly for authorized red teaming and educational purposes only**.
> 
> **Unauthorized engagements using this project and associated materials are strictly prohibited**. Unauthorized access on devices using this project and associated materials may cause serious legal consequences.

## Features

* Custom CRT
    * String CRT Functions
        * `strcat`, `strncat`, `wcscat`, `wcsncat`
        * `strchr`, `strrchr`, `wcschr`, `wcsrchr`
        * `strcmp`, `strncmp`, `wcscmp`, `wcsncmp`
        * `stricmp`, `strnicmp`, `wcsicmp`,`wcsnicmp`
        * `strcpy`, `strncpy`, `wcscpy`, `wcsncpy`
        * `strlen`, `strnlen`, `wcslen`, `wcsnlen`
        * `strstr`, `wcsstr`
        * `tolower`, `toupper`, `towlower`, `towupper`
        * `mbstowcs`, `wcstombs`
    * Memory CRT Functions
        * `memchr`
        * `memcmp`
        * `memcpy`
        * `memmove`
        * `memset`
* Windows
    * Wintypes
        * Full PEB Structure (Partial Forward Declaration)
        * Full TEB Structure (Partial Forward Declaration)
        * Others
    * WinAPI
        * Custom `GetModuleHandleW` and `GetModuleHandleA`
        * Custom `GetProcAddress`


## References
* [https://cristeigabriela.github.io/bb-viewer/#/types/PEB?ds=phnt&arch=amd64&mode=user](https://cristeigabriela.github.io/bb-viewer/#/types/PEB?ds=phnt&arch=amd64&mode=user)
* [https://cristeigabriela.github.io/bb-viewer/#/types/TEB?ds=phnt&arch=amd64&mode=user](https://cristeigabriela.github.io/bb-viewer/#/types/TEB?ds=phnt&arch=amd64&mode=user)
* [https://ntdoc.m417z.com/peb](https://ntdoc.m417z.com/peb)
* [https://ntdoc.m417z.com/teb](https://ntdoc.m417z.com/teb)
* [https://github.com/AbdouRoumi/Custom-GetModuleHandle](https://github.com/AbdouRoumi/Custom-GetModuleHandle)
* [https://github.com/Speedi13/Custom-GetProcAddress-and-GetModuleHandle-and-more](https://github.com/Speedi13/Custom-GetProcAddress-and-GetModuleHandle-and-more)
* [https://github.com/gharty03/Conti-Ransomware](https://github.com/gharty03/Conti-Ransomware)
* [https://github.com/Snowapril/String-Obfuscator-In-Compile-Time](https://github.com/Snowapril/String-Obfuscator-In-Compile-Time)
* [https://specterops.io/blog/2022/07/20/encrypting-strings-at-compile-time/](https://specterops.io/blog/2022/07/20/encrypting-strings-at-compile-time/)