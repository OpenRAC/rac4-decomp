#include "common.h"

typedef struct Ent {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    f32 f30;
    u8 pad34[4];
    s32 f38;
    u8 pad3C[4];
    f32 f40;
    u8 pad44[4];
    s32 f48;
    u8 pad4C[0x470 - 0x4C];
} Ent;

typedef struct Obj Obj;
typedef struct VT {
    u8 pad0[0x4C];
    s32 (*f4C)(Obj *);
} VT;
struct Obj {
    u8 pad0[0x14];
    VT *vt;
};

extern Ent D_0022CE80[];

extern void func_00439288(s32, s32);
extern s16 func_004E2EF0(s32, s32, u8 *);

static inline void setup(s32 i) {
    Ent *e = &D_0022CE80[i];
    e->f20 = 0.3f;
    e->f28 = 20;
    e->f2C = 0;
    e->f30 = 0.1f;
    e->f38 = 20;
    e->f2C = 0;
    e->f40 = 0.01f;
    e->f48 = 20;
    e->f2C = 0;
}

// Pulses the 0x470-byte entries of D_0022CE80 for the two objects at vars+0x2D0 -> +0x2B8 and
// +0x2BC (when set and their byte +0x266D is non-zero): func_00439288(0x12, obj+0x2F00), then
// the entry picked by obj->vt->f4C gets 0.3/0.1/0.01 at +0x20/+0x30/+0x40 and 20 at
// +0x28/+0x38/+0x48 (+0x2C cleared); then func_004E2EF0(2, 0, moby).
void func_L04_00499228(u8 *moby) {
    u8 *vars;
    u8 *o;
    s32 i;
    s32 j;

    vars = *(u8 **)(moby + 0xAC);
    j = -1;
    o = *(u8 **)(*(u8 **)(vars + 0x2D0) + 0x2B8);
    if (o != NULL && o[0x266D] != 0) {
        i = ((Obj *)o)->vt->f4C((Obj *)o);
        func_00439288(0x12, *(s32 *)(o + 0x2F00));
        setup(i);
    }
    o = *(u8 **)(*(u8 **)(vars + 0x2D0) + 0x2BC);
    if (o != NULL && o[0x266D] != 0) {
        func_00439288(0x12, *(s32 *)(o + 0x2F00));
        j = ((Obj *)o)->vt->f4C((Obj *)o);
    }
    if (j >= 0) {
        setup(j);
    }
    func_004E2EF0(2, 0, moby);
}
