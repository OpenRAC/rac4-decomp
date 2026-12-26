#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 mp_message_free_list = 0;
s32 mp_message_queue_head = 0;
s32 mp_message_queue_tail = 0;

/* Pops the head of the list and pushes it onto the free list. */
s32 mp_message_queue_pop(void) {
    s32 head = mp_message_queue_head;

    if (head != 0) {
        mp_message_queue_head = *(s32 *)((u8 *)head + 0x19C);
        if (mp_message_queue_head == 0) {
            mp_message_queue_tail = 0;
        }
        *(s32 *)((u8 *)head + 0x19C) = mp_message_free_list;
        mp_message_free_list = head;
    }
    return head;
}
