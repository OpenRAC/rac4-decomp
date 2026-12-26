/* cflags: -G0 -malign-jumps=3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0x1A0];
    s32 mask;
} Controller;

typedef struct Player {
    u8 pad00[0xB8];
    f32 angle;
    u8 padBC[0x5F4 - 0xBC];
    s16 grounded;
    u8 pad5F6[0x1AE0 - 0x5F6];
    s32 mode;
    u8 pad1AE4[0x2318 - 0x1AE4];
    s32 state;
    u8 pad231C[0x2659 - 0x231C];
    u8 relative;
    u8 pad265A[0x2CE8 - 0x265A];
    f32 targetAngle;
    u8 pad2CEC[4];
    f32 target[4];
    u8 pad2D00[0x2F00 - 0x2D00];
    Controller *controller;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 playerIndex;
} Player;

extern s32 pad_button_remap_for_player(s32 button, s32 player);
extern f32 angle_distance(f32 angle, f32 target);
extern f32 hero_local_heading(Player *, const f32 *, s32);

/* Test the angular threshold when input or grounded movement permits it. */
s32 hero_turn_exceeds_angle(Player *player, f32 threshold)
{
    f32 distance;

    if (((player->controller->mask & pad_button_remap_for_player(1, player->playerIndex)) != 0
         && player->state != 1 && player->state != 14 && player->state != 15)
        || (player->mode != 0 && player->grounded != 0)) {
        if (player->relative)
            distance = fabs_asm(hero_local_heading(player, player->target, 0));
        else
            distance = angle_distance(player->angle, player->targetAngle);

        if (distance < threshold)
            return 0;
        return 1;
    }
    return 0;
}
