#include "common.h"
#include "names/core.h"

extern void snd_queue_command(s32, s32, void *, s32, s32);

// Send a message with id 8 and no payload.
void snd_queue_command_08(void) {
    snd_queue_command(8, 0, 0, 0, 0);
}
