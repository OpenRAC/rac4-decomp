#include "vu0.h"

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
} Moby;

typedef struct Player {
    u8 pad00[0xA0];
    vu0_q position;
    u8 padB0[8];
    f32 heading;
    u8 padBC[0x19FC - 0xBC];
    Moby *target;
} Player;

/* Level 01 returns the address of the first player here. */
extern Player *func_L01_0066AA70(void);
extern f32 func_00454208(f32 x, f32 y);
extern f32 func_00454370(f32 angle, f32 current);

/* Check the player's current target and optionally require its bearing
 * to be within one degree of the player's heading. The caller must pass
 * a player as the slot is read before the position fallback. */
s32 func_L01_00458120(Player *player, Moby *other, s32 checkHeading)
{
    Moby *target;
    Player *base;
    f32 tolerance;
    f32 angle;

    target = player->target;
    if (target == NULL || target != other) {
        return 0;
    }
    if (checkHeading == 0) {
        return 1;
    }
    base = player;
    if (player == NULL) {
        base = func_L01_0066AA70();
    }
    do {
        angle = func_00454208(vec_x(target->position) - vec_x(base->position),
                              vec_y(target->position) - vec_y(base->position));
        angle = func_00454370(angle, player->heading);
    } while (0);
    tolerance = 0.017453292f;
    if (fabs_asm(angle) < tolerance) {
        return 1;
    }
    return 0;
}
