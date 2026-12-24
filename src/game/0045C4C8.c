/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

extern s32 D_002212C0[2];
extern vu0_q D_00229BC0;
s32 D_0021ED34 = 0x7D;

/* Moves the camera by a step and puts it back at its set distance from the centre. */
void func_0045C4C8(vu0_q *step) {
    vu0_q *place = &D_00229BC0;

    *place = vu0_sub_xyz(*place, *(vu0_q *)D_002212C0);
    *place = vu0_add_xyz(*place, *step);
    *place = vu0_resize_at(place, D_0021ED34);
    D_00229BC0 = vu0_add_xyz(D_00229BC0, *(vu0_q *)D_002212C0);
}
