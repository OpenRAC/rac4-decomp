/* cflags: -mno-split-addresses -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct Joint {
    u8 pad0[0x10];
    vu0_q position;
} Joint;

typedef struct Body Body;

typedef struct {
    u8 pad0[0x10];
    Joint *(*f10)(Body *);
} BodyVtable;

struct Body {
    u8 pad0[0x14];
    BodyVtable *vtable;
};

typedef struct {
    s32 anchor_uid;
    f32 f4;
    u8 pad8[8];
    s32 f10;
    u8 pad14[4];
    f32 f18;
    s32 f1C;
    u8 pad20[0x1C];
    s32 f3C;
} TeamBarrierVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31;
    s16 f32_;
    u8 pad34[0x78];
    TeamBarrierVars *pvars;
} Moby;

extern s32 current_level[];
extern Body *guber_find_by_id(s32);
extern f32 collision_ground_height(vu0_q, f32, f32, s32, s32);

static __inline__ Joint *joint_of(Body *body) {
    return body ? body->vtable->f10(body) : 0;
}

/* Sets the moby's start values and puts it at the height of its anchor or of the ground. */
void team_barrier_init(Moby *moby) {
    TeamBarrierVars *vars = moby->pvars;
    f32 height;

    vars->f10 = -1;
    vars->f1C = 10;
    vars->f18 = 1.0f;
    vars->f4 = 2.0f;
    vars->f3C = 0;
    if (current_level[0] == 0x29 || current_level[0] == 0x3D) {
        Joint *joint;

        height = vu0_lane_z(moby->position);
        joint = joint_of(guber_find_by_id(vars->anchor_uid));
        if (joint) {
            height = vu0_lane_z(joint->position);
        }
        moby->position = vu0_set_z(moby->position, vu0_float_x(height));
    } else {
        f32 ground_height = collision_ground_height(moby->position, 1.0f, 32.0f, 0, 0);
        moby->position = vu0_set_z(moby->position, vu0_float_x(ground_height));
    }
    moby->f30 = moby->f32_ = 0xFF;
    moby->state = 0;
}
