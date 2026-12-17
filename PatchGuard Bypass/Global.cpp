/*
 * @file Global.cpp
 * @brief Implementation of Global.hpp
 */

#include "Global.hpp"
#include "Log.hpp"
#include "Util/Memory.hpp"

#include "Patterns/patterns.hpp"
#include "Patterns/Offsets.hpp"

 // ==================== Runtime Variables ====================
uintptr_t gl::RtVar::KernelBase = 0;
size_t gl::RtVar::KernelSize = 0;

NTSTATUS(*gl::RtVar::ZwQuerySystemInformationPtr)(SYSTEM_INFORMATION_CLASS, PVOID, ULONG, PULONG) = NULL;

ULONG64* gl::RtVar::KiWaitAlwaysPtr = NULL;
ULONG64* gl::RtVar::KiWaitNeverPtr = NULL;
void* gl::RtVar::CcBcbProfilerPtr = NULL;
void* gl::RtVar::CcBcbProfiler2Ptr = NULL;
void* gl::RtVar::MaxDataSizePtr = NULL;
void* gl::RtVar::KiSwInterruptDispatchPtr = NULL;
void* gl::RtVar::KiMcaDeferredRecoveryServicePtr = NULL;
void* gl::RtVar::MiVisibleStatePtr = NULL;
void* gl::RtVar::MmAccessFaultPtr = NULL;
void* gl::RtVar::FaultingAddrPtr = NULL;
void* gl::RtVar::KiBalanceSetManagerDeferredRoutinePtr = NULL;
KDPC* gl::RtVar::KiBalanceSetManagerPeriodicDpcPtr = NULL;

uintptr_t gl::RtVar::Pte::MmPdeBase = 0;
uintptr_t gl::RtVar::Pte::MmPdpteBase = 0;
uintptr_t gl::RtVar::Pte::MmPteBase = 0;
uintptr_t gl::RtVar::Pte::MmPml4eBase = 0;

uintptr_t gl::RtVar::Self::SelfBase = NULL;
size_t gl::RtVar::Self::SelfSize = 0;

// ==================== Pattern Pointers ====================
const UCHAR* gl::Pat::CcBcbProfilerPat = nullptr;
const char* gl::Pat::CcBcbProfilerMask = nullptr;

const UCHAR* gl::Pat::CcBcbProfiler2Pat = nullptr;
const char* gl::Pat::CcBcbProfiler2Mask = nullptr;

const UCHAR* gl::Pat::KiMcaDeferredRecoveryServicePat = nullptr;
const char* gl::Pat::KiMcaDeferredRecoveryServiceMask = nullptr;

const UCHAR* gl::Pat::KiBalanceSetManagerDeferredRoutinePat = nullptr;
const char* gl::Pat::KiBalanceSetManagerDeferredRoutineMask = nullptr;

const UCHAR* gl::Pat::FaultingAddressPat = nullptr;
const char* gl::Pat::FaultingAddressMask = nullptr;

const UCHAR* gl::Pat::MmAccessFaultPat = nullptr;
const char* gl::Pat::MmAccessFaultMask = nullptr;

const UCHAR* gl::Pat::KiSwInterruptDispatchPat = nullptr;
const char* gl::Pat::KiSwInterruptDispatchMask = nullptr;

const UCHAR* gl::Pat::KiWaitNeverPat = nullptr;
const char* gl::Pat::KiWaitNeverMask = nullptr;
size_t gl::Pat::KiWaitNeverOff = 0;
const UCHAR* gl::Pat::KiWaitNeverPat2 = nullptr;
const char* gl::Pat::KiWaitNeverMask2 = nullptr;
size_t gl::Pat::KiWaitNeverOff2 = 0;
const UCHAR* gl::Pat::KiWaitNeverPat3 = nullptr;
const char* gl::Pat::KiWaitNeverMask3 = nullptr;
size_t gl::Pat::KiWaitNeverOff3 = 0;

const UCHAR* gl::Pat::KiWaitAlwaysPat = nullptr;
const char* gl::Pat::KiWaitAlwaysMask = nullptr;
size_t gl::Pat::KiWaitAlwaysOff = 0;
const UCHAR* gl::Pat::KiWaitAlwaysPat2 = nullptr;
const char* gl::Pat::KiWaitAlwaysMask2 = nullptr;
size_t gl::Pat::KiWaitAlwaysOff2 = 0;

const UCHAR* gl::Pat::MaxDataSizePat = nullptr;
const char* gl::Pat::MaxDataSizeMask = nullptr;
size_t gl::Pat::MaxDataSizeOff = 0;

const UCHAR* gl::Pat::MiVisibleStatePat = nullptr;
const char* gl::Pat::MiVisibleStateMask = nullptr;
size_t gl::Pat::MiVisibleStateOff = 0;

const UCHAR* gl::Pat::MiVisibleStatePat2 = nullptr;
const char* gl::Pat::MiVisibleStateMask2 = nullptr;
size_t gl::Pat::MiVisibleStateOff2 = 0;

const UCHAR* gl::Pat::KiBalanceSetManagerPeriodicDpcPat = nullptr;
const char* gl::Pat::KiBalanceSetManagerPeriodicDpcMask = nullptr;
size_t gl::Pat::KiBalanceSetManagerPeriodicDpcOff = 0;

const UCHAR* gl::Pat::MmPteBasePat = nullptr;
const char* gl::Pat::MmPteBaseMask = nullptr;
size_t gl::Pat::MmPteBaseOff = 0;

size_t gl::MmAccessFaultInstSize = 0;

// ==================== Version Detection ====================
VOID gl::RtVar::GetWindowsVersion(ULONG* outBuildNumber, const char** outVersionName)
{
	RTL_OSVERSIONINFOEXW osInfo{};
	osInfo.dwOSVersionInfoSize = static_cast<ULONG>(sizeof(osInfo));

	const NTSTATUS status =
		RtlGetVersion(reinterpret_cast<PRTL_OSVERSIONINFOW>(&osInfo));

	if (!NT_SUCCESS(status)) {
		if (outBuildNumber) {
			*outBuildNumber = 0;
		}
		if (outVersionName) {
			*outVersionName = "Unknown";
		}

		LogError("GetWindowsVersion: RtlGetVersion failed with status 0x%08lX",
			static_cast<ULONG>(status));
		return;
	}

	if (outBuildNumber) {
		*outBuildNumber = osInfo.dwBuildNumber;
	}

	if (outVersionName) {
		const char* name = "Unknown";

		if (osInfo.wProductType == VER_NT_SERVER ||
			osInfo.wProductType == VER_NT_DOMAIN_CONTROLLER) {
			name = "Windows Server";
		}
		else if (osInfo.wProductType == VER_NT_WORKSTATION &&
			osInfo.dwMajorVersion == 10 && osInfo.dwMinorVersion == 0) {
			switch (osInfo.dwBuildNumber) {
			case 19041: name = "Win10 2004 (19041)"; break;
			case 19042: name = "Win10 20H2 (19042)"; break;
			case 19043: name = "Win10 21H1 (19043)"; break;
			case 19044: name = "Win10 21H2 (19044)"; break;
			case 19045: name = "Win10 22H2 (19045)"; break;
			case 22000: name = "Win11 21H2 (22000)"; break;
			case 22621: name = "Win11 22H2 (22621)"; break;
			case 22631: name = "Win11 23H2 (22631)"; break;
			case 26100: name = "Win11 24H2 (26100)"; break;
			case 26200: name = "Win11 25H2 (26200)"; break;
			case 26300: name = "Win11 26H2 (26300)"; break;
			case 28000: name = "Win11 26H1 (28000)"; break;  // tho not supported and will not be 
			default:    name = "Windows client (unknown release)"; break;
			}
		}

		*outVersionName = name;
	}

	LogVerbose("Windows Version: Major=%lu, Minor=%lu, Build=%lu",
		osInfo.dwMajorVersion, osInfo.dwMinorVersion, osInfo.dwBuildNumber);
}

// ==================== Pattern Length Validation ====================
#define VERIFY_PATTERN_LEN(ns, sym, suffix) \
	static_assert(sizeof(ns::sym##Pat##suffix) == sizeof(ns::sym##Mask##suffix) - 1, #ns "::" #sym "Pat" #suffix " pattern/mask length mismatch")

#define VERIFY_PATTERN_SET(ns) \
	VERIFY_PATTERN_LEN(ns, CcBcbProfiler, ); \
	VERIFY_PATTERN_LEN(ns, CcBcbProfiler2, ); \
	VERIFY_PATTERN_LEN(ns, KiMcaDeferredRecoveryService, ); \
	VERIFY_PATTERN_LEN(ns, KiBalanceSetManagerDeferredRoutine, ); \
	VERIFY_PATTERN_LEN(ns, FaultingAddress, ); \
	VERIFY_PATTERN_LEN(ns, MmAccessFault, ); \
	VERIFY_PATTERN_LEN(ns, KiSwInterruptDispatch, ); \
	VERIFY_PATTERN_LEN(ns, KiWaitNever, ); \
	VERIFY_PATTERN_LEN(ns, KiWaitAlways, ); \
	VERIFY_PATTERN_LEN(ns, MaxDataSize, ); \
	VERIFY_PATTERN_LEN(ns, MiVisibleState, ); \
	VERIFY_PATTERN_LEN(ns, KiBalanceSetManagerPeriodicDpc, ); \
	VERIFY_PATTERN_LEN(ns, MmPteBase, )

VERIFY_PATTERN_SET(Win10_22H2);
VERIFY_PATTERN_SET(Win11_22H2);
VERIFY_PATTERN_LEN(Win11_22H2, MiVisibleState, 2);
VERIFY_PATTERN_SET(Win11_23H2);
VERIFY_PATTERN_LEN(Win11_23H2, MiVisibleState, 2);
VERIFY_PATTERN_SET(Win11_24H2_25H2_26H2);
VERIFY_PATTERN_LEN(Win11_24H2_25H2_26H2, KiWaitNever, 2);
VERIFY_PATTERN_LEN(Win11_24H2_25H2_26H2, KiWaitNever, 3);
VERIFY_PATTERN_LEN(Win11_24H2_25H2_26H2, KiWaitAlways, 2);

#undef VERIFY_PATTERN_SET
#undef VERIFY_PATTERN_LEN

// ==================== Pattern Loader ====================
#define LOAD_BASE_PATTERNS(ns) \
	do { \
		gl::Pat::CcBcbProfilerPat = ns::CcBcbProfilerPat; \
		gl::Pat::CcBcbProfilerMask = ns::CcBcbProfilerMask; \
		gl::Pat::CcBcbProfiler2Pat = ns::CcBcbProfiler2Pat; \
		gl::Pat::CcBcbProfiler2Mask = ns::CcBcbProfiler2Mask; \
		gl::Pat::KiMcaDeferredRecoveryServicePat = ns::KiMcaDeferredRecoveryServicePat; \
		gl::Pat::KiMcaDeferredRecoveryServiceMask = ns::KiMcaDeferredRecoveryServiceMask; \
		gl::Pat::KiBalanceSetManagerDeferredRoutinePat = ns::KiBalanceSetManagerDeferredRoutinePat; \
		gl::Pat::KiBalanceSetManagerDeferredRoutineMask = ns::KiBalanceSetManagerDeferredRoutineMask; \
		gl::Pat::FaultingAddressPat = ns::FaultingAddressPat; \
		gl::Pat::FaultingAddressMask = ns::FaultingAddressMask; \
		gl::Pat::MmAccessFaultPat = ns::MmAccessFaultPat; \
		gl::Pat::MmAccessFaultMask = ns::MmAccessFaultMask; \
		gl::Pat::KiSwInterruptDispatchPat = ns::KiSwInterruptDispatchPat; \
		gl::Pat::KiSwInterruptDispatchMask = ns::KiSwInterruptDispatchMask; \
		gl::Pat::KiWaitNeverPat = ns::KiWaitNeverPat; \
		gl::Pat::KiWaitNeverMask = ns::KiWaitNeverMask; \
		gl::Pat::KiWaitNeverOff = ns::KiWaitNeverOff; \
		gl::Pat::KiWaitAlwaysPat = ns::KiWaitAlwaysPat; \
		gl::Pat::KiWaitAlwaysMask = ns::KiWaitAlwaysMask; \
		gl::Pat::KiWaitAlwaysOff = ns::KiWaitAlwaysOff; \
		gl::Pat::MaxDataSizePat = ns::MaxDataSizePat; \
		gl::Pat::MaxDataSizeMask = ns::MaxDataSizeMask; \
		gl::Pat::MaxDataSizeOff = ns::MaxDataSizeOff; \
		gl::Pat::MiVisibleStatePat = ns::MiVisibleStatePat; \
		gl::Pat::MiVisibleStateMask = ns::MiVisibleStateMask; \
		gl::Pat::MiVisibleStateOff = ns::MiVisibleStateOff; \
		gl::Pat::KiBalanceSetManagerPeriodicDpcPat = ns::KiBalanceSetManagerPeriodicDpcPat; \
		gl::Pat::KiBalanceSetManagerPeriodicDpcMask = ns::KiBalanceSetManagerPeriodicDpcMask; \
		gl::Pat::KiBalanceSetManagerPeriodicDpcOff = ns::KiBalanceSetManagerPeriodicDpcOff; \
		gl::Pat::MmPteBasePat = ns::MmPteBasePat; \
		gl::Pat::MmPteBaseMask = ns::MmPteBaseMask; \
		gl::Pat::MmPteBaseOff = ns::MmPteBaseOff; \
		gl::MmAccessFaultInstSize = ns::MmAccessFaultInstSize; \
		gl::Pat::KiWaitNeverPat2 = nullptr; \
		gl::Pat::KiWaitNeverMask2 = nullptr; \
		gl::Pat::KiWaitNeverOff2 = 0; \
		gl::Pat::KiWaitNeverPat3 = nullptr; \
		gl::Pat::KiWaitNeverMask3 = nullptr; \
		gl::Pat::KiWaitNeverOff3 = 0; \
		gl::Pat::KiWaitAlwaysPat2 = nullptr; \
		gl::Pat::KiWaitAlwaysMask2 = nullptr; \
		gl::Pat::KiWaitAlwaysOff2 = 0; \
		gl::Pat::MiVisibleStatePat2 = nullptr; \
		gl::Pat::MiVisibleStateMask2 = nullptr; \
		gl::Pat::MiVisibleStateOff2 = 0; \
	} while (0)

BOOLEAN gl::RtVar::LoadPatternsForBuild(ULONG buildNumber) {

	const char* versionName = nullptr;
	GetWindowsVersion(nullptr, &versionName);
	//LogInfo("LoadPatternsForBuild: Detected %s", versionName);

	// Exact build number matching
	switch (buildNumber) {

		// ==================== Windows 10 ====================
	case 19041: // Win10 20H1
	case 19042: // Win10 20H2
	case 19043: // Win10 21H1
	case 19044: // Win10 21H2
	case 19045: // Win10 22H2
	{
		LOAD_BASE_PATTERNS(Win10_22H2);  // even if its just for Win10 22H2 , tho it could be work there too , havent tested them yet
		break;
	}

	// ==================== Windows 11 21H2 / 22H2 ====================
	case 22000: // Win11 21H2
	case 22621: // Win11 22H2
	{
		LOAD_BASE_PATTERNS(Win11_22H2);
		gl::Pat::MiVisibleStatePat2 = Win11_22H2::MiVisibleStatePat2;
		gl::Pat::MiVisibleStateMask2 = Win11_22H2::MiVisibleStateMask2;
		gl::Pat::MiVisibleStateOff2 = Win11_22H2::MiVisibleStateOff2;
		break;
	}

	// ==================== Windows 11 23H2 ====================
	case 22631: // Win11 23H2
	{
		LOAD_BASE_PATTERNS(Win11_23H2);
		gl::Pat::MiVisibleStatePat2 = Win11_23H2::MiVisibleStatePat2;
		gl::Pat::MiVisibleStateMask2 = Win11_23H2::MiVisibleStateMask2;
		gl::Pat::MiVisibleStateOff2 = Win11_23H2::MiVisibleStateOff2;
		break;
	}

	// ==================== Windows 11 24H2 / 25H2 / 26H2 ====================
	case 26100: // Win11 24H2
	case 26200: // Win11 25H2
	case 26300: // Win11 26H2
	{
		LOAD_BASE_PATTERNS(Win11_24H2_25H2_26H2);
		gl::Pat::KiWaitNeverPat2 = Win11_24H2_25H2_26H2::KiWaitNeverPat2;
		gl::Pat::KiWaitNeverMask2 = Win11_24H2_25H2_26H2::KiWaitNeverMask2;
		gl::Pat::KiWaitNeverOff2 = Win11_24H2_25H2_26H2::KiWaitNeverOff2;
		gl::Pat::KiWaitNeverPat3 = Win11_24H2_25H2_26H2::KiWaitNeverPat3;
		gl::Pat::KiWaitNeverMask3 = Win11_24H2_25H2_26H2::KiWaitNeverMask3;
		gl::Pat::KiWaitNeverOff3 = Win11_24H2_25H2_26H2::KiWaitNeverOff3;
		gl::Pat::KiWaitAlwaysPat2 = Win11_24H2_25H2_26H2::KiWaitAlwaysPat2;
		gl::Pat::KiWaitAlwaysMask2 = Win11_24H2_25H2_26H2::KiWaitAlwaysMask2;
		gl::Pat::KiWaitAlwaysOff2 = Win11_24H2_25H2_26H2::KiWaitAlwaysOff2;
		break;
	}

	// ==================== Unsupported Build ====================
	default:
	{
		LogError("check your win version for god's sake %lu", buildNumber);
		return FALSE;
	}
	}

#undef LOAD_BASE_PATTERNS

	LogInfo("loaded patterns for build %lu", buildNumber);
	return TRUE;
}

// ==================== Runtime Variable Initialization ====================
BOOLEAN gl::RtVar::InitializeRuntimeVariables() {

	// detecting the version so it bypass this damn shit
	ULONG buildNumber = 0;
	const char* versionName = nullptr;
	GetWindowsVersion(&buildNumber, &versionName);

	if (!LoadPatternsForBuild(buildNumber)) {
		LogError("InitializeRuntimeVariables: Failed to load patterns for build %lu", buildNumber);
		return FALSE;
	}

	if (!Offsets::LoadOffsetsForBuild(buildNumber)) {
		LogError("InitializeRuntimeVariables: Failed to load structure offsets");
		return FALSE;
	}

	// Get ZwQuerySystemInformation
	UNICODE_STRING zwQueryString = RTL_CONSTANT_STRING(L"ZwQuerySystemInformation");
	ZwQuerySystemInformationPtr = (NTSTATUS(*)(SYSTEM_INFORMATION_CLASS, PVOID, ULONG, PULONG))MmGetSystemRoutineAddress(&zwQueryString);

	if (!ZwQuerySystemInformationPtr) {
		LogError("InitializeRuntimeVariables: Failed to get ZwQuerySystemInformation");
		return FALSE;
	}

	// here we go kernel base and size
	if (!GetKernelBaseNSize(&KernelBase, &KernelSize)) {
		LogError("InitializeRuntimeVariables: Couldn't get kernel base and size");
		return FALSE;
	}

	LogVerbose("Kernel Base: %llx, Kernel Size: %llx", KernelBase, KernelSize);

	BOOLEAN res = TRUE;
	BOOLEAN tempRes = FALSE;

	// CcBcbProfiler
	tempRes = PatternSearchNtKernelSection(Pat::CcBcbProfilerSec, Pat::CcBcbProfilerPat, Pat::CcBcbProfilerMask, (uintptr_t*)&CcBcbProfilerPtr);
	LogPattern("%-40s: %s", "CcBcbProfilerPat", tempRes ? "SUCCESS" : "FAIL");
	res &= tempRes;

	// CcBcbProfiler2
	tempRes = PatternSearchNtKernelSection(Pat::CcBcbProfiler2Sec, Pat::CcBcbProfiler2Pat, Pat::CcBcbProfiler2Mask, (uintptr_t*)&CcBcbProfiler2Ptr);
	LogPattern("%-40s: %s", "CcBcbProfiler2Pat", tempRes ? "SUCCESS" : "FAIL");
	res &= tempRes;

	// KiMcaDeferredRecoveryService
	tempRes = PatternSearchNtKernelSection(Pat::KiMcaDeferredRecoveryServiceSec, Pat::KiMcaDeferredRecoveryServicePat, Pat::KiMcaDeferredRecoveryServiceMask, (uintptr_t*)&KiMcaDeferredRecoveryServicePtr);
	LogPattern("%-40s: %s", "KiMcaDeferredRecoveryServicePat", tempRes ? "SUCCESS" : "FAIL");
	res &= tempRes;

	// KiBalanceSetManagerDeferredRoutine
	tempRes = PatternSearchNtKernelSection(Pat::KiBalanceSetManagerDeferredRoutineSec, Pat::KiBalanceSetManagerDeferredRoutinePat, Pat::KiBalanceSetManagerDeferredRoutineMask, (uintptr_t*)&KiBalanceSetManagerDeferredRoutinePtr);
	LogPattern("%-40s: %s", "KiBalanceSetManagerDeferredRoutinePat", tempRes ? "SUCCESS" : "FAIL");
	res &= tempRes;

	// FaultingAddress
	tempRes = PatternSearchNtKernelSection(Pat::FaultingAddressSec, Pat::FaultingAddressPat, Pat::FaultingAddressMask, (uintptr_t*)&FaultingAddrPtr);
	LogPattern("%-40s: %s", "FaultingAddressPat", tempRes ? "SUCCESS" : "FAIL");
	res &= tempRes;

	// MmAccessFault
	tempRes = PatternSearchNtKernelSection(Pat::MmAccessFaultSec, Pat::MmAccessFaultPat, Pat::MmAccessFaultMask, (uintptr_t*)&MmAccessFaultPtr);
	LogPattern("%-40s: %s", "MmAccessFaultPat", tempRes ? "SUCCESS" : "FAIL");
	res &= tempRes;

	// KiSwInterruptDispatch
	tempRes = PatternSearchNtKernelSection(Pat::KiSwInterruptDispatchSec, Pat::KiSwInterruptDispatchPat, Pat::KiSwInterruptDispatchMask, (uintptr_t*)&KiSwInterruptDispatchPtr);
	LogPattern("%-40s: %s", "KiSwInterruptDispatchPat", tempRes ? "SUCCESS" : "FAIL");
	res &= tempRes;

	// Scan for encoded pointers
	uintptr_t KiWaitAlwaysCode = 0;
	uintptr_t KiWaitNeverCode = 0;
	uintptr_t MaxDataSizeCode = 0;
	uintptr_t MiVisibleStateCode = 0;
	uintptr_t KiBalanceSetManagerPeriodicDpcCode = 0;
	uintptr_t MmPteBaseCode = 0;

	size_t KiWaitAlwaysMatchedOff = Pat::KiWaitAlwaysOff;
	size_t KiWaitNeverMatchedOff = Pat::KiWaitNeverOff;
	size_t MiVisibleStateMatchedOff = Pat::MiVisibleStateOff;

	// KiWaitAlways (with fallback)
	const PatternCandidate kiWaitAlwaysCandidates[] = {
		{ Pat::KiWaitAlwaysPat,  Pat::KiWaitAlwaysMask,  Pat::KiWaitAlwaysOff },
		{ Pat::KiWaitAlwaysPat2, Pat::KiWaitAlwaysMask2, Pat::KiWaitAlwaysOff2 },
	};
	tempRes = PatternSearchNtKernelSectionFallback(Pat::KiWaitAlwaysSec, kiWaitAlwaysCandidates, RTL_NUMBER_OF(kiWaitAlwaysCandidates), &KiWaitAlwaysCode, &KiWaitAlwaysMatchedOff);
	LogPattern("%-40s: %s", "KiWaitAlwaysPat", tempRes ? "SUCCESS" : "FAIL");
	res &= tempRes;

	// KiWaitNever (with fallbacks)
	const PatternCandidate kiWaitNeverCandidates[] = {
		{ Pat::KiWaitNeverPat,  Pat::KiWaitNeverMask,  Pat::KiWaitNeverOff },
		{ Pat::KiWaitNeverPat2, Pat::KiWaitNeverMask2, Pat::KiWaitNeverOff2 },
		{ Pat::KiWaitNeverPat3, Pat::KiWaitNeverMask3, Pat::KiWaitNeverOff3 },
	};
	tempRes = PatternSearchNtKernelSectionFallback(Pat::KiWaitNeverSec, kiWaitNeverCandidates, RTL_NUMBER_OF(kiWaitNeverCandidates), &KiWaitNeverCode, &KiWaitNeverMatchedOff);
	LogPattern("%-40s: %s", "KiWaitNeverPat", tempRes ? "SUCCESS" : "FAIL");
	res &= tempRes;

	// MaxDataSize
	tempRes = PatternSearchNtKernelSection(Pat::MaxDataSizeSec, Pat::MaxDataSizePat, Pat::MaxDataSizeMask, &MaxDataSizeCode);
	LogPattern("%-40s: %s", "MaxDataSizePat", tempRes ? "SUCCESS" : "FAIL");
	res &= tempRes;

	// MiVisibleState (with optional fallback)
	const PatternCandidate miVisibleStateCandidates[] = {
		{ Pat::MiVisibleStatePat,  Pat::MiVisibleStateMask,  Pat::MiVisibleStateOff },
		{ Pat::MiVisibleStatePat2, Pat::MiVisibleStateMask2, Pat::MiVisibleStateOff2 },
	};
	tempRes = PatternSearchNtKernelSectionFallback(Pat::MiVisibleStateSec, miVisibleStateCandidates, RTL_NUMBER_OF(miVisibleStateCandidates), &MiVisibleStateCode, &MiVisibleStateMatchedOff);
	LogPattern("%-40s: %s", "MiVisibleStatePat", tempRes ? "SUCCESS" : "FAIL");
	res &= tempRes;

	// MmPteBase
	tempRes = PatternSearchNtKernelSection(Pat::MmPteBaseSec, Pat::MmPteBasePat, Pat::MmPteBaseMask, &MmPteBaseCode);
	LogPattern("%-40s: %s", "MmPteBasePat", tempRes ? "SUCCESS" : "FAIL");
	res &= tempRes;

	// KiBalanceSetManagerPeriodicDpc
	tempRes = PatternSearchNtKernelSection(Pat::KiBalanceSetManagerPeriodicDpcSec, Pat::KiBalanceSetManagerPeriodicDpcPat, Pat::KiBalanceSetManagerPeriodicDpcMask, &KiBalanceSetManagerPeriodicDpcCode);
	LogPattern("%-40s: %s", "KiBalanceSetManagerPeriodicDpcPat", tempRes ? "SUCCESS" : "FAIL");
	res &= tempRes;

	LogPattern("========================================"); // maybe its a lot cooler in output ?

	if (!res) {
		LogError("InitializeRuntimeVariables: One or more patterns failed to scan!");
		return FALSE;
	}

	// Decode pointers
	KiWaitAlwaysCode += KiWaitAlwaysMatchedOff;
	KiWaitNeverCode += KiWaitNeverMatchedOff;
	MaxDataSizeCode += Pat::MaxDataSizeOff;
	MiVisibleStateCode += MiVisibleStateMatchedOff;
	KiBalanceSetManagerPeriodicDpcCode += Pat::KiBalanceSetManagerPeriodicDpcOff;
	MmPteBaseCode += Pat::MmPteBaseOff;

	KiWaitAlwaysPtr = (ULONG64*)GetAbsAddrFromRel4B((unsigned int*)KiWaitAlwaysCode);
	KiWaitNeverPtr = (ULONG64*)GetAbsAddrFromRel4B((unsigned int*)KiWaitNeverCode);
	MaxDataSizePtr = (void*)GetAbsAddrFromRel4B((unsigned int*)MaxDataSizeCode);
	MiVisibleStatePtr = (void*)GetAbsAddrFromRel4B((unsigned int*)MiVisibleStateCode);
	MiVisibleStatePtr = (void*)((uintptr_t)MiVisibleStatePtr + Offsets::MiVisibleState::PointerAdjustment);
	KiBalanceSetManagerPeriodicDpcPtr = (KDPC*)GetAbsAddrFromRel4B((unsigned int*)KiBalanceSetManagerPeriodicDpcCode);
	Pte::MmPteBase = *(uintptr_t*)GetAbsAddrFromRel4B((unsigned int*)MmPteBaseCode);

	// Calculate PTE bases
	size_t selfRefIndex = (Pte::MmPteBase >> 39) & 0x1FF;
	uintptr_t base = Pte::MmPteBase;

	base |= (selfRefIndex << 30);
	Pte::MmPdeBase = base;
	base |= (selfRefIndex << 21);
	Pte::MmPdpteBase = base;
	base |= (selfRefIndex << 12);
	Pte::MmPml4eBase = base;

	Self::SelfBase = (uintptr_t)&__ImageBase;
	Self::SelfSize = (uintptr_t)&__end - Self::SelfBase;

	LogInfo("InitializeRuntimeVariables: All Success");

	return TRUE;
}
