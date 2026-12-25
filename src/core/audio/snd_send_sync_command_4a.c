/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 func_00158A30(s32, s32, s32);

/* Sends sound command 0x4A with no data and waits for it. */
void snd_send_sync_command_4a(void) {
    func_00158A30(0x4A, 0, 0);
}
