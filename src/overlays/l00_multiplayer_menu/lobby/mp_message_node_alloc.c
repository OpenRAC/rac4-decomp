#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 mp_message_free_list = 0;

/* Pop the head of the free list and clear its link. */
s32 mp_message_node_alloc(void) {
    s32 head = mp_message_free_list;

    if (head != 0) {
        mp_message_free_list = (*(s32 *)((u8 *)head + 0x19C));
        (*(s32 *)((u8 *)head + 0x19C)) = 0;
    }
    return head;
}
