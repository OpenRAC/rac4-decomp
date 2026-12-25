/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x24];
    s32 f24;
    char _p28[0x30];
    s32 f58;
};

u8 *func_0046DB50(s8, s32);

/* Returns the address of a joint's matrix in the moby's joint buffer. */
s32 moby_joint_matrix(Type1 *moby, s8 joint) {
    return moby->f58 + (*func_0046DB50(joint, moby->f24) << 6);
}
