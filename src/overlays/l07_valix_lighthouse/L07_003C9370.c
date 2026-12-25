/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    vu0_q f20;
    f32 f30;
    s32 f34;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x6A - 0x21];
    u16 f6A;
    u8 pad6C[0xAC - 0x6C];
    Vars *fAC;
    u8 padB0[0xF8 - 0xB0];
    f32 fF8;
    u8 padFC[4];
} Moby;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0x1C - 0x11];
    Moby *f1C;
} Sound;

extern s32 D_0021EA58;
extern s32 D_0022239C;
extern Moby *D_00222614;
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern f32 angle_sub(f32, f32);
extern Sound *sound_from_handle(s16);
extern void moby_delete(Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern void sound_stop_handle(s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void func_004FE1F0(vu0_q *, f32);
extern s32 func_L01_00524350(s32);
extern void func_L07_003C9A90(Moby *);
extern void func_L07_003CAFE8(Moby *);

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q weight = vu0_ones();
    vu0_q sum = vu0_sum_xyz(vu0_mul(v, v), weight);

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* The length of the vector at v. */
static __inline__ f32 length_at(const vu0_q *v) { return length(*v); }
/* Whether a sound still plays for a moby. */
static __inline__ s32 is_playing(Moby *moby, s16 handle) {
    s32 playing = 0;
    Sound *sound = sound_from_handle(handle);

    if (sound != 0 && moby == sound->f1C) {
        playing = sound->f10 != 0;
    }
    return playing;
}

/* Raises a bridge part in steps: it waits for its switch, slides from its start past two marks with a sound, turns
 * down with the part it is fixed to, and at last sinks to its place. */
void func_L07_003C9370(Moby *moby) {
    Vars *vars = moby->fAC;

    switch (moby->f20) {
    case 0:
        func_L07_003C9A90(moby);
        return;
    case 1:
        if (func_L01_00524350(vars->fC)) {
            if (vars->f0 >= 0) {
                moby_delete(&D_00222614[vars->f0]);
                vars->f0 = -1;
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby->f6A >= 60) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby->f6A >= 60) {
            vars->f14 = 1.0f;
            moby_set_state(moby, 4, -1);
        } else {
            vars->f14 = moby->f6A / 60.0f;
        }
        callback_list_append(&D_0022239C, func_L07_003CAFE8, moby);
        break;
    case 4:
        if (moby->f6A >= 31) {
            if (!is_playing(moby, vars->f34)) {
                vars->f34 = sound_play_moby(0, 0x114, moby);
            }
            if (vars->f14 < 2.0f) {
                Moby *to = &D_00222614[vars->f4];
                vu0_q way = vu0_sub_xyz(to->f10, vars->f20);
                f32 left = 2.0f - vars->f14;
                f32 far = length(way);

                if (left * far < 7.0f) {
                    vars->f14 = 2.0f;
                } else {
                    vars->f14 += 7.0f / far;
                }
                moby->f10 = vu0_add_xyz(vu0_scale_xyz(way, vu0_float_x(vars->f14 - 1.0f)), vars->f20);
            } else if (vars->f14 < 3.0f) {
                Moby *from = &D_00222614[vars->f4];
                Moby *to = &D_00222614[vars->f8];
                vu0_q way = vu0_sub_xyz(to->f10, from->f10);
                f32 left = 3.0f - vars->f14;
                f32 far = length(way);

                if (left * far < 7.0f) {
                    vars->f14 = 3.0f;
                } else {
                    vars->f14 += 7.0f / far;
                }
                moby->f10 = vu0_add_xyz(vu0_scale_xyz(way, vu0_float_x(vars->f14 - 2.0f)), from->f10);
            } else {
f32 reach = vars->f30 + 1.0f;
                Moby *from = &D_00222614[vars->f8];
                vu0_q turn[3];
                vu0_q way;
                f32 left, far;
                left = 4.0f - vars->f14;
                way = vu0_sub_xyz(vars->f20, from->f10);
                way = vu0_scale_xyz(way, vu0_float_x(reach));
                far = length_at(&way);
                if (left * far < 7.0f) {
                    sound_stop_handle(vars->f34);
                    vars->f34 = -1;
                    vars->f14 = 4.0f;
                    moby_set_state(moby, 5, -1);
                } else {
                    vars->f14 += 7.0f / far;
                }
                func_004FE1F0(turn, -0.34906584f);
                way = vu0_turn_xyz(way, turn);
                moby->f10 = vu0_add_xyz(vu0_scale_xyz(way, vu0_float_x(vars->f14 - 3.0f)), from->f10);
            }
        }
        callback_list_append(&D_0022239C, func_L07_003CAFE8, moby);
        break;
    case 5:
        if (func_L01_00524350(vars->f10)) {
            moby_set_state(moby, 6, -1);
        }
        callback_list_append(&D_0022239C, func_L07_003CAFE8, moby);
        break;
    case 6:
        if (moby->f6A >= 60) {
            vars->f30 = 0.0f;
            moby_set_state(moby, 7, -1);
        }
        { Moby *base = &D_00222614[vars->f8]; moby->f10 = base->f10; }
        callback_list_append(&D_0022239C, func_L07_003CAFE8, moby);
        break;
    case 7: {
        Moby *base;

        if (moby->f6A == 210) {
            sound_play_moby(1, 0x110, moby);
        }
        vars->f18 -= 0.0008726647f;
        if (vars->f18 < -0.34906584f) {
            vars->f18 = -0.34906584f;
            moby_set_state(moby, 8, -1);
        }
        base = &D_00222614[vars->f8];
        base->fF8 = angle_sub(vars->f1C, vars->f18);
        moby->f10 = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(vars->f20, base->f10), vu0_float_x(vars->f18 / -0.34906584f)), base->f10);
        callback_list_append(&D_0022239C, func_L07_003CAFE8, moby);
        break;
    }
    case 8:
        if (moby->f6A == 60) {
            sound_play_moby(2, 0x110, moby);
        }
        if (moby->f6A >= 61) {
            f32 now = vars->f14;
            f32 left = 5.0f - now;
            f32 height = 1000.0f;

            if (D_0021EA58 == 3) {
                height = 2000.0f;
            }
            if (left * height < 10.0f) {
                vars->f14 = 5.0f;
                moby_set_state(moby, 9, -1);
            } else {
                vars->f14 = now + 10.0f / height;
            }
            moby->f10 = vars->f20;
            moby->f10 = vu0_add_z(moby->f10, vu0_float_x((vars->f14 - 4.0f) * height));
        }
        callback_list_append(&D_0022239C, func_L07_003CAFE8, moby);
        break;
    case 9:
        callback_list_append(&D_0022239C, func_L07_003CAFE8, moby);
        break;
    case 10:
        callback_list_append(&D_0022239C, func_L07_003CAFE8, moby);
        break;
    }
    moby->f6A++;
}
