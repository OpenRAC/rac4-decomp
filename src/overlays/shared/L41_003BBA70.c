/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad[0x10];
    vu0_q position;
} LocalTransform;

typedef struct {
    u8 pad[0xac];
    LocalTransform *anchor;
} LocalOwner;

extern vu0_q D_00372CB0[];

void func_L41_003BBA70(LocalOwner *owner,vu0_q *dest,s32 idx)
{
    // Translate the local object's anchor by the selected scene offset.
    *dest=vu0_add_xyz(owner->anchor->position,D_00372CB0[idx]);
}
