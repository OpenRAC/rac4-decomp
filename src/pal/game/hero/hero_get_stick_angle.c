#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern s32 game_state;
extern f32 math_atan2_pal(f32, f32);

/* Returns the direction of the hero's stick in degrees, or 360 when the stick is near center. In
   mode 4 or with button 0x10 held, a second axis pair is added. */
f32 hero_get_stick_angle(const void *hero)
{
    const u8 *pad;
    const u8 *pad_data;
    f32 result;
    f32 length_squared;
    f32 x;
    f32 y;

    result = 360.0f;
    pad = *(const u8 **)((const u8 *)hero + 0x2F00);
    length_squared = *(f32 *)(pad + 0x140) * *(f32 *)(pad + 0x140) +
               *(f32 *)(pad + 0x144) * *(f32 *)(pad + 0x144);
    if (game_state == 4 || (*(s32 *)(pad + 0x1A0) & 0x10) != 0) {
        length_squared += *(f32 *)(pad + 0x148) * *(f32 *)(pad + 0x148) +
                    *(f32 *)(pad + 0x14C) * *(f32 *)(pad + 0x14C);
    }
    if (0.95f < length_squared) {
        pad_data = *(const u8 **)((const u8 *)hero + 0x2F00);
        x = *(f32 *)(pad_data + 0x140);
        y = *(f32 *)(pad_data + 0x144);
        if (game_state == 4 || (*(s32 *)(pad_data + 0x1A0) & 0x10) != 0) {
            x += *(f32 *)(pad_data + 0x148);
            y += *(f32 *)(pad_data + 0x14C);
        }
        result = math_atan2_pal(x, y) * 180.0f / 3.1415927f;
    }
    return result;
}
