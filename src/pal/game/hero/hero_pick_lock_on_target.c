/* cflags: -O2 -G8 -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct Moby {
    u8 p0[0x10];
    vu0_q position;
} Moby;

typedef struct Player {
    vu0_q p0[2];
    vu0_q aim;
    u8 p30[0xA0 - 0x30];
    vu0_q pos;
    u8 pB0[0xB8 - 0xB0];
    f32 angle;
    u8 pBC[0x1790 - 0xBC];
    vu0_q target;
    f32 targetAngle;
    u8 p17A4[0x1810 - 0x17A4];
    vu0_q toTarget;
    u8 p1820[0x1834 - 0x1820];
    Moby *locked;
    s32 lockDone;
    f32 lockAngle;
    u8 p1840[0x1848 - 0x1840];
    Moby *held;
    u8 p184C[0x266D - 0x184C];
    u8 keepHeld;
    u8 p266E[0x2E08 - 0x266E];
    f32 stick_length;
} Player;

extern void hero_read_stick_movement(Player *, s32, f32);
extern Moby *auto_aim_find_target(Player *, f32, f32, vu0_q *, s32, s32, f32, f32);
extern f32 math_atan2_pal(f32, f32);
extern void hero_set_point_height(Player *, vu0_q *, vu0_q *, f32);

// Picks a lock-on target (the held one or a search result) and stores its angle and offset, else the aim vector.
void hero_pick_lock_on_target(Player *hero, f32 range, f32 b, f32 c)
{
    vu0_q aim;
    vu0_q offset;
    f32 angle;
    Moby *target;

    if (hero->lockDone != 0)
        return;
    aim = hero->aim;
    angle = hero->angle;
    if (hero->stick_length > 0.5f) {
        hero_read_stick_movement(hero, 0, 1.0f);
        hero->lockDone = 1;
        aim = hero->target;
        hero->locked = NULL;
        angle = hero->targetAngle;
    }
    if (hero->keepHeld == 0 && hero->held != NULL)
        target = hero->held;
    else
        target = auto_aim_find_target(hero, range, angle, &aim, -1, 0, b, c);
    if (target != NULL && (hero->locked == NULL || hero->lockDone != 0)) {
        hero->lockAngle = math_atan2_pal(vec_x(target->position) - vec_x(hero->pos), vec_y(target->position) - vec_y(hero->pos));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(offset) : "0"(target->position), "j"(hero->pos));
        hero->toTarget = offset;
        hero->locked = target;
        if (hero->keepHeld != 0)
            hero->held = target;
    } else {
        hero->lockAngle = angle;
        hero->toTarget = aim;
    }
    hero_set_point_height(hero, &hero->toTarget, &hero->toTarget, 0.0f);
}
