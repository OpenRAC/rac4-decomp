/* cflags: -Wuninitialized */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/lobby/mp_message_queue_append.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

int mp_message_deferred_head = 0;
int mp_message_deferred_tail = 0;

/* Appends a message record to the end of a linked list, keeping the head pointer set. */
void mp_message_deferred_append(s32 record) {
    if (mp_message_deferred_tail != 0) {
        *(s32 *)((u8 *)mp_message_deferred_tail + 0x19C) = record;
    }
    mp_message_deferred_tail = record;
    if (mp_message_deferred_head == 0) {
        mp_message_deferred_head = record;
    }
}
