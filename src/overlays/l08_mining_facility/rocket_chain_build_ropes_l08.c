/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_08.h"
#include "names/levels.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x30 - 0x20];
    u8 f30;
    u8 pad31;
    u16 f32;
    u8 pad34[0x38 - 0x34];
    u64 light_word;
    u8 pad40[0xAC - 0x40];
    void *pvars;
    u8 padB0[0xF0 - 0xB0];
    vu0_q fF0;
} Moby;

typedef struct Node {
    vu0_f4 pos __attribute__((aligned(16)));
    u8 pad10[0x30 - 0x10];
    struct Node *links[2];
    f32 lengths[2];
    s32 count;
    Moby *moby;
    s32 pad48[2];
} Node;

typedef struct {
    vu0_f4 pos __attribute__((aligned(16)));
    Node *node;
    s32 pad14[3];
} Anchor;

typedef struct {
    Node nodes[5];
    Anchor anchors[2];
    s32 count;
    s32 anchorCount;
    f32 f1D8;
    f32 f1DC;
} Rope;

typedef struct {
    s32 f0;
    u8 pad4[0x20 - 4];
    Rope ropes[3];
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x100 - 0x20];
} Place;

typedef struct {
    Moby *previous_link;
} LinkVars;

typedef struct {
    Place *mobys;
} MobyList;

extern MobyList moby_list;
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern Moby *moby_spawn(s32, s32);
extern void moby_update_bounds(Moby *);

/* Builds the three ropes of a moby: count nodes each, linked at a set length, with a moby for every node but the last; the
 * first node is held at a point of the moby and the last at a place of the level. Returns 0 if a moby is missing. */
s32 rocket_chain_build_ropes_l08(Moby *moby, f32 length, s32 count, f32 a, f32 b) {
    Vars *vars = moby->pvars;
    s32 i;
    s32 j;
    vu0_q pos;

    for (i = 0; i < 3; i++) {
        vars->ropes[i].f1D8 = a;
        vars->ropes[i].f1DC = b;
        vars->ropes[i].count = count;
        for (j = 0; j < vars->ropes[i].count; j++) {
            if (j == 0) {
                moby_joint_world_position(moby, i + 2, &pos);
                *(vu0_q *)&vars->ropes[i].nodes[0].pos = pos;
            } else {
                pos = vu0_sub_z(pos, vu0_lit_x(1.7f));
                *(vu0_q *)&vars->ropes[i].nodes[j].pos = pos;
            }
            if (j == 0) {
                vars->ropes[i].nodes[0].links[0] = &vars->ropes[i].nodes[1];
                vars->ropes[i].nodes[0].lengths[0] = length;
                vars->ropes[i].nodes[0].count++;
            } else if (j == vars->ropes[i].count - 1) {
                vars->ropes[i].nodes[j].links[0] = &vars->ropes[i].nodes[j - 1];
                vars->ropes[i].nodes[j].lengths[0] = length;
                vars->ropes[i].nodes[j].count++;
            } else {
                vars->ropes[i].nodes[j].links[0] = &vars->ropes[i].nodes[j - 1];
                vars->ropes[i].nodes[j].lengths[0] = length;
                vars->ropes[i].nodes[j].count++;
                vars->ropes[i].nodes[j].links[1] = &vars->ropes[i].nodes[j + 1];
                vars->ropes[i].nodes[j].lengths[1] = length;
                vars->ropes[i].nodes[j].count++;
            }
            if (j < vars->ropes[i].count - 1) {
                vars->ropes[i].nodes[j].moby = moby_spawn(0x205A, 0x10);
                if (vars->ropes[i].nodes[j].moby == NULL) {
                    return 0;
                }
                vars->ropes[i].nodes[j].moby->f30 = moby->f30;
                vars->ropes[i].nodes[j].moby->f32 = moby->f32;
                vars->ropes[i].nodes[j].moby->position = pos;
                vars->ropes[i].nodes[j].moby->fF0 = moby->fF0;
                vars->ropes[i].nodes[j].moby->light_word = moby->light_word;
                ((LinkVars *)vars->ropes[i].nodes[j].moby->pvars)->previous_link = j != 0 ? vars->ropes[i].nodes[j - 1].moby : NULL;
                moby_update_bounds(vars->ropes[i].nodes[j].moby);
            } else {
                vars->ropes[i].nodes[j].moby = NULL;
            }
        }
        vars->ropes[i].anchors[0].node = &vars->ropes[i].nodes[0];
        vars->ropes[i].anchorCount++;
        *(vu0_q *)&vars->ropes[i].anchors[0].pos = *(vu0_q *)&vars->ropes[i].nodes[0].pos;
        vars->ropes[i].anchors[1].node = &vars->ropes[i].nodes[4];
        *(vu0_q *)&vars->ropes[i].anchors[1].pos = moby_list.mobys[vars->f0].position;
        *(vu0_q *)&vars->ropes[i].anchors[1].pos = vu0_sub_z(*(vu0_q *)&vars->ropes[i].anchors[1].pos, vu0_lit_x(1.7f));
        *(vu0_q *)&vars->ropes[i].nodes[4].pos = *(vu0_q *)&vars->ropes[i].anchors[1].pos = vu0_add_z(*(vu0_q *)&vars->ropes[i].anchors[1].pos, vu0_lit_x(2.8f));
        vars->ropes[i].anchorCount++;
    }
    return 1;
}
