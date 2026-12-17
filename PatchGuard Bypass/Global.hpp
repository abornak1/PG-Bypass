#pragma once

#include "Include.hpp"

constexpr auto DOTTEXT_SECTION = ".text\x00\x00\x00";
constexpr auto PAGE_SECTION = "PAGE\x00\x00\x00\x00";

namespace gl {

	namespace Pat {

		// CcBcbProfiler
		extern const UCHAR* CcBcbProfilerPat;
		extern const char* CcBcbProfilerMask;
		constexpr auto      CcBcbProfilerSec = DOTTEXT_SECTION;

		// CcBcbProfiler2
		extern const UCHAR* CcBcbProfiler2Pat;
		extern const char* CcBcbProfiler2Mask;
		constexpr auto      CcBcbProfiler2Sec = PAGE_SECTION;

		// KiMcaDeferredRecoveryService
		extern const UCHAR* KiMcaDeferredRecoveryServicePat;
		extern const char* KiMcaDeferredRecoveryServiceMask;
		constexpr auto      KiMcaDeferredRecoveryServiceSec = DOTTEXT_SECTION;

		// KiBalanceSetManagerDeferredRoutine
		extern const UCHAR* KiBalanceSetManagerDeferredRoutinePat;
		extern const char* KiBalanceSetManagerDeferredRoutineMask;
		constexpr auto      KiBalanceSetManagerDeferredRoutineSec = DOTTEXT_SECTION;

		// FaultingAddress
		extern const UCHAR* FaultingAddressPat;
		extern const char* FaultingAddressMask;
		constexpr auto      FaultingAddressSec = DOTTEXT_SECTION;

		// MmAccessFault
		extern const UCHAR* MmAccessFaultPat;
		extern const char* MmAccessFaultMask;
		constexpr auto      MmAccessFaultSec = DOTTEXT_SECTION;

		// KiSwInterruptDispatch
		extern const UCHAR* KiSwInterruptDispatchPat;
		extern const char* KiSwInterruptDispatchMask;
		constexpr auto      KiSwInterruptDispatchSec = DOTTEXT_SECTION;

		// KiWaitNever
		extern const UCHAR* KiWaitNeverPat;
		extern const char* KiWaitNeverMask;
		extern size_t       KiWaitNeverOff;
		extern const UCHAR* KiWaitNeverPat2;
		extern const char* KiWaitNeverMask2;
		extern size_t       KiWaitNeverOff2;
		extern const UCHAR* KiWaitNeverPat3;
		extern const char* KiWaitNeverMask3;
		extern size_t       KiWaitNeverOff3;
		constexpr auto      KiWaitNeverSec = DOTTEXT_SECTION;

		// KiWaitAlways
		extern const UCHAR* KiWaitAlwaysPat;
		extern const char* KiWaitAlwaysMask;
		extern size_t       KiWaitAlwaysOff;
		extern const UCHAR* KiWaitAlwaysPat2;
		extern const char* KiWaitAlwaysMask2;
		extern size_t       KiWaitAlwaysOff2;
		constexpr auto      KiWaitAlwaysSec = DOTTEXT_SECTION;

		// MaxDataSize
		extern const UCHAR* MaxDataSizePat;
		extern const char* MaxDataSizeMask;
		extern size_t       MaxDataSizeOff;
		constexpr auto      MaxDataSizeSec = DOTTEXT_SECTION;

		// MiVisibleState
		extern const UCHAR* MiVisibleStatePat;
		extern const char* MiVisibleStateMask;
		extern size_t       MiVisibleStateOff;
		constexpr auto      MiVisibleStateSec = DOTTEXT_SECTION;

		// MiVisibleState Pattern 2 (for fallback)
		extern const UCHAR* MiVisibleStatePat2;
		extern const char* MiVisibleStateMask2;
		extern size_t       MiVisibleStateOff2;

		// KiBalanceSetManagerPeriodicDpc
		extern const UCHAR* KiBalanceSetManagerPeriodicDpcPat;
		extern const char* KiBalanceSetManagerPeriodicDpcMask;
		extern size_t       KiBalanceSetManagerPeriodicDpcOff;
		constexpr auto      KiBalanceSetManagerPeriodicDpcSec = DOTTEXT_SECTION;

		// MmPteBase
		extern const UCHAR* MmPteBasePat;
		extern const char* MmPteBaseMask;
		extern size_t       MmPteBaseOff;
		constexpr auto      MmPteBaseSec = DOTTEXT_SECTION;
	}

	// It is not commonly changed (unless kernel changes MmAccessFault's prototype)
	extern size_t MmAccessFaultInstSize;

	namespace RtVar {

		extern uintptr_t KernelBase;
		extern size_t KernelSize;

		extern NTSTATUS(*ZwQuerySystemInformationPtr)(SYSTEM_INFORMATION_CLASS, PVOID, ULONG, PULONG);

		extern ULONG64* KiWaitAlwaysPtr;
		extern ULONG64* KiWaitNeverPtr;
		extern void* CcBcbProfilerPtr;
		extern void* CcBcbProfiler2Ptr;
		extern void* MaxDataSizePtr;
		extern void* KiSwInterruptDispatchPtr;
		extern void* KiMcaDeferredRecoveryServicePtr;
		extern void* MiVisibleStatePtr;
		extern void* MmAccessFaultPtr;
		extern void* FaultingAddrPtr;
		extern void* KiBalanceSetManagerDeferredRoutinePtr;
		extern KDPC* KiBalanceSetManagerPeriodicDpcPtr;

		namespace Pte {
			extern uintptr_t MmPteBase;
			extern uintptr_t MmPdeBase;
			extern uintptr_t MmPdpteBase;
			extern uintptr_t MmPml4eBase;
		}

		namespace Self {
			extern uintptr_t SelfBase;
			extern size_t SelfSize;
		}

		VOID GetWindowsVersion(ULONG* outBuildNumber, const char** outVersionName = nullptr);


		BOOLEAN LoadPatternsForBuild(ULONG buildNumber);
		BOOLEAN InitializeRuntimeVariables();
	}
}

constexpr auto AbornIOCTL_POOL_TAG = 'Abon';

extern "C" IMAGE_DOS_HEADER __ImageBase;

#pragma section(".endsec", read)
__declspec(allocate(".endsec")) const char __end = 0;

#define STRINGIZE_DETAIL(x) #x
#define STRINGIZE(x) STRINGIZE_DETAIL(x)
#define TODO(msg) __pragma(message(__FILE__ "(" STRINGIZE(__LINE__) "): TODO: " msg))