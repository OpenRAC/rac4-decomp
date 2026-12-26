#include "common.h"
#include "names/game.h"

extern void vif_copy_buffer(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

/* Calls `vif_copy_buffer` for a 64x64 size. */
void vif_copy_buffer_64(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    vif_copy_buffer(arg0, arg1, arg2, 0x40, 0x40, arg3);
}
