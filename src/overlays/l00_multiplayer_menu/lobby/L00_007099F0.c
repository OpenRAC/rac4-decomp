#include "common.h"
#include "names/level_00.h"

s32 D_00220A0C = 0;
s32 mp_message_queue_head = 0;
s32 mp_message_queue_tail = 0;

/* Pops the head of the list and pushes it onto the free list. */
s32 func_L00_007099F0(void) {
    s32 head = mp_message_queue_head;

    if (head != 0) {
        mp_message_queue_head = *(s32 *)((u8 *)head + 0x19C);
        if (mp_message_queue_head == 0) {
            mp_message_queue_tail = 0;
        }
        *(s32 *)((u8 *)head + 0x19C) = D_00220A0C;
        D_00220A0C = head;
    }
    return head;
}
