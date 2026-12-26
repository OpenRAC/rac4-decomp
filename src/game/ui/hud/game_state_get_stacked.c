#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { s32 v; s32 f4; s32 f8; } GameStateEntry;
extern GameStateEntry game_state_stack[];
s32 game_state_stack_count = 0;

/* Word 0 of entry `game_state_stack_count` - 1 of the 12-byte table `game_state_stack`, or -2 when `game_state_stack_count` is 0. */
s32 game_state_get_stacked(void) {
    if (game_state_stack_count != 0) {
        return game_state_stack[game_state_stack_count - 1].v;
    }
    return -2;
}
