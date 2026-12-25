/* cflags: -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Source458AE0;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[3];
    Source458AE0 *f24;
    u8 pad28[0x41];
    u8 f69;
    u8 pad6A[4];
    s16 f6E;
    u8 pad70[0x28];
    s32 f98;
    u8 pad9C[0x10];
    struct Data458AE0 *fAC;
    u8 padB0[0xE];
    u8 fBE;
} Moby458AE0;

typedef struct Data458AE0 {
    s32 f0;
    u8 pad4[4];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u8 pad18[4];
    f32 f1C;
    f32 f20;
    u8 pad24[0xF];
    u8 f33;
    u8 pad34[0xC];
    s32 f40;
} Data458AE0;

typedef struct {
    u8 pad0[0x30];
    vu0_q pos;
    u8 pad40[0x40];
} Entry458AE0;

typedef struct {
    vu0_q pos;
    u8 pad10[0x10];
    vu0_q f20;
} Cam458AE0;

extern Cam458AE0 D_0022CF00;
extern Entry458AE0 *D_002229A0;
extern s32 D_0022269C[2];

extern s32 func_L13_00458E98(Moby458AE0 *, Data458AE0 *);
extern void func_004E1A58(void *, s32);
extern s32 sound_play_moby(s32, s32, void *);
extern s32 sound_is_playing_on_moby(void *, s16);
extern s32 func_L08_00670C30(s32);
extern void func_L01_0056FC88(s32, s32);
extern void func_L08_00670FB8(s32);
extern void func_L08_006710E8(s32);
extern void moby_set_state(void *, s32, s32);
extern f32 angle_add(f32, f32);
extern void callback_list_append(void *, void (*)(void), void *);
extern void func_L13_00459110(void);
extern void func_L13_00458878(void);

/* The squared length of a vector. */
static __inline__ f32 length_squared(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The dot product of x and y; it only stays in the stack slot, as on the disc. */
static __inline__ void dot_xy(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_mul(a, b));
}

/* Marks a new state as entered; whether it was new. */
static __inline__ s32 enter_state(Moby458AE0 *p) {
    s32 r = (p->fBE ^ 1) & 1;
    if (r != 0) {
        p->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Runs a switch's state machine: it rises and falls with its timer, plays its sounds and draws while it moves. */
void func_L13_00458AE0(Moby458AE0 *moby) {
    Data458AE0 *data = moby->fAC;
    vu0_q offset;

    if (func_L13_00458E98(moby, data)) {
        return;
    }
    if (!moby->f69) {
        return;
    }
    if (moby->f20 != 1) {
        offset = vu0_sub_xyz(D_002229A0[data->f0].pos, D_0022CF00.pos);
        if (length_squared(offset) < 2304.0f) {
            dot_xy(D_0022CF00.f20, offset);
        }
    }
    switch (moby->f20) {
    case 1:
        if (enter_state(moby)) {
            moby->fBE |= 4;
            func_004E1A58(moby, 1);
            sound_play_moby(2, 0, moby);
            moby->f98 = 0;
        }
        data->f14 = 0;
        data->f1C = fmax_asm(data->f1C - 0.1f, 0.0f);
        if (!(moby->fBE & 4)) {
            data->f33 = 0;
        }
        if (!data->f33) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 2:
        if (enter_state(moby)) {
            moby->f6E = -1;
            moby->fBE &= ~4;
            moby->f98 = moby->f24->f10;
        }
        if (moby->f6E != -1 && !sound_is_playing_on_moby(moby, moby->f6E)) {
            moby->f6E = -1;
        }
        if (moby->f6E == -1) {
            moby->f6E = sound_play_moby(1, 4, moby);
        }
        data->f14 = data->f40;
        data->f1C += 0.05f;
        data->f1C = data->f1C < 1.0f ? data->f1C : 1.0f;
        if (func_L08_00670C30(data->f8) || (moby->fBE & 4)) {
            func_L01_0056FC88(0x2869, 1);
            func_L01_0056FC88(0x286E, 1);
            func_L01_0056FC88(0x286F, 1);
            func_L01_0056FC88(0x2881, 1);
            func_L01_0056FC88(0x32F8, 1);
            data->f33 = 1;
            func_L08_00670FB8(data->fC);
            func_L08_006710E8(data->f10);
        }
        if (data->f33) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 3:
        if (enter_state(moby)) {
            sound_play_moby(0, 0, moby);
        }
        data->f14++;
        data->f1C = 0.0f;
        if (!(data->f14 < data->f40)) {
            moby_set_state(moby, 2, -1);
        }
        if (data->f33) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    data->f20 = angle_add(data->f20, 0.0008726647f);
    if (data->f1C > 0.0f) {
        callback_list_append(D_0022269C, func_L13_00459110, moby);
        callback_list_append(D_0022269C, func_L13_00458878, moby);
    }
}
