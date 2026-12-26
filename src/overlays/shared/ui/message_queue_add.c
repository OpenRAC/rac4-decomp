#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_sprintf(s8 *, s8 *, ...);
extern s32 text_get(s32);
extern s32 message_count;
extern u8 message_queue_texts[];
extern s32 message_timers[];

/* While fewer than ten are queued, formats text 0x1877 with `value` into the next message slot
   and gives it a lifetime of 1800 ticks. */
void message_queue_add(s32 value) {
    s32 slot;

    if (message_count < 10) {
        libc_sprintf((s8 *)(message_queue_texts + message_count * 0x30), (s8 *)text_get(0x1877), value);
        slot = message_count;
        message_count = slot + 1;
        message_timers[slot] = 0x708;
    }
}
