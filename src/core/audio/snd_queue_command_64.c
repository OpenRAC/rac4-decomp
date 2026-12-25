/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern void func_00158C60(s32, s32, void *, s32, s32);

/* Queues sound command 0x64 with one word and no callback. */
void snd_queue_command_64(s32 value) {
    s32 payload = value;
    func_00158C60(0x64, 4, &payload, 0, 0);
}
