#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct S45E360_A {
    u8 pad0[0x18];
    s32 count;
} S45E360_A;

typedef struct MessageEntry {
    u8 pad0[4];
    s16 id;
    u8 pad6[0xA];
} MessageEntry;

extern S45E360_A message_state;
extern MessageEntry *message_table;

/* Returns the message table index of an id, or -1. */
s32 message_index_find(s32 id) {
    s32 index = -1;
    s32 i;

    for (i = 0; i < message_state.count; i++) {
        if (message_table[i].id == id) {
            index = i;
            break;
        }
    }
    return index;
}
