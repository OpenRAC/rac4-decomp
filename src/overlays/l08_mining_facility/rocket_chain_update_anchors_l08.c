/* cflags: -mvu0-use-vf0-vf11 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_08.h"
#include "names/levels.h"

typedef struct {
    vu0_q last;
    vu0_q *point;
    s32 pad14[3];
} Node;

typedef struct {
    s32 path;
    u8 pad4[0x1AC];
    struct Chain {
        Node nodes[2];
        s32 f40;
        s32 count;
        u8 pad48[0x198];
    } chains[3];
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xE0];
} Path;

extern Path *moby_list;

extern void moby_joint_world_position(Moby *, s32, vu0_q *);

/* A node as it stands behind the start of vars: the rows of the chains are 0x1E0 apart, the nodes in a row 0x20. */
typedef struct {
    u8 pad0[0x1B0];
    Node node;
} Slot;

/* Keeps point as the node's last place when it has moved. */
static __inline__ void remember(u8 *row, s32 offset, vu0_q *point) {
    Slot *slot = (Slot *)(row + offset);

    if (vu0_moved(slot->node.last, *point, vu0_lit_x(0.0f))) {
        slot->node.last = *point;
    }
}

/* Refreshes the object's three chains of points: the first node follows a joint, the second stands on the path
 * a little above it, and every node remembers where it was last. */
void rocket_chain_update_anchors_l08(Moby *moby) {
    Vars *vars = moby->vars;
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < vars->chains[i].count; j++) {
            if (j == 0) {
                moby_joint_world_position(moby, i + 2, vars->chains[i].nodes[0].point);
            } else if (j == 1) {
                *vars->chains[i].nodes[1].point = moby_list[vars->path].pos;
                *vars->chains[i].nodes[1].point = vu0_sub_z(*vars->chains[i].nodes[1].point, vu0_lit_x(1.7f));
                *vars->chains[i].nodes[1].point = vu0_add_z(*vars->chains[i].nodes[1].point, vu0_lit_x(2.8f));
            }
            remember((u8 *)vars + i * sizeof(struct Chain), j * sizeof(Node), vars->chains[i].nodes[j].point);
        }
    }
}
