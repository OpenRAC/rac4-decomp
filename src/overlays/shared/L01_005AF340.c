#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Source;

typedef struct Part Part;

struct Part {
    u8 pad0[4];
    u32 f4;
    u8 pad8[4];
    s32 fC;
    u8 pad10[0x14];
    Source *f24;
    u8 pad28[8];
    u8 f30, f31, f32, f33;
    u8 pad34[0x1C];
    s32 f50, f54, f58;
    Part *f5C;
    u8 pad60[0xC];
    s32 f6C;
    u8 pad70[4];
    s32 f74;
    u8 pad78[4];
    s32 f7C;
    u8 pad80[0x18];
    s32 f98;
    u8 pad9C[0x1C];
    s32 fB8, fBC;
    u8 padC0[0x10];
    f32 fD0, fD4;
    s32 fD8, fDC;
    u8 padE0[8];
    s32 fE8;
    u8 padEC[4];
    s32 fF0, fF4, fF8, fFC;
    u8 pad100[4];
    f32 f104;
    s16 f108;
    u8 pad10A[0x16];
    vu0_q f120, f130, f140, f150;
    u8 pad160[0x40];
    s64 f1A0, f1A8;
};

extern Part *func_004765F0(void *);

/* Puts the state of the object's part back to its start. */
s32 func_L01_005AF340(Part *owner) {
    Part *part = func_004765F0(owner);

    if (part == NULL) {
        return 0;
    }
    owner->f98 = owner->f24->f10;
    if (part->f5C != NULL) {
        part->f5C->f98 = part->f5C->f24->f10;
    }
    qzero_r(&part->f140);
    part->fC = 1;
    part->f31 = 0;
    part->f32 = 0;
    part->f33 = 0;
    part->f6C = 0;
    part->f50 = 0;
    part->f54 = 0;
    part->f58 = 0;
    part->fD8 = 0;
    part->fDC = 0;
    part->f7C = 0;
    part->fF0 = 0;
    part->fF4 = 0;
    part->fBC = 0;
    part->fB8 = 0;
    part->f108 = 0;
    part->fE8 = -1;
    part->f74 = -1;
    part->f1A0 = -1;
    part->fD0 = part->fD4;
    part->f4 = (part->f4 & 0x1E003) | 0x800;
    part->f104 = 1.0f;
    part->f1A8 = -1;
    part->fF8 = 0;
    qzero_r(&part->f130);
    qzero_r(&part->f120);
    part->fFC = -1;
    qzero_r(&part->f150);
    part->f30 = 1;
    return 1;
}
