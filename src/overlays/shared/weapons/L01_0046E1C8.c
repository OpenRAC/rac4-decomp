#include "common.h"
#include "vu0.h"

extern s32 func_L00_006AA520(s32);
extern s32 func_L00_00702148(s32, s32);
extern s32 D_00220630;

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad5[7];
    s32 fC;
    f32 f10[3];
    f32 f1C[3];
} Type1;

typedef struct {
    vu0_q f0;
    u8 pad10[0x10];
    vu0_q f20;
    u8 pad30[0x10];
    u8 *f40;
    s32 f44;
} Type2;

/* Fills a shot message of kind 8 with two points from the weapon's pvars, the target id (the
   stored target's, or a default), a damage boost of ten times the holder's level for weapon 9,
   and bit 7 of its flags when the holder's halfword at +0x2F8 is set. */
void func_L01_0046E1C8(u8 *moby, Type1 *shot) {
    if (shot->f3 == 8) {
        Type2 *vars = *(Type2 **)(moby + 0xAC);
        u8 *hero = vars->f40;
        s32 target;
        vec_unpack(shot->f1C, vars->f20);
        shot->f4 += func_L00_00702148(*(s32 *)(hero + 0x26E4), 9) * 10;
        target = vars->f44;
        if (target != 0) {
            shot->fC = func_L00_006AA520(target);
        } else {
            u8 *holder = vars->f40;
            if (holder != 0 && *(s16 *)(holder + 0x2F8) != 0) {
                shot->f2 |= 0x80;
            }
            shot->fC = D_00220630;
        }
        vec_unpack(shot->f10, vars->f0);
    }
}
