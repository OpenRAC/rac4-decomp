#include "common.h"
#include "names/level_00.h"

extern s32 func_15DB80(s32, s32);
extern s32 func_L00_00773230(s32, s32);
extern s32 mp_session;
extern s32 D_003B16D0[];

/* Records the memory range at arg0 of the given size, allocates 0x90 bytes from it and builds
   the multiplayer lobby there. */
void func_L00_007731A0(s32 memory, s32 size) {
    D_003B16D0[4] = memory + size;
    D_003B16D0[1] = memory;
    mp_session = func_L00_00773230(func_15DB80(0x90, memory), size);
}
