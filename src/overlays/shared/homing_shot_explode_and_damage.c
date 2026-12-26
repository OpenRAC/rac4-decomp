/* cflags: -O2 -G8 -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xBC - 0x21];
    s16 cls;
} Target;

typedef struct {
    u8 pad0[0x18];
    s32 damage;
    u8 pad1C[0x2C - 0x1C];
    f32 blast_radius;
    u8 pad30[8];
    Target *target;
} BlastVars;

typedef struct {
    u8 pad0[0x18];
    u8 f18;
    u8 f19;
    u8 pad1A[0x30 - 0x1A];
} HitQuery;

extern void explosion_spawn(u128, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u128);
extern void damage_record_init(void *, u8 *, s32, u128, f32);
extern void coll_test_sphere(void *, s32, f32, Target *, void *);
extern u128 D_00222B50;
f32 D_00221AD4 = 0.5f;

/* Set off the moby's explosion where it is, then damage what is around it. */
void homing_shot_explode_and_damage(u8 *moby, u128 *pos) {
    BlastVars *vars = *(BlastVars **)(moby + 0xAC);
    s32 flags;

    explosion_spawn(*pos, 0, 0, 0x14, 0x14, 0xA, 0x2D, 0, D_00221AD4, 0.0f, 0.0f, 2.0f,
                  0, 0, 0, 0, 1, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                  0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, D_00222B50);
    flags = 0x80800;
    if (!(vars->target != 0 && vars->target->state != 0xFE && vars->target->state != 0xFD &&
          (vars->target->cls == 0x10A9 || vars->target->cls == 0x263B))) {
        flags |= 1;
    }
    if (vars->blast_radius > 0.0f) {
        HitQuery query;

        damage_record_init(&query, moby, flags, D_00222B50, (f32)vars->damage);
        query.f18 = 3;
        query.f19 = 2;
        coll_test_sphere(moby + 0x10, 0, vars->blast_radius, vars->target, &query);
    }
}
