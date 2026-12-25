/* cflags: -mvu0-use-vf0-vf3 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x1A0];
    s32 f1A0;
} Pad;

typedef struct {
    u8 pad0[0x2F00];
    Pad *pad;
} Player;

typedef struct {
    u8 pad0[0x250];
    vu0_q velocity;
    u8 pad260[0x2B8 - 0x260];
    Player *player;
} Body;

typedef struct {
    u8 pad0[0x170];
    Body *body;
    u8 pad174[0x1D4 - 0x174];
    f32 f1D4;
    u8 pad1D8[0x1F4 - 0x1D8];
    f32 f1F4;
    u8 pad1F8[9];
    u8 f201;
    u8 pad202;
    u8 state;
    s16 f204;
    s16 f206;
    s16 f208;
    s16 f20A;
    u8 f20C;
} Vars;

typedef struct Moby {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x46];
    u8 f67;
} Moby;

typedef struct {
    u8 pad0[0x19];
    u8 f19;
} Voice;

typedef struct {
    u8 pad0[4];
    Voice *voice;
    u8 pad8[8];
    u8 f10;
    u8 pad11[0xB];
    struct Moby *moby;
} Sound;

s32 D_00222168 = 0xAF0;
s32 D_0022216C = 0xFA;
s32 D_00222170 = -0x100;
s32 D_00222174 = 0x300;
s32 D_00222178 = 45;
s32 D_0022217C = 0x200;
s32 D_00222180 = 0x180;
s32 D_00222184 = 20;
s32 D_00222188 = 0x4B0;
s32 D_0022218C = -0xFE;
f32 D_0022219C = 0.4f;

extern s32 func_00453568(void *);
extern Sound *sound_from_handle(s16);
extern s32 lerp_int(s32, s32, f32);
extern void sound_stop_handle(s16);
extern s32 sound_play_moby(s32, s32, Moby *);
extern s32 func_L00_0066D6B0(s16, s32);
extern s32 func_L01_00627218(s16, s32);

/* Whether a sound still plays for an object. */
static __inline__ s32 sound_alive(Moby *moby, s16 handle) {
    s32 alive = 0;
    Sound *sound = sound_from_handle(handle);

    if (sound != 0 && moby == sound->moby) {
        if (sound->f10) {
            alive = 1;
        }
    }
    return alive;
}

/* Length of a vector. */
static __inline__ f32 length_of(const vu0_q *v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(*v), vu0_ones()), saved));
}

/* One number as a part of another. */
static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* Updates the sounds of a vehicle: idle, engine, thrust and horn while it is driven, a fading loop when it is left. */
void func_L02_004C8A90(Moby *moby, Vars *vars) {
    Body *body = vars->body;
    f32 fade = 0.0f;

    if ((vars->state & 0x7F) == 1) {
        if (body->player != 0 && moby->f20 != 3) {
            sound_play_moby(0xB, 0, moby);
            vars->state = 0;
        } else if (moby->f67 == 0xA) {
            sound_play_moby(7, 0, moby);
            sound_stop_handle(vars->f208);
            sound_stop_handle(vars->f206);
            sound_stop_handle(vars->f204);
            vars->state = 2;
        } else {
            if (!sound_alive(moby, vars->f204)) {
                vars->f204 = sound_play_moby(5, 4, moby);
            }
            if (func_00453568(&vars->f201) == 0) {
                s32 volume;

                fade = vars->f201 * ratio(1.0f, D_00222178);
                volume = fade * 1024.0f;
                func_L01_00627218(vars->f206, D_0022216C + (s32)(fade * (vars->f20A - D_0022216C)));
                func_L00_0066D6B0(vars->f206, volume);
                func_L00_0066D6B0(vars->f204, 0x400 - volume);
            } else {
                sound_stop_handle(vars->f206);
            }
        }
    } else if ((vars->state & 0x7F) == 0) {
        if (body->player == 0 || moby->f20 == 3) {
            vars->f201 = D_00222178;
            sound_stop_handle(vars->f208);
            sound_stop_handle(vars->f204);
            vars->state = 1;
        } else if (moby->f67 == 0xA) {
            sound_play_moby(7, 0, moby);
            sound_stop_handle(vars->f208);
            sound_stop_handle(vars->f206);
            sound_stop_handle(vars->f204);
            vars->state = 2;
        } else {
            s32 limit;

            if (!(vars->state & 0x80)) {
                sound_stop_handle(vars->f204);
            }
            limit = (vars->f1F4 < -0.25f ? vars->f1F4 : -0.25f) * -D_00222184;
            if (vars->f1F4 < 0.0f) {
                vars->f20C = limit < vars->f20C + 1 ? limit : vars->f20C + 1;
            } else if (vars->f20C != 0) {
                vars->f20C--;
            }
            fade = vars->f20C * (1.0f / D_00222184);
            fade *= fade;
            if (vars->f20C != 0) {
                s32 pitch = D_0022218C + (s32)((D_00222188 - D_0022218C) * fade);

                if (!sound_alive(moby, vars->f208)) {
                    sound_stop_handle(vars->f208);
                    vars->f208 = sound_play_moby(4, 4, moby);
                }
                if (vars->f208 != -1) {
                    func_L01_00627218(vars->f208, pitch);
                    func_L00_0066D6B0(vars->f208, D_00222180);
                }
            } else {
                sound_stop_handle(vars->f208);
            }
            if (!sound_alive(moby, vars->f206)) {
                sound_stop_handle(vars->f206);
                vars->f206 = sound_play_moby(3, 4, moby);
            }
            vars->f20A = D_0022216C + (s32)(length_of(&body->velocity) * (D_00222168 - D_0022216C));
            if (vars->f206 != -1) {
                s32 bend;

                if (vars->f1D4 < D_0022219C) {
                    f32 part = ratio(vars->f1D4, D_0022219C);

                    part *= part;
                    part *= part;
                    bend = lerp_int(D_00222170, 0, part);
                } else {
                    f32 part = vars->f1D4 - D_0022219C;

                    part = part / (1.0f - D_0022219C);
                    bend = lerp_int(0, D_00222174, part);
                }
                vars->f20A += bend;
            }
            if (vars->f206 != -1) {
                func_L01_00627218(vars->f206, vars->f20A);
                func_L00_0066D6B0(vars->f206, D_0022217C);
            }
            if (vars->body->player->pad->f1A0 & 0x200) {
                if (!sound_alive(moby, vars->f204)) {
                    Sound *sound;

                    vars->f204 = sound_play_moby(0xC, 0x24, moby);
                    sound = sound_from_handle(vars->f204);
                    if (sound != 0 && sound->voice != 0) {
                        sound->voice->f19 |= 0x10;
                    }
                    vars->state |= 0x80;
                }
            } else {
                vars->state &= 0x7F;
            }
        }
    } else if (vars->state == 2) {
        if (moby->f67 != 0xA && moby->f67 != 7 && moby->f67 != 8) {
            vars->state = 1;
        }
    }
}
