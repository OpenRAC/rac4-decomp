#include "common.h"
#include "names/game_data.h"

extern s32 message_table;


/* Returns whether the value is the table of the loaded messages. */
s32 func_004CF6C0(s32 arg0) {
    return arg0 == message_table;
}
