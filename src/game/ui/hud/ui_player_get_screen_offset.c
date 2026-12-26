#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad00[0x20];
    f32 x;
    f32 y;
    u8 pad28[0x54 - 0x28];
} OffsetRecord;

extern OffsetRecord ui_player_records[];

/* Gives the x and y offsets of one of the four records, or zeros for any other index. */
void ui_player_get_screen_offset(s32 index, f32 *x, f32 *y)
{
    if ((u32)index < 4) {
        *x = ui_player_records[index].x;
        *y = ui_player_records[index].y;
    } else {
        *x = 0.0f;
        *y = 0.0f;
    }
}
