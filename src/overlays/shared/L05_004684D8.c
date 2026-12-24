/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct Type1 {
    vu0_q f0;
    vu0_q pos;
    u8 f20;
    u8 pad21[0xF];
    u64 f30;
    u8 pad38[0x60];
    s32 f98;
} Type1;

typedef struct Type2 {
    u8 pad0[0x230];
    Type1 *f230[12];
} Type2;

extern s32 D_0021E694[2];

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Drops the targets of the list that are gone, dead, more than 70 units away or outside the view direction. */
void func_L05_004684D8(Type1 *self, Type2 *list, vu0_q facing) {
    s32 count = D_0021E694[0] == 1 ? 6 : 12;
    s32 i;

    for (i = 0; i < count; i++) {
        Type1 *target = list->f230[i];

        if (target != 0) {
            if (target->f20 == 0xFE) {
                list->f230[i] = 0;
            } else if (target->f20 == 0xFD) {
                list->f230[i] = 0;
            } else if ((target->f30 & 0x2000200000000ULL) == 0x200000000ULL) {
                list->f230[i] = 0;
            } else if (target->f98 == 0) {
                list->f230[i] = 0;
            } else {
                vu0_q delta = vu0_sub_xyz(target->pos, self->pos);

                if (dot(delta, delta) > 4900.0f) {
                    list->f230[i] = 0;
                } else {
                    vu0_q unit = delta;

                    vu0_normalize(&unit);
                    if (dot(unit, vu0_from_quad(facing)) < 0.3f) {
                        list->f230[i] = 0;
                    }
                }
            }
        }
    }
}
