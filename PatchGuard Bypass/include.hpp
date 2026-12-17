/*
 * @file Include.hpp
 * @brief Header file to include necessary Windows kernel headers and definitions.
 */

#pragma once

#include <ntddk.h>
#include <ntimage.h>
#include <intrin.h>
#include <stdarg.h>
#include <ntstrsafe.h>

extern "C"
NTKERNELAPI
_IRQL_requires_max_(APC_LEVEL)
_IRQL_requires_min_(PASSIVE_LEVEL) _IRQL_requires_same_ VOID
KeGenericCallDpc(_In_ PKDEFERRED_ROUTINE Routine, _In_opt_ PVOID Context);

extern "C"
NTKERNELAPI
_IRQL_requires_(DISPATCH_LEVEL) _IRQL_requires_same_ VOID
KeSignalCallDpcDone(_In_ PVOID SystemArgument1);

extern "C"
NTKERNELAPI
_IRQL_requires_(DISPATCH_LEVEL) _IRQL_requires_same_ LOGICAL
KeSignalCallDpcSynchronize(_In_ PVOID SystemArgument2);

typedef struct _SYSTEM_MODULE_ENTRY
{
	HANDLE Section;				//0x0000(0x0008)
	PVOID MappedBase;			//0x0008(0x0008)
	PVOID ImageBase;			//0x0010(0x0008)
	ULONG ImageSize;			//0x0018(0x0004)
	ULONG Flags;				//0x001C(0x0004)
	USHORT LoadOrderIndex;		//0x0020(0x0002)
	USHORT InitOrderIndex;		//0x0022(0x0002)
	USHORT LoadCount;			//0x0024(0x0002)
	USHORT OffsetToFileName;	//0x0026(0x0002)
	UCHAR FullPathName[256];	//0x0028(0x0100)
} SYSTEM_MODULE_ENTRY, * PSYSTEM_MODULE_ENTRY;

typedef struct _SYSTEM_MODULE_INFORMATION {
	ULONG Count;
	SYSTEM_MODULE_ENTRY Module[1];
} SYSTEM_MODULE_INFORMATION, * PSYSTEM_MODULE_INFORMATION;

typedef struct _KTIMER_TABLE_ENTRY
{
	unsigned __int64 Lock;
	LIST_ENTRY Entry;
	ULARGE_INTEGER Time;
} KTIMER_TABLE_ENTRY, * PKTIMER_TABLE_ENTRY;

#define TIMER_TABLE_ENTRY_COUNT 512
typedef struct _KTIMER_TABLE
{
	_KTIMER* TimerExpiry[64];
	_KTIMER_TABLE_ENTRY TimerEntries[TIMER_TABLE_ENTRY_COUNT];
	unsigned __int64 LastTimerExpiration[2];
	unsigned int LastTimerHand[2];
} KTIMER_TABLE, * PKTIMER_TABLE;

enum SYSTEM_INFORMATION_CLASS : __int32
{
	// ...
	SystemModuleInformation = 0xB,
	// ...
};

typedef NTSTATUS(*NtQuerySystemInformation_t)(
	SYSTEM_INFORMATION_CLASS SystemInformationClass,
	PVOID SystemInformaiton,
	ULONG SystemInformationLenght,
	PULONG ReturnLength
	);