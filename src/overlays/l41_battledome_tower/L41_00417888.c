/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

extern void *func_L01_006B4FC0(void *, s32, s32, s32);
extern s32 func_004420A0(vu0_q *, f32, s32, s32);
extern s32 func_00445488(void);
extern void func_0053CAA8(void *, void *, s32);
extern u8 *D_00344C38[];
extern vu0_q D_0023F930[];

static __inline__ vu0_q resized_open(vu0_q v, f32 length)
{
    vu0_q saved[2];

    return vu0_resize_open_in(v, length, saved);
}

static __inline__ vu0_q joined(vu0_q xy, vu0_q zw)
{
    return pcpyld_asm(zw, xy);
}

/* Traces the path ahead of the object, along the owner's aim when it has one, in up to
   four further steps, and writes the last point reached into a new packet. */
void func_L41_00417888(u8 *moby)
{
    u8 *ignore;
    void *packet;
    u8 *hero;
    vu0_q pos;
    vu0_q step;
    vu0_q dir;
    vu0_q off;
    s32 n = 0;

    packet = func_L01_006B4FC0(moby, 2, 0, 0xFA);
    pos = *(vu0_q *)(moby + 0x10);
    ignore = moby;
    dir = joined(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3F800000, 0));
    hero = NULL;
    if (*(s16 *)(*(u8 **)(ignore + 0xAC) + 0x10) >= 0) {
        hero = D_00344C38[*(s16 *)(*(u8 **)(ignore + 0xAC) + 0x10)];
        if (hero != NULL) {
            ignore = *(u8 **)(hero + 0x2EF0);
            dir = vu0_resize_copy(*(vu0_q *)(hero + 0x270), -1.0f);
        }
    }
    step = vu0_scale_xyz(dir, vu0_const_x(0x40066666));
    pos = vu0_add_apart_xyz(pos, step);
    if (hero != NULL) {
        off = vu0_resize_copy(*(vu0_q *)(*(u8 **)(hero + 0x2EF0) + 0xD0), -0.4f);
        pos = vu0_add_apart_xyz(pos, off);
    }
    while (func_004420A0(&pos, 2.0f, 0x24, (s32)ignore) && n < 4) {
        n++;
        if (hero == NULL || func_00445488() != 0xF) {
            pos = vu0_add_apart_xyz(pos, vu0_sub_xyz(D_0023F930[0], pos));
        } else {
            pos = *(vu0_q *)(hero + 0xA0);
            pos = vu0_add_apart_xyz(pos, resized_open(*(vu0_q *)(*(u8 **)(hero + 0x2EF0) + 0xD0), -0.4f));
            pos = vu0_add_apart_xyz(pos, step);
            break;
        }
    }
    pos = vu0_sub_xyz(pos, step);
    func_0053CAA8(packet, &pos, 0x10);
}
