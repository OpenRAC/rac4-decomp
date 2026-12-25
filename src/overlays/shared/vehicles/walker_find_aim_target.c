/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Kind;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[4];
    Kind *f24;
    u8 pad28[0x70];
    s32 f98;
    u8 pad9C[0x24];
    vu0_q fC0[4];
} Moby;

typedef struct {
    u8 pad0[0x2F1];
    u8 target_slots;
    u8 pad2F2[0x32];
    f32 f324;
    f32 f328;
    u8 pad32C[0x4C];
    Moby *targets[6];
} Vars;

typedef struct Hero Hero;

extern s32 D_002239D0[2];
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern void func_L01_004E7980(Moby *, s32);
extern Moby *func_L01_0068E5D8(Hero *, vu0_q *, vu0_q *, s32, Moby **, f32, f32, f32, f32, f32);

/* The third row of a basis scaled by 1. */
static __inline__ vu0_q ahead(const vu0_q *m) {
    return vu0_scale_xyz(m[2], vu0_const_x(0x3F800000));
}
/* Finds what the turret aims at, first without the objects it is held by (their collision is taken away for the
 * search), then with all of them. Leaves the way it looks. */
Moby *walker_find_aim_target(Moby *moby, Vars *vars, Hero *hero, vu0_q *out) {
    Moby *ignored[8];
    u8 collision_removed[8];
    vu0_q origin, direction;
    Moby *found;
    s32 count, i, j;

    if (vars->target_slots == 0) {
        if (out != 0) {
            *out = vector_from_angles(D_002239D0, 1.0f, vars->f324, -vars->f328);
        }
        return 0;
    }
    count = 0;
    for (i = 0; i < 6; i++) {
        Moby *other = vars->targets[i];

        if (other != 0) {
            for (j = 0; j < count && ignored[j] != other; j++) {
            }
            if (j >= count) {
                ignored[count] = other;
                if (other->f98 != 0) {
                    other->f98 = 0;
                    collision_removed[count] = 1;
                } else {
                    collision_removed[count] = 0;
                }
                count++;
            }
        }
    }
    ignored[count] = 0;
    direction = vector_from_angles(D_002239D0, 1.0f, vars->f324, -vars->f328);
    origin = vu0_add_xyz(moby->f10, ahead(moby->fC0));
    func_L01_004E7980(moby, 0);
    found = func_L01_0068E5D8(hero, &origin, &direction, 0, ignored, 0.08726646f, 0.17453292f, 64.0f, 0.6981317f, 0.7853982f);
    for (j = 0; j < count; j++) {
        if (collision_removed[j] != 0) {
            ignored[j]->f98 = ignored[j]->f24->f10;
        }
    }
    if (found == 0) {
        found = func_L01_0068E5D8(hero, &origin, &direction, 0, 0, 0.08726646f, 0.17453292f, 64.0f, 0.6981317f, 0.7853982f);
    }
    func_L01_004E7980(moby, 1);
    if (out != 0) {
        *out = direction;
    }
    return found;
}
