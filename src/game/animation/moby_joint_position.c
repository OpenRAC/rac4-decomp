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

/* Returns the address of the position row (+0x30) of a joint's matrix in the moby's joint
   buffer. */
s32 moby_joint_position(Moby *moby, s8 joint) {
    return (*anim_get_class_key_frames(joint, moby->moby_class) << 6) + moby->joint_matrices + 0x30;
}
