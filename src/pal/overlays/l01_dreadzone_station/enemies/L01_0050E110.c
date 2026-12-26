#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/resident_data.h"

extern s32 D_0021E8A4;
extern s32 coop_campaign_active;
extern s32 game_frame_count;
extern s16 D_0024AE4C[];
extern void *squad_get_pal(void);

// Every other tick, when no global blocks it, picks a direction (-1/0/1) from the input flags and, if one applies, latches it in the linked block.
void func_L01_0050E110(void *object) {
    u8 *linked = *(u8 **)((u8 *)object + 0xAC);
    u8 *state = squad_get_pal();
    s32 counter;
    s32 dir;
    s32 id;

    if (D_0021E8A4 == 0 && coop_campaign_active == 0 && state[3] != 0 && D_0024AE4C[0] == 0) {
        counter = *(s32 *)(linked + 2080) + 1;
        *(s32 *)(linked + 2080) = counter;
        if (counter & 1) {
            dir = -1;
            if (*(u32 *)(state + 0x1E0) & 1) {
                dir = 1;
            } else if (*(u32 *)(state + 0x1E4) & 1) {
                dir = 0;
            } else if (state[3] != 0) {
                dir = *(s32 *)(linked + 2096) ^ 1;
            }
            id = -1;
            if (dir == 0) {
                id = 10398;
            } else if (dir == 1) {
                id = 10403;
            }
            if (id >= 0) {
                *(s32 *)(state + 0x18) = game_frame_count;
                *(s32 *)(linked + 0x810) = game_frame_count;
                *(s32 *)(linked + 2096) = dir;
            }
        }
    }
}
