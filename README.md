# PatchGuard Bypass

This repo is a full PatchGuard bypass for Windows 10 22H2 - Windows 11 21H2-26H2.

This is a reimplementation/study based on the original developer's work 
The original is [NeoMaster831/kurasagi](https://github.com/NeoMaster831/kurasagi).

All I did is make it support all versions of Windows 11 down to Windows 10 22H2,
and also fixed some issues.

Also, do **not** run this if hypervisor-based security features are running! It
will crash due to [`Util\Memory.cpp`](Util/Memory.cpp).

**Disclaimer:** This is only for educational purposes only.

If you crashed with `0x109`, `CRITICAL_STRUCTURE_CORRUPTION`, 
please create issue with your windows version and explain exeactly what happen , you also create issue here [original developer's repo](https://github.com/NeoMaster831/kurasagi/issues).
Or if you crash with anything else, create an issue with it and include your
exact Windows version.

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