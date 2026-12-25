/* cflags: -Wa,-G0 -fstrict-aliasing @divpad */
#include "common.h"

typedef struct MobyVars MobyVars;
typedef struct Moby {
    char _p0[0x20];
    u8 f20;
    char _p21[0x8B];
    MobyVars *fAC;
} Moby;

extern s32 D_00222794;
extern s32 D_002227E0;
extern s16 *D_00288C20[];

// Links the mobys of group idx (all but those in state 7) into a ring through the words 0x108/0x10C
// of their vars (moby + 0xAC), and spreads their angles (vars + 0x100) evenly over -pi..pi.
void func_L15_004E7FA8(s32 idx)
{
    s16 *list;
    Moby *moby;
    Moby *first;
    Moby *last;
    Moby *prev;
    MobyVars *vars;
    s32 count;
    s32 i;

    count = 0;
    list = D_00288C20[idx];
    for (;;) {
        if ((idx & 0xFF) == 0xFF) break;
        if (D_002227E0 < idx) break;
        if (list == 0) break;
        if (list[-1] < 0 && list != D_00288C20[idx]) break;
        moby = (Moby *)(D_00222794 + ((*(u16 *)list & 0x7FFF) << 8));
        if (moby == 0) break;
        list++;
        if (moby->f20 != 7) count++;
    }

    first = 0;
    prev = 0;
    last = 0;
    i = 0;
    list = D_00288C20[idx];
    for (;;) {
        if ((idx & 0xFF) == 0xFF) break;
        if (D_002227E0 < idx) break;
        if (list == 0) break;
        if (list[-1] < 0 && list != D_00288C20[idx]) break;
        moby = (Moby *)(D_00222794 + ((*(u16 *)list & 0x7FFF) << 8));
        if (moby == 0) break;
        if (moby->f20 != 7) {
            vars = moby->fAC;
            if (first == 0) first = moby;
            if (prev != 0) {
                *(u32 *)((u8 *)vars + 0x10C) = (u32)prev;
                *(u32 *)((u8 *)prev->fAC + 0x108) = (u32)moby;
            }
            last = moby;
            prev = last;
            *(f32 *)((u8 *)vars + 0x100) = (f32)i / (f32)count * 6.2821851f - 3.1415927f;
            i++;
        }
        list++;
    }
    if (last != 0) {
        *(u32 *)((u8 *)last->fAC + 0x108) = (u32)first;
        *(u32 *)((u8 *)first->fAC + 0x10C) = (u32)last;
    }
}
