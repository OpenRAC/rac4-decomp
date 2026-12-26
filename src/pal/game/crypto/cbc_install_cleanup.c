#include "common.h"
#include "names/pal/game.h"

s32 cbc_install_cleanup(void *p) {
    extern void D_003FDBC0(void);
    *(u32*)((u8*)p + 8) = (u32)&D_003FDBC0;
    return 0;
}
