/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division -mno-split-addresses */
#include "common.h"

typedef struct {
    u8 pad0[0x44];
    f32 unk44;
} M_7E48;
extern s32 D_00223268[];
extern M_7E48 *func_L00_005DF120(s32);

/* Keeps the float at +0x44 of each other slot's model, and zeroes the changed slot's. */
void func_L00_00717E48(s32 changed_slot) {
    s32 i;
    M_7E48 *m;
    for (i = 0; i < 4; i++) {
        if (i != changed_slot) {
            m = func_L00_005DF120(i);
            if (m != 0) {
                D_00223268[i] = m->unk44;
            }
        } else {
            D_00223268[i] = 0;
        }
    }
}
