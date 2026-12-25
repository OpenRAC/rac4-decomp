/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 func_00158A30(s32, s32, s32);

/* Sends sound command 0x5B with no data and waits for it. */
void snd_send_sync_command_5b(void) {
    func_00158A30(0x5B, 0, 0);
}
