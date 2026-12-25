/* Not matching yet: BYTES 31/164 (14 words differ) (tools/try_func.py func_004319A8 --diff). Not part of the build. */
#include "common.h"
#include "vu0.h"

extern void *func_00479D28(vu0_q, vu0_q, f32, f32, f32, f32, void *, void *, s32, s32, f32, s32, void *, s32, s32, s32, s32);
extern s32 D_002210E0;
extern s32 D_002210F4;
extern s32 D_002210F0;
extern s32 D_0021DDB8;
extern u8 D_00228C20[];
extern s32 D_0021E918;
s32 D_0021E920 = 0;

static __inline__ void look(vu0_q from, vu0_q aim, void *out) {
    D_002210F4 = D_0021DDB8;
    *(vu0_q *)&D_002210E0 = from;
    D_0021E918 = 0;
    func_00479D28(from, aim, 4.712389f, 1.3962634f, 70.0f, 1.3962634f, out, D_00228C20, 0x1E, 0, 1.2217305f, 1, &D_0021E920, 1, -1, 0, 0);
}

/* Aim a search from the given point along the given direction, keeping the point for later. */
void func_004319A8(vu0_q from, vu0_q aim)
{
    look(from, aim, &D_002210F0);
}
