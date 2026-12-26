#include "common.h"
#include "names/pal/level_00.h"

typedef struct {
    u8 pad00[0x20];
    f32 x;
    f32 y;
    u8 pad28[0x54 - 0x28];
} OffsetRecord;

extern OffsetRecord ui_player_records[];

void func_L00_00622280(s32 index, f32 *x, f32 *y)
{
    if ((u32)index < 4) {
        *x = ui_player_records[index].x;
        *y = ui_player_records[index].y;
    } else {
        *x = 0.0f;
        *y = 0.0f;
    }
}
