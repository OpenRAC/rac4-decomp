#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 message_table;


extern s32 text_get(s32);

/* Returns 1 when the text pointer for the id equals the value stored at `message_table`. */
s32 func_0045DF28(s32 id) {
    return text_get(id) == message_table;
}
