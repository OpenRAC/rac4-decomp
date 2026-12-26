#include "common.h"
#include "names/pal/game.h"

s32 ecb_install_cleanup(void *p) {
    extern void D_003FE278(void);
    *(u32*)((u8*)p + 8) = (u32)&D_003FE278;
    return 0;
}
