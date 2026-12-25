#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x3D];
    u8 v3D;
    u8 pad1[6];
    f32 v44;
    u8 v48[4];
    s32 v4C;
} St_4ADDE0;

extern St_4ADDE0 D_3091A0[];
extern u8 D_0021F710[];

/* Records a player's multiplier count; from 2 up it formats the number, shows the readout and
   restarts its pop animation. */
void func_004ADDE0(s32 player, s32 count)
{
    St_4ADDE0 *counter = &D_3091A0[player];

    if (count != counter->v4C) {
        counter->v4C = count;
        counter->v3D = count >= 2 ? 1 : 0;
        if (counter->v3D) {
            libc_sprintf((s8 *)counter->v48, (s8 *)D_0021F710, count);
            counter->v44 = 1.0f;
        }
    }
}
