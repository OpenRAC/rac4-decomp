/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/resident_data.h"

typedef struct Type1 {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xD0];
    vu0_q fF0;
} Type1;

typedef struct Type2 {
    u8 pad0[0x90];
    void (*f90)(Type1 *);
    u8 pad94[0x10];
    void (*fA4)(Type1 *);
} Type2;

typedef struct Type3 {
    u8 pad0[0x266D];
    u8 f266D;
    u8 pad266E[0x140A];
    s32 f3A78;
} Type3;

typedef struct Type0 {
    u8 pad0[0x20];
    u8 f20[0x90];
    vu0_q fB0;
    u8 padC0[0x150];
    vu0_q f210;
    vu0_q f220;
    u8 pad230[0x20];
    vu0_q f250;
    u8 pad260[0x10];
    vu0_q f270;
    vu0_q f280;
    vu0_q f290;
    vu0_q f2A0;
    Type1 *f2B0;
    u8 pad2B4[4];
    Type3 *f2B8;
    Type3 *f2BC;
    s32 f2C0;
    u8 pad2C4[0x14];
    u32 f2D8;
    u8 pad2DC[0x14];
    s32 f2F0;
    s32 f2F4;
    u8 pad2F8[0x2C];
    Type2 *f324;
} Type0;

extern s32 level_game_time[];
extern void func_0054B010(u8 *, vu0_q *, s32);
extern void func_L00_00703860(u8 *, vu0_q *, s32 *);
extern void func_0053F590(void *arg0);

/* Steps the object's move: eases its target position in, or runs the path step, then
   applies a pending snap and the owner's callbacks. */
void func_L00_006F39D8(Type0 *obj)
{
    Type1 *owner;
    Type2 *ops;
    vu0_q *snap;
    s32 time;

    snap = 0;
    owner = obj->f2B0;
    ops = obj->f324;
    if (obj->f2B8 != 0 && obj->f2B8->f266D == 0 && (obj->f2B8->f3A78 & 1)) {
        return;
    }
    if (obj->f2BC != 0 && obj->f2BC->f266D == 0 && (obj->f2BC->f3A78 & 1)) {
        return;
    }
    time = 0;
    if (obj->f2D8 & 1) {
        snap = &obj->f210;
        time = obj->f2C0;
        obj->f2D8 &= ~1;
    }
    if (obj->f2D8 & 2) {
        s32 n = obj->f2F4;
        f32 k = 1.0f - (f32)n / 30.0f;
        vu0_q step;
        vu0_q pos;

        obj->f2F4 = n - 1;
        step = obj->f2A0;
        pos = obj->f290;
        /* Move the bits of k into vf3.x, then scale step.xyz by it. */
        __asm__("qmtc2.ni %1, $vf3\n\tvmulx.xyz %0, %0, $vf3x"
                : "+j"(step)
                : "r"((s64)*(s32 *)&k) : "vf3");
        __asm__("vadd.xyz %0, %0, %1" : "+j"(pos) : "j"(step));
        obj->fB0 = pos;
        if (n - 1 <= 0) {
            func_0054B010(obj->f20, &obj->fB0, level_game_time[0]);
            obj->f250 = 0;
            obj->f2F0 = 0;
            obj->f2D8 = (obj->f2D8 & ~0x22) | 8;
        }
    } else {
        func_L00_00703860(obj->f20, snap, &time);
    }
    if (obj->f2D8 & 0x10) {
        time = obj->f2C0;
        obj->f2D8 = (obj->f2D8 & ~0x10) | 8;
        func_0054B010(obj->f20, &obj->f270, time);
        func_0053F590(obj);
        if (ops->f90 != 0) {
            ops->f90(owner);
        }
        owner->f10 = obj->f270;
        owner->fF0 = obj->f280;
        obj->f210 = owner->f10;
        obj->f220 = owner->fF0;
    }
    if (ops->fA4 != 0) {
        ops->fA4(owner);
    }
}
