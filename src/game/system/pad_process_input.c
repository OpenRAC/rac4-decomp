/* cflags: @divpad -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x100];
    f32 f100[16];
    f32 f140[16];
    u8 pad180[0xE];
    s16 f18E;
    s32 f190;
    u8 pad194[0xC];
    s32 f1A0;
    s32 f1A4;
    s32 f1A8;
    s32 f1AC;
    s32 f1B0;
    s32 f1B4;
    s32 f1B8;
    s32 f1BC;
    s32 f1C0;
    s32 f1C4;
    s32 f1C8;
    s32 f1CC;
    s32 f1D0;
    s32 f1D4;
    s32 f1D8;
    u8 pad1DC[4];
    s32 f1E0[30];
    f32 f258[30];
    f32 f2D0[30];
    s32 f348;
    s32 f34C;
    s32 f350;
    s32 f354[7];
    s32 f370[7];
    f32 f38C[7][16];
    u8 pad54C;
    u8 f54D;
    u8 f54E;
    u8 f54F;
    u8 pad550[0x18];
    s32 f568;
} Pad;

extern s32 game_state;
extern u8 cheat_values;
extern struct {
    s32 value;
} D_0021EE50;
extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);

static __inline__ s32 lesser(s32 value, s32 limit) {
    return value > limit ? limit : value;
}

static __inline__ f32 size_of(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

static __inline__ vu0_q set_xy(vu0_q v, vu0_q x, vu0_q y) {
    v = vu0_set_x(v, x);
    v = vu0_set_y(v, y);
    return v;
}

/* Turns a raw pad packet into input state: buttons, dead-zoned sticks and pressure values, delayed by a set number of frames,
 * with pressed and released edges, a flag (0x10000) for a flick of the left stick and button auto-repeat. A mirror setting
 * turns both sticks left to right. stick is read before it is set, as on the disc: only its z and w are left, and nothing
 * uses them. */
void pad_process_input(Pad *pad, u8 *raw, s32 length) {
    vu0_q stick;
    s32 i, n, j, v, b;
    f32 magnitude, angle;
    u8 c, r;
    s32 q;
    s32 b2;

    pad->f354[pad->f34C] = ((raw[2] << 8) | raw[3]) ^ 0xFFFF;
    pad->f370[pad->f34C] = pad->f354[pad->f34C];
    for (i = 0; i < 16; i++) {
        pad->f38C[pad->f34C][i] = 0.0f;
    }
    if (length >= 8) {
        f32 range = 76.0f;

        for (i = 0; i < 4; i++) {
            v = raw[i + 4] - 0x7F;
            if (v < 0) {
                v = -v;
            }
            if (v >= 0x30) {
                pad->f38C[pad->f34C][i] = (v - 0x30) / range;
                pad->f38C[pad->f34C][i] = pad->f38C[pad->f34C][i] > 1.0f ? 1.0f : pad->f38C[pad->f34C][i];
                if (raw[i + 4] < 0x7F) {
                    pad->f38C[pad->f34C][i] = -pad->f38C[pad->f34C][i];
                }
            }
        }
    }
    if (length >= 0x14) {
        for (i = 4; i < 16; i++) {
            pad->f38C[pad->f34C][i] = raw[i + 4] * 0.003921569f;
        }
    }
    if ((&cheat_values)[1]) {
        pad->f38C[pad->f34C][2] = -pad->f38C[pad->f34C][2];
        pad->f38C[pad->f34C][0] = -pad->f38C[pad->f34C][0];
    }
    if (game_state == 7) {
        if (pad->f38C[pad->f34C][2] < 0.0f) {
            pad->f354[pad->f34C] |= 0x8000;
        }
        if (pad->f38C[pad->f34C][2] > 0.0f) {
            pad->f354[pad->f34C] |= 0x2000;
        }
        if (pad->f38C[pad->f34C][3] < 0.0f) {
            pad->f354[pad->f34C] |= 0x1000;
        }
        if (pad->f38C[pad->f34C][3] > 0.0f) {
            pad->f354[pad->f34C] |= 0x4000;
        }
    }
    if (pad->f350 >= pad->f568) {
        j = (pad->f34C - pad->f568 + 7) % 7;
        pad->f1A0 = pad->f354[j];
        pad->f1B0 = pad->f370[j];
        for (i = 0; i < 16; i++) {
            pad->f100[i] = pad->f38C[(pad->f34C - pad->f568 + 7) % 7][i];
        }
    } else {
        pad->f1A0 = pad->f1AC;
        pad->f1B0 = pad->f1BC;
    }
    pad->f34C = (pad->f34C + 1) % 7;
    pad->f350 = lesser(pad->f350 + 1, pad->f568);
    for (i = 0; i < 16; i++) {
        pad->f140[i] = pad->f100[i];
    }
    if (pad->f100[2] != 0.0f || pad->f100[3] != 0.0f) {
        pad->f1D8 = 1;
    } else {
        pad->f1D8 = 0;
    }
    if (pad->f100[2] < 0.0f) {
        pad->f1A0 |= 0x8000;
    }
    if (pad->f100[2] > 0.0f) {
        pad->f1A0 |= 0x2000;
    }
    if (pad->f100[3] < 0.0f) {
        pad->f1A0 |= 0x1000;
    }
    if (pad->f100[3] > 0.0f) {
        pad->f1A0 |= 0x4000;
    }
    b = pad->f1A0;
    pad->f1A4 = ~pad->f1AC & b;
    pad->f1D4 = (b & 0xF000) == 0;
    pad->f1D0 = b == 0;
    pad->f1A8 = ~b & pad->f1AC;
    pad->f1B4 = ~pad->f1AC & pad->f1B0;
    pad->f1B8 = ~b & pad->f1BC;
    pad->f1C4 = ~pad->f1AC & b;
    pad->f1C8 = ~b & pad->f1AC;
    pad->f1C0 = b;
    pad->f348 = b;
    if ((&cheat_values)[1]) {
        pad->f140[2] = -pad->f140[2];
        pad->f140[0] = -pad->f140[0];
    }
    if (pad->f1CC == 1) {
        pad->f1A0 &= ~0x5030;
        pad->f1A4 &= ~0x5030;
        pad->f1A8 &= ~0x5030;
        pad->f100[0] = 0.0f;
        pad->f100[1] = 0.0f;
        if (D_0021EE50.value != 0) {
            pad->f1CC = 0;
        }
    }
    if (pad->f1CC == 2) {
        pad->f1A0 &= 0x900;
        pad->f1A4 &= 0x900;
        pad->f1A8 &= 0x900;
        pad->f1B0 &= 0x900;
        pad->f1D4 = 1;
        pad->f100[2] = 0.0f;
        pad->f100[3] = 0.0f;
        if (D_0021EE50.value != 0) {
            pad->f1CC = 0;
        }
    }
    stick = set_xy(stick, vu0_load_x(pad->f100[2]), vu0_load_x(pad->f100[3]));
    magnitude = size_of(stick);
    angle = math_atan2(vec_x(stick), vec_y(stick));
    pad->f2D0[pad->f18E] = magnitude;
    pad->f258[pad->f18E] = angle;
    if (magnitude > 0.9f) {
        for (q = 1; q < 4; q++) {
            j = (pad->f18E - q + 30) % 30;
            if (pad->f2D0[j] > 0.9f) {
                break;
            }
            if (pad->f2D0[j] < 0.25f) {
                pad->f1A4 |= 0x10000;
                break;
            }
        }
        if (!(pad->f1A4 & 0x10000)) {
            for (n = 1; n < 5; n++) {
                if (angle_distance(pad->f258[(pad->f18E - n + 30) % 30], angle) > 0.959931076f) {
                    pad->f1A4 |= 0x10000;
                    break;
                }
            }
        }
    }
    if (game_state != -1) {
        pad->f1E0[pad->f18E] = pad->f1A4;
        pad->f18E = (pad->f18E + 1) % 30;
        pad->f190 = pad->f190 + 1 > 30 ? 30 : pad->f190 + 1;
    }
    r = pad->f54E;
    if (r) {
        b2 = pad->f1A0;
        if (b2 != 0 && b2 == pad->f1AC) {
            c = --pad->f54F;
            if (c == 0 || c == 0xFF) {
                pad->f54F = r;
                pad->f1A4 = b2;
            }
        } else {
            pad->f54F = pad->f54D;
        }
    }
}
