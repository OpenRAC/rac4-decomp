#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct NodeVars NodeVars;
struct NodeVars {
    char _p0[0x2E4];
    s32 team_index;
};
struct Moby {
    char _p0[0xAC];
    NodeVars *fAC;
};
/* 32-bit field truncated to u8 on return; check that low eight bits are all that matter. */

/* Returns the low byte of the node's owning team. */
u8 node_get_team(Moby *node) {
    return node->fAC->team_index;
}
