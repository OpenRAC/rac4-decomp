/* cflags: -Wuninitialized */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

int mp_message_queue_head = 0;
int mp_message_queue_tail = 0;

void mp_message_queue_append(s32 arg0) {
    if (mp_message_queue_tail != 0) {
        *(s32 *)((u8 *)mp_message_queue_tail + 0x19C) = arg0;
    }
    mp_message_queue_tail = arg0;
    if (mp_message_queue_head == 0) {
        mp_message_queue_head = arg0;
    }
}