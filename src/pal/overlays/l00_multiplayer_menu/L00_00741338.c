#include "common.h"

typedef struct Obj Obj;
typedef struct VT {
    u8 pad0[0x20];
    void (*set)(Obj *, s32, s32);
} VT;
struct Obj {
    u8 pad0[0x58];
    VT *vt;
};

typedef struct Self {
    u8 pad0[0xB0];
    Obj *objs[62];
} Self;

void func_L00_00741338(Self *self) {
    s32 i;
    s32 j;
    s32 k;

    self->objs[0]->vt->set(self->objs[0], 2, 0);
    self->objs[5]->vt->set(self->objs[5], 2, 0);
    for (j = 0; j < 5; j++) {
        self->objs[j + 17]->vt->set(self->objs[j + 17], 2, 0);
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 4; j++) {
            self->objs[i * 4 + 22 + j]->vt->set(self->objs[i * 4 + 22 + j], 2, 0);
        }
    }
}
