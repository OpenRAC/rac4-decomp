/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"

typedef struct Type2 {
    u8 pad0[0x50];
    s32 f50;
    u8 pad54[0x211 - 0x54];
    u8 f211;
    u8 pad212[0x2F8 - 0x212];
    s32 f2F8;
    u8 pad2FC[0x590 - 0x2FC];
    vu0_q f590;
    u8 pad5A0[0x5FC - 0x5A0];
    f32 f5FC;
    u8 pad600[0x60D - 0x600];
    u8 f60D;
    u8 pad60E[0x611 - 0x60E];
    u8 f611;
} Type2;

typedef struct Type1 {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x9C - 0x20];
    s32 f9C;
    u8 padA0[0xAC - 0xA0];
    Type2 *fAC;
    u8 padB0[0xC0 - 0xB0];
    vu0_q fC0;
} Type1;

extern u8 func_004887D8(s32 unused, s32 arg1);
extern void moby_set_anim(void *object, s32 index, s32 mode, f32 frame);
extern void func_L01_004B7330(Type1 *o, f32 t);
extern void func_L01_004B6CC8(Type1 *o);
extern void func_L01_005B0B70(u8 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L01_005B4FE8(void *object, s32 arg1, s32 arg2);

/* Sets flags of fAC, plays animation 0x1A, places f10 at fAC->f590 plus fC0 times 2.1 * fAC->f5FC, then runs the setup calls. */
void func_L01_004B70D0(Type1 *o)
{
    Type2 *s = o->fAC;
    f32 scale;
    vu0_q pos;
    vu0_q dir;

    s->f60D = 1;
    s->f611 = 1;
    func_004887D8((s32)o, 2);
    s->f50 |= 0xC00;
    s->f211 = 0;
    s->f2F8 &= ~0x400;
    o->f9C = 0x3FF;
    moby_set_anim(o, 0x1A, 0, 0.0f);
    scale = s->f5FC * 2.1f;
    pos = s->f590;
    dir = o->fC0;
    /* Move the bits of scale into vf3.x, then scale dir.xyz by it. */
    __asm__("qmtc2.ni %1, $vf3\n\tvmulx.xyz %0, %0, $vf3x"
            : "+j"(dir)
            : "r"((s64)*(s32 *)&scale) : "vf3");
    __asm__("vadd.xyz %0, %0, %1" : "+j"(pos) : "j"(dir));
    o->f10 = pos;
    func_L01_004B7330(o, 0.0f);
    func_L01_004B6CC8(o);
    func_L01_005B0B70((u8 *)o, 0x11, 5, 1, 5, 0xFFFF, 0xFFFF, -1, -1);
    func_L01_005B4FE8(o, 1, 0);
}
