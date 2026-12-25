/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 func_00158A30(s32, s32, s32);

/* Sends sound command 0x40 with no data and waits for it. */
void snd_send_sync_command_40(void) {
    func_00158A30(0x40, 0, 0);
}
