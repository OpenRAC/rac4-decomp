#include "common.h"
#include "vu0.h"

typedef struct Type3 {
    u8 pad0[0x86];
    s16 f86;
} Type3;

typedef struct Ent {
    vu0_q f0;
    u8 f10[0x40];
    Type3 *f50;
    u8 pad54[0x470 - 0x54];
} Ent;

typedef struct Type2 Type2;
typedef struct VT {
    u8 pad0[0x4C];
    s32 (*f4C)(Type2 *);
} VT;

typedef struct Target {
    vu0_q f0;
    vu0_q f10;
} Target;

struct Type2 {
    u8 pad0[0x14];
    VT *vt;
    u8 pad18[0x266D - 0x18];
    u8 f266D;
    u8 pad266E[0x2EFC - 0x266E];
    Target *f2EFC;
};

typedef struct Type4 {
    u8 pad0[0x2B8];
    Type2 *f2B8;
} Type4;

typedef struct Owner {
    u8 pad0[0x170];
    Type4 *f170;
    u8 pad174[0x190 - 0x174];
    vu0_q f190;
    vu0_q f1A0;
    u8 pad1B0[0x1CD - 0x1B0];
    u8 f1CD;
} Owner;

typedef struct Obj {
    u8 pad0[0x10];
    vu0_q f10;
} Obj;

extern Ent D_00230380[];
extern void func_L01_00522D40(s32, vu0_q, void *, s32, s32, s32);

/* Picks the owner's target slot and stores the offset from obj to the target point; returns 1 without a target. */
s32 func_L02_004C6860(Obj *obj, Owner *owner)
{
    Type2 *target = owner->f170->f2B8;
    s32 idx;
    s16 kind;

    if (target != NULL) {
        if (target->f266D != 0) {
            idx = target->vt->f4C(target);
            kind = D_00230380[idx].f50->f86;
            if (kind != 5 && kind != 0x17 && kind != 0x13) {
                owner->f1CD = idx;
                func_L01_00522D40(owner->f1CD, D_00230380[owner->f1CD].f0, D_00230380[owner->f1CD].f10, 3, 0x19, 0);
                __asm__ __volatile__(
                    "lqc2 $vf2, %1\n"
                    "lqc2 $vf1, %2\n"
                    "vsub.xyz $vf1, $vf1, $vf2\n"
                    "sqc2 $vf1, %0\n"
                    : "=m"(owner->f190) : "m"(obj->f10), "m"(target->f2EFC->f0) : "vf1", "vf2");
                owner->f1A0 = target->f2EFC->f10;
            }
        }
        return 0;
    }
    return 1;
}
