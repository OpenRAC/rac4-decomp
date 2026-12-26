/* cflags: -mno-split-addresses @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "pal/effect_0041B550.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

typedef struct {
    u8 pad0[0x10];
    Vec position;
    u8 pad20[0xC0 - 0x20];
    vu0_q axes[3];         /* 0xC0 */
} Moby;

u8 D_L01_00221D68[4] = { 1, 3, 6, 9 };
extern vu0_q D_00222C50;

extern s32 color_mix_pal(s32, s32, f32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Ten sparks fly out sideways from behind a moby, and a flash is shown there. */
void exhaust_spark_burst_spawn(Moby *moby) {
    vu0_q saved[2];
    Vec from;
    Vec way;
    vu0_q pos;
    s32 i;
    vu0_q axis = vu0_w_axis();

    pos = moby->position.q;
    pos = vu0_add_xyz(pos, vu0_scale_xyz(moby->axes[0], vu0_const_x(0xBF000000)));
    for (i = 0; i < 10; i++) {
        vu0_q offset;
        vu0_q start;
        f32 y;
        f32 z;
        f32 length;
        f32 size;
        f32 grow;
        s32 life;
        s32 color;
        s32 side;

        offset = vu0_scale_xyz(moby->axes[0], vu0_float_x(-rand_range_pal(0.0f, 1.0f)));
        start = pos;
        start = vu0_add_xyz(start, offset);
        from.q = start;
        y = rand_range_pal(-1.0f, 1.0f);
        z = rand_range_pal(-1.0f, 1.0f);
        way.q = vu0_join(vu0_zero_and_y(y), vu0_z_and_zero(z));
        way.q = vu0_turn_xyz_onto(axis, way.q, moby->axes);
        length = rand_range_pal(0.040000003f, 0.080000006f);
        way.q = vu0_resize_copy_in(way.q, length, saved);
        life = rand_int_pal(8, 25);
        size = rand_range_pal(73500.0f, 147000.0f);
        color = color_mix_pal(0x102080, 0x204080, rand_range_pal(0.0f, 1.0f));
        side = -1;
        if (rand_below_pal(2)) {
            side = 1;
        }
        grow = size * 0.6f;
        func_L00_0061AB40(&from.q, &way.q, life, color, side, 0x80, 0, D_L01_00221D68[rand_below_pal(4)],
            size, grow, 0.0f);
    }
    explosion_spawn(pos, 0, 0, 0, 0, 0, 0, 0, 0.2f, 0.0f, 0.0f, 2.0f,
        0, 0, 0, 0, 1, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
        0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, D_00222C50);
}
