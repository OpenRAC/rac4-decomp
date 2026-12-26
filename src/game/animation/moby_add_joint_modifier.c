/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct JointModifier {
    u8 joint;
    u8 active;
    u8 pad2[2];
    u32 matrix;
    struct JointModifier *next;
    u8 padC[0x10];
    f32 weight;
    vu0_q scale;
} JointModifier;

/* Hooks an animation layer to one joint of a moby and links it into the moby's list. */
void moby_add_joint_modifier(u8 *moby, s32 joint, JointModifier *modifier) {
    vu0_q xy;
    vu0_q zw;
    s32 flags;

    if (modifier->active != 0) {
        return;
    }
    flags = moby[0x55];
    moby[0x55] = flags | 0x80;
    xy = vu0_pair_const_q(0x3F800000, 0x3F800000);
    zw = vu0_pair_const_q(0x3F800000, 0);
    modifier->scale = vu0_set_xyz(modifier->scale, vu0_join(xy, zw));
    modifier->joint = joint;
    modifier->active = 1;
    modifier->weight = 1.0f;
    if (joint < **(s32 **)(*(u8 **)(moby + 0x24) + 0x1C)) {
        u8 *path = *(u8 **)(*(u8 **)(*(u8 **)(moby + 0x24) + 0x1C) + modifier->joint * 4 + 4);
        modifier->matrix = path[path[0] + 4] * 0x40 + 0x70000000;
        modifier->next = *(JointModifier **)(moby + 0x5C);
        *(JointModifier **)(moby + 0x5C) = modifier;
    }
}
