/* cflags: -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_07.h"
#include "names/levels.h"

extern vu0_q rotating_quad_corner_offsets_l07[];
extern s32 draw_callbacks;
extern void rotating_quad_draw_l07(void *);
extern void callback_list_append(s32 *, void (*)(u8 *), u8 *);
extern void moby_spin_by_parent_rates(u8 *);
extern void moby_set_state(u8 *, s32, s32);

/* Returns v with its x replaced by the x of s. */
static __inline__ vu0_q set_x(vu0_q v, vu0_q s) {
    __asm__("vaddx.x %0, $vf0, %1x" : "+j"(v) : "j"(s));
    return v;
}

/* Returns v with its y replaced by the x of s. */
static __inline__ vu0_q set_y(vu0_q v, vu0_q s) {
    __asm__("vaddx.y %0, $vf0, %1x" : "+j"(v) : "j"(s));
    return v;
}

/* Sets the four corners of the trigger quad, then runs the trigger's state. */
void rotating_quad_trigger_update(u8 *moby)
{
    vu0_q *corners = rotating_quad_corner_offsets_l07;
    vu0_q zero = vu0_const_x(0);
    vu0_q low, high;

    corners[0] = set_x(corners[0], zero);
    corners[1] = set_x(corners[1], zero);
    corners[2] = set_x(corners[2], zero);
    corners[3] = set_x(corners[3], zero);
    corners[0] = vu0_set_z(corners[0], vu0_const_x(0x40000000));
    corners[1] = vu0_set_z(corners[1], vu0_const_x(0x41000000));
    corners[2] = vu0_set_z(corners[2], vu0_const_x(0xC2BE0000));
    corners[3] = vu0_set_z(corners[3], vu0_const_x(0x42D20000));
    low = vu0_const_x(0x41200000);
    high = vu0_const_x(0x43FF0000);
    corners[0] = set_y(corners[0], low);
    corners[1] = set_y(corners[1], low);
    corners[2] = set_y(corners[2], high);
    corners[3] = set_y(corners[3], high);

    switch (moby[0x20]) {
    case 0:
        moby[0x30] = 0xFF;
        *(u16 *)(moby + 0x34) |= 0x104;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby_spin_by_parent_rates(moby);
        if (moby[0xBE] & 4) {
            moby[0xBE] &= ~4;
            moby_set_state(moby, 2, -1);
        } else {
            callback_list_append(&draw_callbacks, rotating_quad_draw_l07, moby);
        }
        break;
    case 2:
        moby_spin_by_parent_rates(moby);
        if (moby[0xBE] & 4) {
            moby[0xBE] &= ~4;
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
