#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct HeroMethods HeroMethods;
struct HeroMethods {
    char _p0[0x3C];
    s32 (*set_state)(void *, s32, s32, s32, s32);
};

typedef struct {
    u8 pad00[0x14];
    HeroMethods *ops;
    u8 pad18[0x188];
    u128 velocity;
    u8 pad1B0[0x8];
    f32 f1B8;
    u8 pad1BC[0x1FE];
    s16 f3BA;
    u8 pad3BC[0x76];
    u8 f432;
    u8 pad433[0x215];
    s32 f648;
    u8 pad64C[0x14B8];
    s32 f1B04;
    u8 pad1B08[0x186];
    u8 f1C8E;
    u8 pad1C8F[0x7D];
    u8 f1D0C;
    u8 pad1D0D[0x60B];
    s32 held_item;
    u8 pad231C[0x2A8];
    f32 f25C4;
    u8 pad25C8[0x4];
    s32 state;
    s32 f25D0;
    u8 pad25D4[0x8D];
    u8 f2661;
    u8 pad2662[0x77A];
    s32 f2DDC;
    u8 pad2DE0[0x28];
    f32 f2E08;
} Hero;

extern u128 vector_limit_length(u128, f32);
extern s32 hero_get_weapon_anim(void *, s32);
extern void hero_read_stick_movement(void *, s32, f32);
extern void hero_set_anim(void *, s32, s32, s32, f32);
extern f32 seconds_per_frame;
extern s32 D_00220C64;

/* Clears +0x2DDC and calls `hero_read_stick_movement`; then, depending on the f32s at +0x2E08 and +0x1B8, calls the f3C method of
 * p->ops with 2, 3 or 0 and on success calls `hero_set_anim` with id 7 (and 0x56), 9, or `hero_get_weapon_anim`(p, 0). */
void hero_check_start_walking(Hero *p)
{
    s32 n;

    p->f2DDC = 0;
    hero_read_stick_movement(p, 0, 1.0f);
    if (p->f2E08 > 0.3f && p->f3BA == 0) {
        if (p->f432 != 0 || p->f2661 != 0) {
            p->ops->set_state(p, 2, 1, 0, 1);
            return;
        }
        if (p->ops->set_state(p, 2, 0, 0, 1) != 0) {
            p->f25D0 = 1;
            n = 7;
            if (p->f1D0C >= 5) {
                n = 12;
            }
            hero_set_anim(p, 7, D_00220C64, 0, n);
            if (p->held_item == 2) {
                hero_set_anim(p, 0x56, D_00220C64, 0, n);
            }
            p->f1C8E = 1;
        }
        return;
    }
    if ((seconds_per_frame * 3.0f * p->f25C4 < p->f1B8 && p->f1D0C >= 3) || p->state == 0x10) {
        if (p->ops->set_state(p, 3, 0, 0, 1) != 0) {
            hero_set_anim(p, 9, 0, 0, -1.0f);
            p->velocity = vector_limit_length(p->velocity, seconds_per_frame * 5.0f * p->f25C4);
        }
    } else if (p->f1D0C >= 11 || (p->f648 & 2)) {
        p->f1B04 = 0;
        if (p->ops->set_state(p, 0, 0, 0, 1) != 0) {
            hero_set_anim(p, hero_get_weapon_anim(p, 0), 0, 0, -2.0f);
        }
    }
}
