/*
 * @file Offsets.hpp
 * @brief Runtime structure offsets and version-aware accessors
 */

#pragma once

#include "../Include.hpp"

 // Forward declare version-specific includes
namespace Win10_22H2 { namespace MiSystemVaType {} }
namespace Win11_22H2 { namespace MiSystemVaType {} }
namespace Win11_23H2 { namespace MiSystemVaType {} }
namespace Win11_24H2_25H2_26H2 { namespace MiSystemVaType {} }

namespace Offsets {

	// ==================== Version Tracking ====================
	enum class WindowsVersion {
		Unknown,
		Win10_22H2,
		Win11_22H2,
		Win11_23H2,
		Win11_24H2_25H2_26H2
	};

	extern WindowsVersion CurrentVersion;

	// ==================== Structure Offsets ====================
	namespace MiVisibleState {
		extern size_t SystemVaTypeOffset;
		extern ptrdiff_t PointerAdjustment;
	}

	namespace Kprcb {
		extern size_t HalReservedOffset;
		extern size_t AcpiReservedOffset;
		extern size_t TimerTableOffset;
	}

	// ==================== Version-Aware MiVaType Accessors ====================
	namespace MiVaType {
		INT32 GetMiVaProcessSpace();
		INT32 GetMiVaBootLoaded();
		INT32 GetMiVaPagedPool();
		INT32 GetMiVaDriverImages();
	}

	// ==================== Initialization ====================
	BOOLEAN LoadOffsetsForBuild(ULONG buildNumber);

	// ==================== Helper Functions ====================
	inline UCHAR* GetSystemVaTypeArray(void* miVisibleStatePtr) {
		return (UCHAR*)((uintptr_t)miVisibleStatePtr + MiVisibleState::SystemVaTypeOffset);
	}

	inline ULONG64* GetHalReserved(void* kprcbPtr) {
		return (ULONG64*)((uintptr_t)kprcbPtr + Kprcb::HalReservedOffset);
	}

	inline void** GetAcpiReserved(void* kprcbPtr) {
		return (void**)((uintptr_t)kprcbPtr + Kprcb::AcpiReservedOffset);
	}

	inline KTIMER_TABLE* GetTimerTable(void* kprcbPtr) {
		return (KTIMER_TABLE*)((uintptr_t)kprcbPtr + Kprcb::TimerTableOffset);
	}
}