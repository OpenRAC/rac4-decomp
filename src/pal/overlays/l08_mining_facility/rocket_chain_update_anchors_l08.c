/* cflags: -mvu0-use-vf0-vf9 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    f32 last[4];
    vu0_q *target;
    u8 pad14[0xC];
} Joint;

typedef struct {
    vu0_q chains[5][5];
    Joint joints[2];
    s32 chain_count;
    s32 joint_count;
    f32 rate;
    u8 pad1DC[4];
} Group;

typedef struct {
    s32 slot;
    u8 pad4[0x1C];
    Group groups[3];
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    vu0_q f0, position;
    u8 pad20[0xE0];
} Slot;

extern Slot *D_L08_00222714;
extern void moby_joint_world_position_pal(void *, s32, void *);

/* Keep the feet of the three legs on their targets. */
void rocket_chain_update_anchors_l08(Moby *moby) {
    Vars *vars = moby->vars;
    s32 i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < vars->groups[i].joint_count; j++) {
            if (j == 0) {
                moby_joint_world_position_pal(moby, i + 2, vars->groups[i].joints[0].target);
            } else if (j == 1) {
                *vars->groups[i].joints[1].target = D_L08_00222714[vars->slot].position;
                *vars->groups[i].joints[1].target = vu0_sub_z(*vars->groups[i].joints[1].target, vu0_lit_x(1.7f));
                *vars->groups[i].joints[1].target = vu0_add_z(*vars->groups[i].joints[1].target, vu0_lit_x(2.8f));
            }
            if (vu0_moved(*(vu0_q *)vars->groups[i].joints[j].last, *vars->groups[i].joints[j].target, vu0_lit_x(0.0f))) {
                *(vu0_q *)vars->groups[i].joints[j].last = *vars->groups[i].joints[j].target;
            }
        }
    }
}
