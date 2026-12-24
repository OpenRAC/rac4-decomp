/* Not matching yet: BYTES 29/336 (tools/try_func.py func_004EA490 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x2F8];
    s16 x2F8;
    u8 pad2FA[0x2EF0 - 0x2FA];
    u8 *x2EF0;
} Hero;

extern s32 func_00441088(vu0_q *, vu0_q *, s32, u8 *, s32);
extern s32 func_00445488(void);

#define one_start(v, length, weight, slot, r, sum, state)              \
    {                                                                         \
        vu0_q product, scale;                                                 \
        s32 word;                                                             \
        __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));                    \
        __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));                 \
        r = v;                                                                \
        product = vu0_square(r);                                              \
        sum = vu0_sum_slot_xyz(product, weight, slot);                        \
        __asm__("vrsqrt Q, %1x, %2x" : "=h"(state) : "j"(scale), "j"(sum));   \
    }

static __inline__ vu0_q one_c(vu0_q v, f32 length) {
    vu0_q weight = vu0_ones();
    vu0_q r, sum;
    vu0_q saved[2];
    s32 bits, state;

    one_start(v, length, weight, &saved[0], r, sum, state);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(state));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

/* Writes the up direction at a point: the hero's up while the magnetic surface is below, else straight up. */
void func_004EA490(Hero *hero, vu0_q *point, vu0_q *up) {
    vu0_q start;
    vu0_q end;

    if (hero != 0 && hero->x2F8 != 0) {
        {
            vu0_q raw = *(vu0_q *)(hero->x2EF0 + 0xE0);

            *up = raw;
            start = one_c(vu0_from_quad(raw), 0.1f);
        }
        start = vu0_add_xyz(start, *point);
        end = one_c(*up, -6.0f);
        end = vu0_add_xyz(end, *point);
        if (func_00441088(&start, &end, 2, 0, 0) != 0 && func_00445488() == 2) {
            return;
        }
    }
    {
        vu0_q axis[1];

        axis[0] = vu0_rotated_axis();
        *up = axis[0];
    }
}
