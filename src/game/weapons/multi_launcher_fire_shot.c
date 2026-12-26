/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type1 Type1;
typedef struct MultiLauncherVars {
    vu0_q muzzle_positions[6];
    vu0_q aim_direction;
    vu0_q muzzle_center;
    u8 pad80[8];
    s32 owner;
    u8 pad8C[8];
    s32 f94;
    u8 pad98[0x15];
    u8 loaded_shots;
} MultiLauncherVars;
struct Type1 {
    u8 pad0[0xAC];
    MultiLauncherVars *fAC;
    u8 padB0[8];
    Type1 *fB8;
};

extern u8 multi_launcher_barrel_order[8];
void moby_joint_world_position(Type1 *, s32, vu0_q *);
Type1 *multi_launcher_shot_spawn(Type1 *, vu0_q *, vu0_q, vu0_q, vu0_q, s32, s32, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Fires a shot from the object's current muzzle, 0.3 of the barrel's direction added to its own. */
void multi_launcher_fire_shot(Type1 *self) {
    vu0_q m;
    vu0_q side;
    vu0_q dir;
    MultiLauncherVars *vars = self->fAC;
    s32 i = multi_launcher_barrel_order[vars->loaded_shots];
    Type1 *shot;
    s32 none = -1;

    moby_joint_world_position(self, i + 1, &m);
    side = unit_of(vu0_sub_xyz(*(vars->muzzle_positions + i), vars->muzzle_center));
    dir = unit_of(vu0_add_xyz(vars->aim_direction, vu0_scale_xyz(side, vu0_const_x(0x3E99999A))));
    shot = multi_launcher_shot_spawn(self, &m, side, *(vars->muzzle_positions + i), dir, vars->owner, none, 0.5f);
    if (shot != 0) {
        MultiLauncherVars *other = shot->fAC;

        shot->fB8 = self;
        other->f94 = none;
    }
}
