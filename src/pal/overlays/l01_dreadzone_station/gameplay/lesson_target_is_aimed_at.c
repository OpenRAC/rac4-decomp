#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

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
extern f32 math_atan2_pal(f32 x, f32 y);
extern f32 angle_sub_pal(f32 angle, f32 current);

/* Check the player's current target and optionally require its bearing
 * to be within one degree of the player's heading. The caller must pass
 * a player as the slot is read before the position fallback. */
s32 lesson_target_is_aimed_at(Player *player, Moby *other, s32 checkHeading)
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
        angle = math_atan2_pal(vec_x(target->position) - vec_x(base->position),
                              vec_y(target->position) - vec_y(base->position));
        angle = angle_sub_pal(angle, player->heading);
    } while (0);
    tolerance = 0.017453292f;
    if (fabs_asm(angle) < tolerance) {
        return 1;
    }
    return 0;
}
