#ifdef _WIN32

#pragma once

#include "sdk.hpp"
#include "process.hpp"

namespace mdk::win32 {

    typedef struct _ACTIVATION_CONTEXT ACTIVATION_CONTEXT, *PACTIVATION_CONTEXT;
    typedef struct _LDR_DDAG_NODE LDR_DDAG_NODE, *PLDR_DDAG_NODE;
    typedef struct _LDRP_LOAD_CONTEXT LDRP_LOAD_CONTEXT, *PLDRP_LOAD_CONTEXT;

    typedef enum _MDK_LDR_HOT_PATCH_STATE {
        LdrHotPatchBaseImage = 0,
        LdrHotPatchNotApplied = 1,
        LdrHotPatchAppliedReverse = 2,
        LdrHotPatchAppliedForward = 3,
        LdrHotPatchFailedToPatch = 4,
        LdrHotPatchStateMax = 5
    } MDK_LDR_HOT_PATCH_STATE;
    typedef _MDK_LDR_HOT_PATCH_STATE * MDK_PLDR_HOT_PATCH_STATE;

    typedef enum _MDK_LDR_DLL_LOAD_REASON {
        LoadReasonUnknown = -1 /* -0x1 */,
        LoadReasonStaticDependency = 0,
        LoadReasonStaticForwarderDependency = 1,
        LoadReasonDynamicForwarderDependency = 2,
        LoadReasonDelayloadDependency = 3,
        LoadReasonDynamicLoad = 4,
        LoadReasonAsImageLoad = 5,
        LoadReasonAsDataLoad = 6,
        LoadReasonEnclavePrimary = 7,
        LoadReasonEnclaveDependency = 8,
        LoadReasonPatchImage = 9
    } MDK_LDR_DLL_LOAD_REASON;
    typedef _MDK_LDR_DLL_LOAD_REASON * MDK_PLDR_DLL_LOAD_REASON;

    typedef struct _MDK_LDR_DATA_TABLE_ENTRY {
        /* 0x0000 */  LIST_ENTRY InLoadOrderLinks;  /* size: 16, align: 8 */
        /* 0x0010 */  LIST_ENTRY InMemoryOrderLinks;  /* size: 16, align: 8 */
        /* 0x0020 */  LIST_ENTRY InInitializationOrderLinks;  /* size: 16, align: 8 */
        /* 0x0030 */  PVOID DllBase;  /* size: 8, align: 8 */
        /* 0x0038 */  PVOID EntryPoint;  /* size: 8, align: 8 */
        /* 0x0040 */  ULONG SizeOfImage;  /* size: 4, align: 4 */
        /* 0x0048 */  UNICODE_STRING FullDllName;  /* size: 16, align: 8 */
        /* 0x0058 */  UNICODE_STRING BaseDllName;  /* size: 16, align: 8 */
        union {
            /* 0x0068 | 0x0000 */  UCHAR FlagGroup[4];  /* size: 4, align: 1 */
            /* 0x0068 | 0x0000 */  ULONG Flags;  /* size: 4, align: 4 */
            
            // NtDoc: https://ntdoc.m417z.com/ldr_data_table_entry

            struct
            {
                ULONG PackagedBinary : 1;
                ULONG MarkedForRemoval : 1;
                ULONG ImageDll : 1;
                ULONG LoadNotificationsSent : 1;
                ULONG TelemetryEntryProcessed : 1;
                ULONG ProcessStaticImport : 1;
                ULONG InLegacyLists : 1;
                ULONG InIndexes : 1;
                ULONG ShimDll : 1;
                ULONG InExceptionTable : 1;
                ULONG VerifierProvider : 1; // 24H2
                ULONG ShimEngineCalloutSent : 1; // 24H2
                ULONG LoadInProgress : 1;
                ULONG LoadConfigProcessed : 1; // WIN10
                ULONG EntryProcessed : 1;
                ULONG ProtectDelayLoad : 1; // WINBLUE
                ULONG AuxIatCopyPrivate : 1; // 24H2
                ULONG ReservedFlags3 : 1;
                ULONG DontCallForThreads : 1;
                ULONG ProcessAttachCalled : 1;
                ULONG ProcessAttachFailed : 1;
                ULONG ScpInExceptionTable : 1; // CorDeferredValidate before 24H2
                ULONG CorImage : 1;
                ULONG DontRelocate : 1;
                ULONG CorILOnly : 1;
                ULONG ChpeImage : 1; // RS4
                ULONG ChpeEmulatorImage : 1; // WIN11
                ULONG ReservedFlags5 : 1;
                ULONG Redirected : 1;
                ULONG ReservedFlags6 : 2;
                ULONG CompatDatabaseProcessed : 1;
            };
            
        };  /* size: 4, align: 4 */
        /* 0x006C */  USHORT ObsoleteLoadCount;  /* size: 2, align: 2 */
        /* 0x006E */  USHORT TlsIndex;  /* size: 2, align: 2 */
        /* 0x0070 */  LIST_ENTRY HashLinks;  /* size: 16, align: 8 */
        /* 0x0080 */  ULONG TimeDateStamp;  /* size: 4, align: 4 */
        /* 0x0088 */  PACTIVATION_CONTEXT EntryPointActivationContext;  /* size: 8, align: 8 */
        /* 0x0090 */  PVOID Lock;  /* size: 8, align: 8 */
        /* 0x0098 */  PLDR_DDAG_NODE DdagNode;  /* size: 8, align: 8 */
        /* 0x00A0 */  LIST_ENTRY NodeModuleLink;  /* size: 16, align: 8 */
        /* 0x00B0 */  PLDRP_LOAD_CONTEXT LoadContext;  /* size: 8, align: 8 */
        /* 0x00B8 */  PVOID ParentDllBase;  /* size: 8, align: 8 */
        /* 0x00C0 */  PVOID SwitchBackContext;  /* size: 8, align: 8 */
        /* 0x00C8 */  MDK_RTL_BALANCED_NODE BaseAddressIndexNode;  /* size: 24, align: 8 */
        /* 0x00E0 */  MDK_RTL_BALANCED_NODE MappingInfoIndexNode;  /* size: 24, align: 8 */
        /* 0x00F8 */  PVOID OriginalBase;  /* size: 8, align: 8 */
        /* 0x0100 */  LARGE_INTEGER LoadTime;  /* size: 8, align: 8 */
        /* 0x0108 */  ULONG BaseNameHashValue;  /* size: 4, align: 4 */
        /* 0x010C */  MDK_LDR_DLL_LOAD_REASON LoadReason;  /* size: 4, align: 4 */
        /* 0x0110 */  ULONG ImplicitPathOptions;  /* size: 4, align: 4 */
        /* 0x0114 */  ULONG ReferenceCount;  /* size: 4, align: 4 */
        /* 0x0118 */  ULONG DependentLoadFlags;  /* size: 4, align: 4 */
        /* 0x011C */  UCHAR SigningLevel;  /* size: 1, align: 1 */
        /* 0x0120 */  ULONG CheckSum;  /* size: 4, align: 4 */
        /* 0x0128 */  PVOID ActivePatchImageBase;  /* size: 8, align: 8 */
        /* 0x0130 */  MDK_LDR_HOT_PATCH_STATE HotPatchState;  /* size: 4, align: 4 */
    } MDK_LDR_DATA_TABLE_ENTRY, *MDK_PLDR_DATA_TABLE_ENTRY;  /* total size: 0x138 (312) */
    typedef _MDK_LDR_DATA_TABLE_ENTRY * MDK_PLDR_DATA_TABLE_ENTRY;

    typedef struct _MDK_PEB_LDR_DATA {
        /* 0x0000 */  ULONG Length;  /* size: 4, align: 4 */
        /* 0x0004 */  BOOLEAN Initialized;  /* size: 1, align: 1 */
        /* 0x0008 */  HANDLE SsHandle;  /* size: 8, align: 8 */
        /* 0x0010 */  LIST_ENTRY InLoadOrderModuleList;  /* size: 16, align: 8 */
        /* 0x0020 */  LIST_ENTRY InMemoryOrderModuleList;  /* size: 16, align: 8 */
        /* 0x0030 */  LIST_ENTRY InInitializationOrderModuleList;  /* size: 16, align: 8 */
        /* 0x0040 */  PVOID EntryInProgress;  /* size: 8, align: 8 */
        /* 0x0048 */  BOOLEAN ShutdownInProgress;  /* size: 1, align: 1 */
        /* 0x0050 */  HANDLE ShutdownThreadId;  /* size: 8, align: 8 */
    } MDK_PEB_LDR_DATA, *MDK_PPEB_LDR_DATA;  /* total size: 0x58 (88) */
    typedef _MDK_PEB_LDR_DATA * MDK_PPEB_LDR_DATA;

}

#endif