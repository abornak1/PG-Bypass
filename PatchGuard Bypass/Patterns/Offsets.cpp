/*
 * @file Offsets.cpp
 * @brief Implementation of version-aware offset system
 */

#include "Offsets.hpp"
#include "../Log.hpp"
#include "Struct.hpp"

 // ==================== Global State ====================
Offsets::WindowsVersion Offsets::CurrentVersion = Offsets::WindowsVersion::Unknown;
size_t Offsets::MiVisibleState::SystemVaTypeOffset = 0;
ptrdiff_t Offsets::MiVisibleState::PointerAdjustment = 0;
size_t Offsets::Kprcb::HalReservedOffset = 0;
size_t Offsets::Kprcb::AcpiReservedOffset = 0;
size_t Offsets::Kprcb::TimerTableOffset = 0;

// ==================== Offset Loader ====================
BOOLEAN Offsets::LoadOffsetsForBuild(ULONG buildNumber) {

	//LogInfo("Strcut: Loading structure offsets for build %lu", buildNumber);

	switch (buildNumber) {
	case 19041:
	case 19042:
	case 19043:
	case 19044:
	case 19045:
	{
		CurrentVersion = WindowsVersion::Win10_22H2;
		MiVisibleState::SystemVaTypeOffset = 0xAC8;
		MiVisibleState::PointerAdjustment = -0x18;
		Kprcb::HalReservedOffset = 0x48;
		Kprcb::AcpiReservedOffset = 0xe0;
		Kprcb::TimerTableOffset = 0x3940;
		//LogInfo("LoadOffsetsForBuild: Loaded Win10 22H2 offsets");
		break;
	}
	case 22000:
	case 22621:
	{
		CurrentVersion = WindowsVersion::Win11_22H2;
		MiVisibleState::SystemVaTypeOffset = 0xAD8;
		MiVisibleState::PointerAdjustment = -0x18;
		Kprcb::HalReservedOffset = 0x48;
		Kprcb::AcpiReservedOffset = 0xe0;
		Kprcb::TimerTableOffset = 0x3C00;
		//LogInfo("LoadOffsetsForBuild: Loaded Win11 22H2 offsets");
		break;
	}
	case 22631:
	{
		CurrentVersion = WindowsVersion::Win11_23H2;
		MiVisibleState::SystemVaTypeOffset = 0xAD8;
		MiVisibleState::PointerAdjustment = -0x18;
		Kprcb::HalReservedOffset = 0x48;
		Kprcb::AcpiReservedOffset = 0xe0;
		Kprcb::TimerTableOffset = 0x3C00;
		//LogInfo("LoadOffsetsForBuild: Loaded Win11 23H2 offsets");
		break;
	}
	case 26100:
	case 26200:
	case 26300:
	{
		CurrentVersion = WindowsVersion::Win11_24H2_25H2_26H2;
		MiVisibleState::SystemVaTypeOffset = 0x1468;
		Kprcb::HalReservedOffset = 0x48;
		Kprcb::AcpiReservedOffset = 0xe0;
		Kprcb::TimerTableOffset = 0x4100;
		//LogInfo("LoadOffsetsForBuild: Loaded Win11 24H2/25/26 offsets");
		break;
	}
	default:
	{
		//LogError("LoadOffsetsForBuild: Unsupported build %lu", buildNumber);
		return FALSE;
	}
	}

	return TRUE;
}

// ==================== MiVaType Version-Aware Getters ====================

INT32 Offsets::MiVaType::GetMiVaProcessSpace() {
	switch (CurrentVersion) {
	case WindowsVersion::Win10_22H2:
		return Win10_22H2::MiSystemVaType::MiVaProcessSpace;
	case WindowsVersion::Win11_22H2:
		return Win11_22H2::MiSystemVaType::MiVaProcessSpace;
	case WindowsVersion::Win11_23H2:
		return Win11_23H2::MiSystemVaType::MiVaProcessSpace;
	case WindowsVersion::Win11_24H2_25H2_26H2:
		return Win11_24H2_25H2_26H2::MiSystemVaType::MiVaProcessSpace;
	default:
		return -1;
	}
}

INT32 Offsets::MiVaType::GetMiVaBootLoaded() {
	switch (CurrentVersion) {
	case WindowsVersion::Win10_22H2:
		return Win10_22H2::MiSystemVaType::MiVaBootLoaded;
	case WindowsVersion::Win11_22H2:
		return Win11_22H2::MiSystemVaType::MiVaBootLoaded;
	case WindowsVersion::Win11_23H2:
		return Win11_23H2::MiSystemVaType::MiVaBootLoaded;
	case WindowsVersion::Win11_24H2_25H2_26H2:
		return Win11_24H2_25H2_26H2::MiSystemVaType::MiVaBootLoaded;
	default:
		return -1;
	}
}

INT32 Offsets::MiVaType::GetMiVaDriverImages() {
	switch (CurrentVersion) {
	case WindowsVersion::Win10_22H2:
		return Win10_22H2::MiSystemVaType::MiVaDriverImages;
	case WindowsVersion::Win11_22H2:
		return Win11_22H2::MiSystemVaType::MiVaDriverImages;
	case WindowsVersion::Win11_23H2:
		return Win11_23H2::MiSystemVaType::MiVaDriverImages;
	case WindowsVersion::Win11_24H2_25H2_26H2:
		return Win11_24H2_25H2_26H2::MiSystemVaType::MiVaDriverImages;
	default:
		return -1;
	}
}

INT32 Offsets::MiVaType::GetMiVaPagedPool() {
	switch (CurrentVersion) {
	case WindowsVersion::Win10_22H2:
		return Win10_22H2::MiSystemVaType::MiVaPagedPool;
	case WindowsVersion::Win11_22H2:
		return Win11_22H2::MiSystemVaType::MiVaPagedPool;
	case WindowsVersion::Win11_23H2:
		return Win11_23H2::MiSystemVaType::MiVaPagedPool;
	case WindowsVersion::Win11_24H2_25H2_26H2:
		return Win11_24H2_25H2_26H2::MiSystemVaType::MiVaPagedPool;
	default:
		return -1;
	}
}
