#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad[4];
    s16 id;
    u8 tail[10];
} Entry;

typedef struct {
    u8 pad[0x18];
    s32 count;
} Table;

extern Table message_state;
extern Entry *message_table;

/* Returns the message table index of an id, or -1. */
s32 message_index_find(s32 id)
{
    s32 result = -1;
    s32 i;

    for (i = 0; i < message_state.count; i++) {
        if (message_table[i].id == id) {
            result = i;
            break;
        }
    }
    return result;
}
