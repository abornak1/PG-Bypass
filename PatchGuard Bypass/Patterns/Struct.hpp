#pragma once

#include "../include.hpp"

namespace Win10_22H2 {

    namespace MiSystemVaType
    {
        constexpr INT32 MiVaUnused = 0x0;
        constexpr INT32 MiVaSessionSpace = 0x1;
        constexpr INT32 MiVaProcessSpace = 0x2;
        constexpr INT32 MiVaBootLoaded = 0x3;
        constexpr INT32 MiVaPfnDatabase = 0x4;
        constexpr INT32 MiVaNonPagedPool = 0x5;
        constexpr INT32 MiVaPagedPool = 0x6;
        constexpr INT32 MiVaSpecialPoolPaged = 0x7;
        constexpr INT32 MiVaSystemCache = 0x8;
        constexpr INT32 MiVaSystemPtes = 0x9;
        constexpr INT32 MiVaHal = 0xA;
        constexpr INT32 MiVaSessionGlobalSpace = 0xB;
        constexpr INT32 MiVaDriverImages = 0xC;
        constexpr INT32 MiVaSystemPtesLarge = 0xD;
        constexpr INT32 MiVaKernelStacks = 0xE;
        constexpr INT32 MiVaSecureNonPagedPool = 0xF;
        constexpr INT32 MiVaMaximumType = 0x10;
    }
}

namespace Win11_22H2 {

    namespace MiSystemVaType
    {
        constexpr INT32 MiVaUnused = 0x0;
        constexpr INT32 MiVaSessionSpace = 0x1;
        constexpr INT32 MiVaProcessSpace = 0x2;
        constexpr INT32 MiVaBootLoaded = 0x3;
        constexpr INT32 MiVaPfnDatabase = 0x4;
        constexpr INT32 MiVaNonPagedPool = 0x5;
        constexpr INT32 MiVaPagedPool = 0x6;
        constexpr INT32 MiVaSpecialPoolPaged = 0x7;
        constexpr INT32 MiVaSystemCache = 0x8;
        constexpr INT32 MiVaSystemPtes = 0x9;
        constexpr INT32 MiVaHal = 0xA;
        constexpr INT32 MiVaFormerlySessionGlobalSpace = 0xB;
        constexpr INT32 MiVaDriverImages = 0xC;
        constexpr INT32 MiVaSystemPtesLarge = 0xD;
        constexpr INT32 MiVaKernelStacks = 0xE;
        constexpr INT32 MiVaSecureNonPagedPool = 0xF;
        constexpr INT32 MiVaKernelShadowStacks = 0x10;
        constexpr INT32 MiVaKasan = 0x11;
        constexpr INT32 MiVaMaximumType = 0x12;
    }
}

namespace Win11_23H2 {

    namespace MiSystemVaType
    {
        constexpr INT32 MiVaUnused = 0x0;
        constexpr INT32 MiVaSessionSpace = 0x1;
        constexpr INT32 MiVaProcessSpace = 0x2;
        constexpr INT32 MiVaBootLoaded = 0x3;
        constexpr INT32 MiVaPfnDatabase = 0x4;
        constexpr INT32 MiVaNonPagedPool = 0x5;
        constexpr INT32 MiVaPagedPool = 0x6;
        constexpr INT32 MiVaSpecialPoolPaged = 0x7;
        constexpr INT32 MiVaSystemCache = 0x8;
        constexpr INT32 MiVaSystemPtes = 0x9;
        constexpr INT32 MiVaHal = 0xA;
        constexpr INT32 MiVaFormerlySessionGlobalSpace = 0xB;
        constexpr INT32 MiVaDriverImages = 0xC;
        constexpr INT32 MiVaSystemPtesLarge = 0xD;
        constexpr INT32 MiVaKernelStacks = 0xE;
        constexpr INT32 MiVaSecureNonPagedPool = 0xF;
        constexpr INT32 MiVaKernelShadowStacks = 0x10;
        constexpr INT32 MiVaKasan = 0x11;
        constexpr INT32 MiVaMaximumType = 0x12;
    }
}

namespace Win11_24H2_25H2_26H2 {

    namespace MiSystemVaType
    {
        constexpr INT32 MiVaUnused = 0x0;
        constexpr INT32 MiVaProcessSpace = 0x1;
        constexpr INT32 MiVaBootLoaded = 0x2;
        constexpr INT32 MiVaPfnDatabase = 0x3;
        constexpr INT32 MiVaNonPagedPool = 0x4;
        constexpr INT32 MiVaPagedPool = 0x5;
        constexpr INT32 MiVaNonCachedMappings = 0x6;
        constexpr INT32 MiVaSystemCache = 0x7;
        constexpr INT32 MiVaSystemPtes = 0x8;
        constexpr INT32 MiVaHal = 0x9;
        constexpr INT32 MiVaNonCachedMappingsLarge = 0xa;
        constexpr INT32 MiVaDriverImages = 0xb;
        constexpr INT32 MiVaSystemPtesLarge = 0xc;
        constexpr INT32 MiVaKernelStacks = 0xd;
        constexpr INT32 MiVaSecureNonPagedPool = 0xe;
        constexpr INT32 MiVaKernelShadowStacks = 0xf;
        constexpr INT32 MiVaSoftWsles = 0x10;
        constexpr INT32 MiVaSystemDataViews = 0x11;
        constexpr INT32 MiVaKernelControlFlowGuard = 0x12;
        constexpr INT32 MiVaKasan = 0x13;
        constexpr INT32 MiVaMaximumType = 0x14;
    }
}