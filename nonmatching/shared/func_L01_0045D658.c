/* Not matching yet: SIZE ours 564 / disc 572 (tools/try_func.py func_L01_0045D658 --diff). Not part of the build. */
/* cflags: -O2 -G8 */
#include "common.h"
#include "vu0.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x9C];
    s32 f9C;
    u8 padA0[0x500];
    u128 f5A0;
    u8 pad5B0[0x6F];
    u8 f61F;
} Inner;

typedef struct {
    u8 pad0[0x10];
    u128 f10;
    u8 pad20[0x14];
    u16 f34;
    u8 pad36[0x76];
    Inner *fAC;
    u8 padB0[0x40];
    u128 fF0;
} Obj;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    union {
        u8 b[4];
        s32 i;
    } fC;
    u128 f10;
} Msg;

extern s32 D_00222B20;
void func_L01_00459978(Obj *);
void func_L01_0045BF60(Obj *);
void func_L01_005AC168(Obj *, u128, f32);
void func_L01_005ABD28(Obj *, f32, f32);
s32 func_00480FB8(Obj *, s32, void (*)(void), s32, s32, s32, f32);
void func_00473A88(Obj *, s32, s32);
void func_L01_005B0B70(Obj *, s32, s32, s32, s32, s32, s32, s32, s32);
void func_L01_00550700(u8 *, Obj *, u128 *, u128 *, s32, s32);
void func_L01_0045A2D0(Obj *);
void func_L01_0045C138(void);

/* Message handler: aim at the target, store it, or restart the object's animations. */
void func_L01_0045D658(Obj *arg0, u32 arg1, Msg *arg2) {
    Inner *s3 = arg0->fAC;
    func_L01_00459978(arg0);
    switch (arg1) {
        case 1:
            if (arg2->fC.b[0] != 0) {
                func_L01_0045BF60(arg0);
            }
            if (arg2->fC.b[1] != 0) {
                {
                    f32 z = ((f32 *)&arg0->f10)[2];
                    f32 h = arg2->f8;
                    u128 v = arg2->f10;
                    func_L01_005AC168(arg0, v, h + vec_z(v) - z);
                }
            } else {
                func_L01_005ABD28(arg0, arg2->f0 * 0.016666668f, arg2->f4 * 0.016666668f);
            }
            func_00480FB8(arg0, 9, func_L01_0045C138, 0, 0, 0, 14.0f);
            func_00473A88(arg0, 1, 1);
            break;
        case 0:
            func_L01_005ABD28(arg0, arg2->f0 * 0.016666668f, arg2->f4 * 0.016666668f);
            func_00480FB8(arg0, 9, func_L01_0045C138, 0, 0, 0, 14.0f);
            s3->f9C = arg2->fC.i;
            func_00473A88(arg0, 1, 1);
            break;
        case 2:
            s3->f5A0 = *(u128 *)arg2;
            func_00473A88(arg0, 0xA, 4);
            break;
        case 3:
            func_L01_00550700((u8 *)&D_00222B20, arg0, &arg0->f10, &arg0->fF0, 0, 0);
            func_L01_0045A2D0(arg0);
            break;
        case 4:
            break;
        case 5:
            arg0->f10 = *(u128 *)arg2;
            arg0->fF0 = arg2->f10;
            arg0->f34 = (arg0->f34 & 0xFF7F) | 0x800;
            s3->f61F = 1;
            func_L01_005B0B70(arg0, 0x1C, 8, 4, 4, 0xFFFF, 0xFFFF, -1, 9);
            func_00473A88(arg0, 2, 2);
            break;
    }
}
