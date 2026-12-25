/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
/* PAL near miss. BYTES 19/688 (15 words differ).
 * Check: python3 tools/check_func.py --version pal func_L00_006C8540 nonmatching/pal/shared/func_L00_006C8540.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0000[0x60];
    vu0_q inverse[4];
    vu0_q position;
    u8 pad00B0[0x2EC - 0xB0];
    s32 x2EC;
    u8 pad02F0[8];
    s16 x2F8;
    u8 pad02FA[0x930 - 0x2FA];
    f32 x930;
    f32 x934;
    u8 pad0938[0x974 - 0x938];
    f32 x974;
    f32 x978;
    u8 pad097C[0xA90 - 0x97C];
    f32 xA90;
    f32 xA94;
    u8 pad0A98[0xE04 - 0xA98];
    f32 xE04;
    u8 pad0E08[0xE44 - 0xE08];
    f32 xE44;
    f32 xE48;
    u8 pad0E4C[0xEB4 - 0xE4C];
    f32 xEB4;
    u8 pad0EB8[0xEF4 - 0xEB8];
    f32 xEF4;
    f32 xEF8;
    u8 pad0EFC[0x25C4 - 0xEFC];
    f32 rate;
    u8 pad25C8[4];
    s32 state;
    u8 pad25D0[0x2658 - 0x25D0];
    u8 x2658;
    u8 x2659;
    u8 pad265A[6];
    u8 x2660;
    u8 pad2661[0x10];
    u8 x2671;
} Hero;

extern f32 D_0021DE74;

static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

static __inline__ f32 smaller(f32 a, f32 b) {
    return b < a ? b : a;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return b > a ? b : a;
}

static __inline__ f32 within(f32 value, f32 limit) {
    return larger(smaller(value, limit), -limit);
}

/* Leans the hero with the slope below, and poses the arms near one fixed place. */
void func_L00_006C8540(Hero *hero) {
    if (hero->x2F8 != 0 && hero->x2658 == 0) {
        vu0_q saved[1];
        vu0_q down;
        vu0_q turned;
        f32 limit;
        f32 lean;
        f32 side;
        f32 ahead;

        side = D_0021DE74 * 0.013f;
        ahead = D_0021DE74 * 0.3f;
        side *= hero->rate;
        ahead *= hero->rate;
        turned = vu0_turn4(vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0xBF800000, 0)), hero->inverse);
        saved[0] = turned;
        down = vu0_to_quad(turned);
        hero->x974 = side;
        hero->x978 = ahead;
        limit = 0.36651915f;
        if (hero->state == 0x6F) {
            limit = 0.08726646f;
        } else if (hero->state == 0x70 || hero->state == 4) {
            limit = 0.19198622f;
        }
        if (hero->x2671) {
            limit = smaller(limit, 0.12217305f);
        }
        if (hero->x2EC) {
            limit = smaller(limit, 0.15707964f);
        }
        if (hero->x2660 == 0) {
            f32 roll;

            roll = within(vec_x(down) * 0.6981317f, limit);
            hero->x934 = roll;
            lean = -roll;
            hero->xA94 = lean * 0.5f;
            if (hero->x2671) {
                *(f32 *)((u8 *)hero + 0xE04) = lean;
                *(f32 *)((u8 *)hero + 0xEB4) = lean;
            }
        }
        lean = vec_y(down);
        lean = -lean * 0.6981317f;
        lean = within(lean, limit);
        hero->x930 = lean;
        hero->xA90 = -lean * 0.25f;
    }
    if (hero->x2659 == 1) {
        s32 near = 0;

        if (length_xyz(vu0_sub_xyz(hero->position, vu0_pack(vu0_pair_const(0x43A50000, 0x43750000),
                                                            vu0_pair_const(0x430A0000, 0)))) < 35.0f) {
            near = 1;
        }
        if (hero->x2671 && near) {
            f32 reach = D_0021DE74 * 0.05f;
            f32 swing;

            reach *= hero->rate;
            *(f32 *)((u8 *)hero + 0xEF4) = reach;
            swing = D_0021DE74 * 0.3f;
            swing *= hero->rate;
            *(f32 *)((u8 *)hero + 0xEF8) = swing;
            *(f32 *)((u8 *)hero + 0xE44) = reach;
            *(f32 *)((u8 *)hero + 0xE48) = swing;
            *(f32 *)((u8 *)hero + 0xEB4) = -0.226892799f;
            *(f32 *)((u8 *)hero + 0xE04) = -0.226892799f;
        }
    }
}
