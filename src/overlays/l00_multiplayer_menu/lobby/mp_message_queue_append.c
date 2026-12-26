#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 mp_message_queue_head = 0;
s32 mp_message_queue_tail = 0;

/* Append the object to the list, setting its link and the head. */
void mp_message_queue_append(s32 arg0) {
    s32 tail = mp_message_queue_tail;

    if (tail != 0) {
        (*(s32 *)((u8 *)tail + 0x19C)) = arg0;
    }
    mp_message_queue_tail = arg0;
    if (mp_message_queue_head == 0) {
        mp_message_queue_head = arg0;
    }
}
