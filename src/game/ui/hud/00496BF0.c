/* cflags: -mno-split-addresses */
#include "game_mode_queries.h"

extern u8 func_00498100(s32 player);

/* Returns the byte at 0x1C of a player's UI record. */
u8 func_00496BF0(s32 player)
{
    return func_00498100(player);
}
