#include "common.h"
#include "pal/global_0021DE54.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern u8 D_001EF191[];
extern u8 D_001F02D1[];

/* Test the selected availability byte when the state flag is clear. */
s32 pad_second_player_is_ready(void)
{
    const u8 *state = (const u8 *)first_player_pad;
    if (state[0x551] == 0) {
        if (state[0x550] != 0)
            return D_001EF191[0] == 0;
        return D_001F02D1[0] == 0;
    }
    return 0;
}
