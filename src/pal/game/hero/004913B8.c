#include "common.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad00[0xA8];
    u8 remap[0x100];
} Options;

extern s32 is_online_game;
extern Options D_00171DB8;

s32 func_004913B8(s32 button, s32 player)
{
    if (is_online_game != 1 && button == 1)
        return 3;
    if (D_00171DB8.remap[player]) {
        switch (button) {
        case 64:
            return 68;
        case 4:
        case 8:
            return 1;
        case 16:
            return 18;
        }
    }
    return button;
}
