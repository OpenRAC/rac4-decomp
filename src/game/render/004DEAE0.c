#include "common.h"
#include "names/game_data.h"
typedef struct {
    u8 active;
    u8 pad[3];
    u32 color, unused, base;
    u8 tail[16];
} Row;
typedef struct {
    u8 pad[8];
    s16 count;
    u8 gap[0x12];
    Row *rows;
} Manager;
extern Manager *sprite_state;
extern s32 func_001633D0(void);
/* Gives every active star a random brightness around its base color. */
void func_004DEAE0(void)
{
    s32 i;
    for (i = 0; i < sprite_state->count; i++) {
        Row *star = sprite_state->rows + i;
        if (star->active) {
            s32 random = func_001633D0() >> 16;
            {
                s32 red = ((random & 0x1F00) << 10) - 0x202020;
                s32 green = (random & 0x1F0) << 6;
                s32 blue = (random & 0x1F) << 2;
                star->color = star->base + red + green + blue;
            }
        }
    }
}
