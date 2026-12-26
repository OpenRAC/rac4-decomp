#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_L00_005BCAE0(void *, s32, s32);
extern u8 moby_preview_scene[];
s32 D_0021E4CC = 0;
s8 moby_preview_active = 0;
s32 D_0021E4D0 = 0;

// Reset the global state and clear the 0x50-byte buffer.
void moby_preview_reset(void) {
    D_0021E4CC = 0x404040;
    moby_preview_active = 0;
    D_0021E4D0 = 0;
    func_L00_005BCAE0(moby_preview_scene, 0, 0x50);
}
