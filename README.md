# PatchGuard Bypass

> PG-Bypass aims to bypass (PatchGuard) at runtime on Windows 10 `22H2` and Windows 11 `21H2` through `26H2`.
> - HVCI has to be disabled when loading the driver or it will BSOD !!  
> - You can use [kdmapper](https://github.com/TheCruZ/kdmapper) to load the driver

**This is a reimplementation/study based on the original developer's work.**  
The original is [NeoMaster831/kurasagi](https://github.com/NeoMaster831/kurasagi).

All I did is make it support all versions of Windows 11 down to Windows 10 `22H2`,
and fixed some issues.

# Brief Explanation
PatchGuard, known as Kernel Patch Protection (KPP), is a Windows security feature that monitors selected areas of kernel memory for unauthorized changes. If PatchGuard detects a change to protected kernel code or data, Windows halts with a blue-screen error.

Bypassing PatchGuard could allow a kernel-mode rootkit to modify those protected areas without triggering that response. A rootkit could use this ability to hook kernel functions, hide running processes or loaded drivers, and interfere with what security tools report.

## Supported versions

| OS | Version | Status |
| --- | --- | --- |
| Windows 10 | 22H2 | Tested |
| Windows 11 | 21H2 | Tested |
| Windows 11 | 22H2 | Tested |
| Windows 11 | 23H2 | Tested |
| Windows 11 | 24H2 | Tested |
| Windows 11 | 25H2 | Tested |
| Windows 11 | 26H2 | Tested |

## Reporting crashes

If you encounter a crash, please open an issue with your exact Windows version
and build, the stop code, and a brief description of what happened just before
the crash.

If the stop code is `0x109` (`CRITICAL_STRUCTURE_CORRUPTION`), you can also report
it in the [original developer’s issue tracker](https://github.com/NeoMaster831/kurasagi/issues).

## Disclaimer

This is for educational purposes only. Please do not use it for unauthorized activity.
