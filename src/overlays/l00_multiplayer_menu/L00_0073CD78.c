#include "common.h"
#include "pal/l00_roster_001E0DF8.h"
extern Roster D_001E0D78;

extern void func_0011A518(void *, s32, s32);
extern s32 D_003D3B60[10];

/* Adapted from the matched US roster accumulator L00_007459C8, OpenRAC #293. */
void func_L00_0073CD78(void)
{
    f32 acc[10];
    s32 i;

    func_0011A518(acc, 0, sizeof(acc));
    for (i = 0; i < 10; i++) {
        s32 j;
        for (j = 0; j < D_001E0D78.slots[i].count; j++) {
            s32 id = D_001E0D78.slots[i].ids[j];
            if (D_001E0D78.names[id][0] != 0) {
                f32 v = D_001E0D78.f758[id];
                acc[i] += v - (f32)(s32)v;
            }
        }
        D_003D3B60[i] = (s32)acc[i];
    }
}
