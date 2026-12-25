/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[2];
    u8 f23;
    u8 pad24[0x4C];
    f32 f70;
    u8 pad74[0x4C];
    vu0_q fC0[3];
} Moby;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
} Placing;

extern vu0_q D_00229BE0[3];
extern s16 D_00327A68[];
extern Placing D_003DB6F0[];
extern void moby_update_bounds(Moby *);

/* Puts an object in front of the camera, facing it, with the size and the offset of the chosen entry. */
void func_004EDA48(Moby *moby) {
    if (moby != NULL && moby->f20 != 0xFE && moby->f20 != 0xFD) {
        s32 index = D_00327A68[0];
        vu0_q *axes = D_00229BE0;
        vu0_q *matrix = moby->fC0;
        f32 across;
        f32 up;
        vu0_q place;

        moby->f70 = D_003DB6F0[index].f0 * 0.07f;
        across = D_003DB6F0[index].f4 + -1.1f;
        up = D_003DB6F0[index].f8 + 0.4f;
        place = vu0_add_xyz(axes[-2], vu0_scale_xyz(axes[0], vu0_const_x(0x40400000)));
        place = vu0_sub_xyz(place, vu0_scale_xyz(axes[0], vu0_const_x(0x3F333333)));
        place = vu0_sub_xyz(place, vu0_scale_xyz(axes[1], vu0_float_x(across)));
        place = vu0_add_xyz(place, vu0_scale_xyz(axes[2], vu0_float_x(up)));
        moby->f10 = place;
        matrix[0] = axes[2];
        matrix[1] = axes[1];
        matrix[2] = vu0_scale_xyz(axes[0], vu0_const_x(0xBF800000));
        moby->f23 = 0x80;
        moby_update_bounds(moby);
    }
}
