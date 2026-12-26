#include "common.h"

#include "common.h"
#include "names/game.h"

extern s32 vif_copy_buffer(s32, s32, s32, s32, s32, s32);

/* Calls `vif_copy_buffer` for a 256x256 size. */
void vif_copy_buffer_256(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    vif_copy_buffer(arg0, arg1, arg2, 0x100, 0x100, arg3);
}
