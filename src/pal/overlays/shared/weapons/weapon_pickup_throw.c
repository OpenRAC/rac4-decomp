/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    s32 owner;
    u8 *f4;
    s16 f8;
    s16 fA;
    u8 padC[0x14];
    vu0_q velocity;
} WeaponPickupVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0x10];
    u8 f30;
    u8 f31;
    s16 f32_;
    u8 pad34[0x78];
    WeaponPickupVars *vars;
} Moby;

extern Moby *moby_spawn_pal(s32, s32);
extern void func_00474368(void *, s32, s32);
extern void weapon_pickup_init(Moby *);
extern s32 weapon_pickup_spawn_weapon_model(Moby *);

/* Throws a new object from a place along a direction over the ground, rising a little, for its owner. */
Moby *weapon_pickup_throw(vu0_q pos, vu0_q direction, s32 owner, s32 kind) {
    Moby *moby = moby_spawn_pal(0x2104, 0x80);

    if (moby) {
        WeaponPickupVars *vars = moby->vars;

        moby->f30 = 0x40;
        moby->pos = pos;
        moby->f32_ = 0;
        moby->f31 = 0;
        vars->fA = -1;
        vars->owner = owner;
        vars->f8 = kind;
        vars->velocity = vu0_resize_xy(&direction, 0.10000001f);
        vars->velocity = vu0_set_z(vars->velocity, vu0_const_x(0x3DCCCCCE));
        weapon_pickup_init(moby);
        if (weapon_pickup_spawn_weapon_model(moby)) {
            moby->pos = vu0_add_z(moby->pos, vu0_float_x(*(f32 *)(vars->f4 + 0xC) * 0.0009765625f));
            func_00474368(moby, 4, -1);
        }
    }
    return moby;
}
