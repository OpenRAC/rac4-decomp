/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q f20;
    vu0_q f30;
    vu0_q f40;
} Item;

typedef struct {
    u8 pad0[0x1F0];
    s32 f1F0;
    u8 pad1F4[8];
    f32 f1FC;
} Row;

typedef struct {
    u8 pad0[0xAC];
    void *fAC;
} Object;

/* Moves the pieces of the three groups one step, with gravity and drag. */
void func_L08_004D0D58(Object *o) {
    u8 *vars = o->fAC;
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < ((Row *)(vars + i * 0x1E0))->f1F0; j++) {
            Item *p = (Item *)(vars + i * 0x1E0 + j * 0x50);

            p->f30 = vu0_add_xyz(p->f30, vu0_add_z(p->f40, vu0_const_x(0xBB326750)));
            p->f20 = vu0_add_xyz(p->f20, p->f30);
            p->f30 = vu0_scale_xyz(p->f30, vu0_load_x(((Row *)(vars + i * 0x1E0))->f1FC));
        }
    }
}
