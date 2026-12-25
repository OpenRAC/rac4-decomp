/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 func_00158A30(s32, s32, s32);

/* Sends sound command 0x3D with no data and waits for it. */
void snd_send_sync_command_3d(void) {
    func_00158A30(0x3D, 0, 0);
}
