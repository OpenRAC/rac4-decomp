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

/* Writes the position stored in the moby's private data plus the offset table entry index. */
void func_L41_003BBA70(LocalOwner *moby,vu0_q *out,s32 index)
{
    // Translate the local object's anchor by the selected scene offset.
    *out=vu0_add_xyz(moby->anchor->position,D_00372CB0[index]);
}
