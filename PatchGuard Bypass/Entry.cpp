/*
 * @file Entry.cpp
 * @brief Entry Point.
 */

#include "Include.hpp"
#include "Module.hpp"
#include "Global.hpp"
#include "Log.hpp"

extern "C" NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath) {
	UNREFERENCED_PARAMETER(DriverObject);
	UNREFERENCED_PARAMETER(RegistryPath);

	LogVerbose("DriverEntry: Driver Image Base: %llX", gl::RtVar::Self::SelfBase);
	LogVerbose("DriverEntry: Driver Image Size: %llx", gl::RtVar::Self::SelfSize);

	if (!wsbp::IsPatchGuardFucked()) {
		LogError("DriverEntry: Failed to bypass PatchGuard");
		return STATUS_UNSUCCESSFUL;
	}

	LogVerbose("Test #1: %p", KeDelayExecutionThread); // Yeah it is fine

	return STATUS_SUCCESS;
}