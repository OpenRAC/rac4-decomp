#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct S45E360_A {
    u8 pad0[0x18];
    s32 count;
} S45E360_A;

typedef struct S45E360_B {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0xA];
} S45E360_B;

extern S45E360_A message_state;
extern S45E360_B *message_table;

/* Returns the message table index of an id, or -1. */
s32 message_index_find(s32 id) {
    s32 index = -1;
    s32 i;

    for (i = 0; i < message_state.count; i++) {
        if (message_table[i].unk4 == id) {
            index = i;
            break;
        }
    }
    return index;
}
