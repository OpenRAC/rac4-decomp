/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 size;
    s16 type;
    s16 pad;
} DropKind;

extern DropKind D_003D8460[];
void func_00429ED0(s32, s32, vu0_q);

/* Splits an amount into drops of the listed sizes and returns what is left. */
s32 func_00473650(vu0_q *dir, s32 amount, s32 count) {
    vu0_q vel = *dir;
    s32 i = 0;

    vel = vu0_scale_xyz(vel, vu0_const_x(0x3A800000));
    while (count != 0 && amount > 0 && i < 10) {
        s32 size = D_003D8460[i].size;

        if (size < amount || (amount == size && count == 1 && i != 9)) {
            amount -= size;
            func_00429ED0(size, D_003D8460[i].type, vel);
            count--;
        } else {
            i++;
        }
    }
    {
        s32 type = D_003D8460[9].type;
        s32 size = D_003D8460[9].size;

        while (count != 0) {
            func_00429ED0(size, type, vel);
            amount -= size;
            count--;
        }
    }
    return amount;
}
