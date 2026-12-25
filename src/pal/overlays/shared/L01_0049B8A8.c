/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"

extern u8 *D_00270A74[];
extern u8 *D_L01_00298AE0[];
extern u8 *D_L01_00298BFC[];

extern void func_00473078(vu0_q *, f32, f32);
extern s32 func_00472E70(s32, s32);
extern s32 func_00472E40(s32);
extern u8 *func_L00_0061AB40(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_004EB0F8(void *, vu0_q *, s32);
extern f32 func_00472EB8(f32, f32);
extern void func_00493080(void *, void *, u32, f32, f32);

/* Emits the blob's trail for one frame: a sprite particle drifting off it, or a falling spark. */
void func_L01_0049B8A8(u8 *moby, s32 arg1, s32 type) {
    vu0_q velocity, position, normal;
    u8 *particle;

    switch (type) {
    case 0:
        func_00473078(&velocity, 0.035f, 0.05f);
        position = vu0_add_xyz(vu0_scale_lit(velocity, 10.0f), *(vu0_q *)(moby + 0x10));
        particle = func_L00_0061AB40(&position, &velocity, (func_00472E70(10, 30) * 5 + 2) / 6, 0x5A182, func_00472E70(-1, -3), 0x30, 0, 0,
                                     94500.0f, 199500.0f, 0.0096f);
        if (particle) {
            particle[3] = func_00472E40(2) ? 0x48 : 0x44;
            particle[2] = *D_00270A74[0];
        }
        break;
    case 1:
        func_00473078(&velocity, 0.01f, 0.04f);
        position = vu0_add_xyz(vu0_scale_lit(velocity, 10.0f), *(vu0_q *)(moby + 0x10));
        particle = func_L00_0061AB40(&position, &velocity, (func_00472E70(10, 30) * 5 + 2) / 6, 0x5A182, func_00472E70(-1, -3), 0x20, 0, 0,
                                     73500.0f, 52500.0f, 0.0096f);
        if (particle) {
            particle[3] = func_00472E40(2) ? 0x48 : 0x44;
            particle[2] = *D_L01_00298BFC[0];
        }
        break;
    case 2:
        func_00473078(&velocity, 0.01f, 0.03f);
        position = vu0_add_xyz(vu0_scale_lit(velocity, 10.0f), *(vu0_q *)(moby + 0x10));
        particle = func_L00_0061AB40(&position, &velocity, (func_00472E70(10, 30) * 5 + 2) / 6, 0x5A182, func_00472E70(-1, -3), 0x20, 0, 0,
                                     73500.0f, 31500.001953125f, 0.0096f);
        if (particle) {
            particle[3] = func_00472E40(2) ? 0x48 : 0x44;
            particle[2] = *D_L01_00298AE0[0];
        }
        break;
    case 3:
        if (arg1 == 0) {
            if (func_00472E40(2) == 0) {
                func_00473078(&velocity, 0.01f, 0.03f);
                position = vu0_add_xyz(vu0_scale_lit(velocity, 20.0f), *(vu0_q *)(moby + 0x10));
                func_004EB0F8(moby + 0x10, &normal, 0);
                normal = vu0_resize_at(&normal, -func_00472EB8(0.01f, 0.05f));
                func_00493080(&position, &normal, 0x4005A182, -1.0f, -0.004f);
            }
        }
        break;
    }
}
