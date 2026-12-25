/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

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

extern s32 D_0021EAD8;
extern s32 D_0022241C;
extern Moby *D_00222694;
extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern f32 func_00454370(f32, f32);
extern Sound *sound_from_handle(s16);
extern void func_0046C6B0(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern void sound_stop_handle(s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern void func_004FF260(vu0_q *, f32);
extern s32 func_L01_00526630(s32);
extern void func_L07_003C9E08(Moby *);
extern void func_L07_003CB360(Moby *);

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
void func_L07_003C96E0(Moby *moby) {
    Vars *vars = moby->fAC;

    switch (moby->f20) {
    case 0:
        func_L07_003C9E08(moby);
        return;
    case 1:
        if (func_L01_00526630(vars->fC)) {
            if (vars->f0 >= 0) {
                func_0046C6B0(&D_00222694[vars->f0]);
                vars->f0 = -1;
            }
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        if (moby->f6A >= 50) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 3:
        if (moby->f6A >= 50) {
            vars->f14 = 1.0f;
            func_00474368(moby, 4, -1);
        } else {
            vars->f14 = moby->f6A / 50.0f;
        }
        func_00449A28(&D_0022241C, func_L07_003CB360, moby);
        break;
    case 4:
        if (moby->f6A >= 26) {
            if (!is_playing(moby, vars->f34)) {
                vars->f34 = func_004E2EF0(0, 0x114, moby);
            }
            if (vars->f14 < 2.0f) {
                Moby *to = &D_00222694[vars->f4];
                vu0_q way = vu0_sub_xyz(to->f10, vars->f20);
                f32 left = 2.0f - vars->f14;
                f32 far = length(way);

                if (left * far < 8.400001f) {
                    vars->f14 = 2.0f;
                } else {
                    vars->f14 += 8.400001f / far;
                }
                moby->f10 = vu0_add_xyz(vu0_scale_xyz(way, vu0_float_x(vars->f14 - 1.0f)), vars->f20);
            } else if (vars->f14 < 3.0f) {
                Moby *from = &D_00222694[vars->f4];
                Moby *to = &D_00222694[vars->f8];
                vu0_q way = vu0_sub_xyz(to->f10, from->f10);
                f32 left = 3.0f - vars->f14;
                f32 far = length(way);

                if (left * far < 8.400001f) {
                    vars->f14 = 3.0f;
                } else {
                    vars->f14 += 8.400001f / far;
                }
                moby->f10 = vu0_add_xyz(vu0_scale_xyz(way, vu0_float_x(vars->f14 - 2.0f)), from->f10);
            } else {
f32 reach = vars->f30 + 1.0f;
                Moby *from = &D_00222694[vars->f8];
                vu0_q turn[3];
                vu0_q way;
                f32 left, far;
                left = 4.0f - vars->f14;
                way = vu0_sub_xyz(vars->f20, from->f10);
                way = vu0_scale_xyz(way, vu0_float_x(reach));
                far = length_at(&way);
                if (left * far < 8.400001f) {
                    sound_stop_handle(vars->f34);
                    vars->f34 = -1;
                    vars->f14 = 4.0f;
                    func_00474368(moby, 5, -1);
                } else {
                    vars->f14 += 8.400001f / far;
                }
                func_004FF260(turn, -0.34906584f);
                way = vu0_turn_xyz(way, turn);
                moby->f10 = vu0_add_xyz(vu0_scale_xyz(way, vu0_float_x(vars->f14 - 3.0f)), from->f10);
            }
        }
        func_00449A28(&D_0022241C, func_L07_003CB360, moby);
        break;
    case 5:
        if (func_L01_00526630(vars->f10)) {
            func_00474368(moby, 6, -1);
        }
        func_00449A28(&D_0022241C, func_L07_003CB360, moby);
        break;
    case 6:
        if (moby->f6A >= 50) {
            vars->f30 = 0.0f;
            func_00474368(moby, 7, -1);
        }
        { Moby *base = &D_00222694[vars->f8]; moby->f10 = base->f10; }
        func_00449A28(&D_0022241C, func_L07_003CB360, moby);
        break;
    case 7: {
        Moby *base;

        if (moby->f6A == 175) {
            func_004E2EF0(1, 0x110, moby);
        }
        vars->f18 -= 0.0010471976f;
        if (vars->f18 < -0.34906584f) {
            vars->f18 = -0.34906584f;
            func_00474368(moby, 8, -1);
        }
        base = &D_00222694[vars->f8];
        base->fF8 = func_00454370(vars->f1C, vars->f18);
        moby->f10 = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(vars->f20, base->f10), vu0_float_x(vars->f18 / -0.34906584f)), base->f10);
        func_00449A28(&D_0022241C, func_L07_003CB360, moby);
        break;
    }
    case 8:
        if (moby->f6A == 50) {
            func_004E2EF0(2, 0x110, moby);
        }
        if (moby->f6A >= 51) {
            f32 now = vars->f14;
            f32 left = 5.0f - now;
            f32 height = 1000.0f;

            if (D_0021EAD8 == 3) {
                height = 2000.0f;
            }
            if (left * height < 12.0f) {
                vars->f14 = 5.0f;
                func_00474368(moby, 9, -1);
            } else {
                vars->f14 = now + 12.0f / height;
            }
            moby->f10 = vars->f20;
            moby->f10 = vu0_add_z(moby->f10, vu0_float_x((vars->f14 - 4.0f) * height));
        }
        func_00449A28(&D_0022241C, func_L07_003CB360, moby);
        break;
    case 9:
        func_00449A28(&D_0022241C, func_L07_003CB360, moby);
        break;
    case 10:
        func_00449A28(&D_0022241C, func_L07_003CB360, moby);
        break;
    }
    moby->f6A++;
}
