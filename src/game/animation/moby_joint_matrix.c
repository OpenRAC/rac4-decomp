/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0x24];
    s32 moby_class;
    char _p28[0x30];
    s32 joint_matrices;
};

u8 *anim_get_class_key_frames(s8, s32);

/* Returns the address of a joint's matrix in the moby's joint buffer. */
s32 moby_joint_matrix(Moby *moby, s8 joint) {
    return moby->joint_matrices + (*anim_get_class_key_frames(joint, moby->moby_class) << 6);
}
