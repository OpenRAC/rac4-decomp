/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    f32 scale;
    f32 lead;
} DamageRecord;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x13];
    u16 mode;
    u8 pad36[0x76];
    void *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad00[0x20];
    vu0_q aim;
    u8 pad30[0x34];
    Moby *target;
    u8 pad68[0x38];
    s32 bolt;
} TurretVars;

extern DamageRecord *moby_get_damage_vars(Moby *moby);
extern s32 up_vector_at(vu0_q *position, vu0_q *up, s32 bolt);
extern void moby_joint_world_position(Moby *moby, s32 bone, vu0_q *out);

/* Aims a turret at its target, in the turret's own frame; drops a target that is gone. */
void megaturret_aim_at_target(Moby *moby) {
    vu0_q inverse[3];
    vu0_q up;
    vu0_q muzzle;
    vu0_q aim;
    TurretVars *vars = moby->vars;
    DamageRecord *record = moby_get_damage_vars(vars->target);
    Moby *target;
    vu0_q delta;

    up_vector_at(&moby->position, &up, vars->bolt);
    aim = vars->target->position;
    if (record != 0) {
        aim = vu0_add_xyz(aim, vu0_scale_f(((vu0_q *)vars->target)[14], record->lead));
    }
    target = vars->target;
    if (target == 0 || target->state == 0xFE || target->state == 0xFD || !(target->mode & 0x1000)) {
        moby->state = 3;
        vars->target = 0;
    } else {
        moby_joint_world_position(moby, 0, &muzzle);
        delta = vu0_sub_xyz(aim, muzzle);
        vu0_transpose3(inverse, moby->basis);
        vars->aim = vu0_turn(delta, inverse);
    }
}
