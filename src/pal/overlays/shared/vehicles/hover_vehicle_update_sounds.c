/* cflags: -mvu0-use-vf0-vf3 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x1A0];
    s32 f1A0;
} Pad;

typedef struct {
    u8 pad0[0x266D];
    u8 is_local;
    u8 pad266E[0x2F00 - 0x266E];
    Pad *pad;
} Player;

typedef struct {
    u8 pad0[0x250];
    vu0_q velocity;
    u8 pad260[0x2B8 - 0x260];
    Player *player;
    u8 pad2BC[0x2E0 - 0x2BC];
    u8 f2E0;
    s16 f2E2;
} Body;

typedef struct {
    u8 pad0[0x2D0];
    Body *body;
    u8 pad2D4[3];
    u8 f2D7;
    u8 pad2D8[8];
    f32 f2E0;
    u8 pad2E4[0x32D - 0x2E4];
    u8 state;
    u8 pad32E[0x348 - 0x32E];
    s16 f348;
    s16 f34A;
    s16 f34C;
    s16 f34E;
    s16 engine_pitch;
    s16 fade_frames;
    u8 pad354[0x3F0 - 0x354];
    f32 f3F0[4];
    u8 pad400[0x10];
    f32 previous_spring_length[4];
    u8 pad420[0x72A - 0x420];
    s16 f72A;
} Vars;

typedef struct {
    u8 pad0[0x67];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q fC0;
} Moby;

typedef struct {
    u8 pad0[0x19];
    u8 f19;
} Voice;

typedef struct {
    u8 pad0[4];
    Voice *voice;
    u8 pad8[8];
    u8 is_playing;
    u8 pad11[0xB];
    Moby *moby;
} Sound;

extern Sound *sound_from_handle(s16);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void sound_stop_handle(s16);
extern s32 walker_vehicle_is_driven(Moby *);
extern void hover_vehicle_delete_flames(Moby *, Vars *);
extern s32 timer_tick_short(s16 *);
extern s32 sound_set_volume(s16, s32);
extern s32 sound_set_pitch(s16, s32);
extern s32 lerp_int(s32, s32, f32);

/* Whether a sound still plays for an object. */
static __inline__ s32 sound_alive(Moby *moby, s16 handle) {
    s32 alive = 0;
    Sound *sound = sound_from_handle(handle);

    if (sound != 0 && moby == sound->moby) {
        if (sound->is_playing) {
            alive = 1;
        }
    }
    return alive;
}

/* Stops a sound that still plays for an object. */
#define STOP_SOUND(moby, handle)                                              \
    {                                                                         \
        Sound *sound_ = func_004546C8(handle);                                \
                                                                              \
        if (sound_ != 0 && (moby) == sound_->moby && sound_->is_playing != 0) {      \
            func_004E2A48(handle);                                            \
            handle = -1;                                                      \
        }                                                                     \
    }

/* Length of a vector. */
static __inline__ f32 length_of(const vu0_q *v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(*v), vu0_ones()), saved));
}

/* v scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* One number as a part of another. */
static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* Updates the sounds of a vehicle: engine, boost, skid, horn and suspension for the local driver, a distant loop otherwise. */
void hover_vehicle_update_sounds(Moby *moby) {
    Vars *vars = moby->vars;
    f32 fade;
    s32 volume;

    if (vars->state == 1) {
        if (walker_vehicle_is_driven(moby)) {
            sound_play_moby_pal(6, 0, moby);
            STOP_SOUND(moby, vars->f34A)
            vars->state = 0;
        } else if (moby->f67 == 0xA) {
            sound_play_moby_pal(0xB, 0, moby);
            STOP_SOUND(moby, vars->f348)
            STOP_SOUND(moby, vars->f34A)
            STOP_SOUND(moby, vars->f34C)
            STOP_SOUND(moby, vars->f34E)
            STOP_SOUND(moby, vars->f72A)
            vars->state = 2;
            hover_vehicle_delete_flames(moby, vars);
        } else {
            if (!sound_alive(moby, vars->f34C)) {
                vars->f34C = sound_play_moby_pal(7, 4, moby);
            }
            if (timer_tick_short(&vars->fade_frames) == 0) {
                fade = vars->fade_frames * 0.016666668f;
                volume = fade * 1024.0f;
                sound_set_pitch(vars->f34A, fade * vars->engine_pitch);
                sound_set_volume(vars->f34A, volume);
                sound_set_volume(vars->f34C, 0x400 - volume);
            } else {
                STOP_SOUND(moby, vars->f34A)
            }
        }
    } else if ((vars->state & 0x7F) == 0) {
        if (!walker_vehicle_is_driven(moby)) {
            vars->fade_frames = 0x3C;
            STOP_SOUND(moby, vars->f348)
            STOP_SOUND(moby, vars->f34E)
            STOP_SOUND(moby, vars->f72A)
            vars->state = 1;
        } else if (moby->f67 == 0xA) {
            sound_play_moby_pal(0xB, 0, moby);
            STOP_SOUND(moby, vars->f348)
            STOP_SOUND(moby, vars->f34A)
            STOP_SOUND(moby, vars->f34C)
            STOP_SOUND(moby, vars->f34E)
            STOP_SOUND(moby, vars->f72A)
            vars->state = 2;
            hover_vehicle_delete_flames(moby, vars);
        } else {
            f32 speed, side;
            vu0_q nose;
            s32 i;

            STOP_SOUND(moby, vars->f34C)
            if (!(vars->state & 0x80)) {
                sound_stop_handle(vars->f72A);
            }
            vars->f2D7 = vars->f2D7 < 0x15 ? vars->f2D7 : 0x14;
            fade = vars->f2D7 * 0.05f;
            fade *= fade;
            if (vars->f2D7 != 0) {
                s32 pitch = (s32)(fade * 1016.0f) - 0xFE;

                if (!sound_alive(moby, vars->f348)) {
                    vars->f348 = sound_play_moby_pal(9, 4, moby);
                }
                if (vars->f348 != -1) {
                    sound_set_pitch(vars->f348, pitch);
                    sound_set_volume(vars->f348, 0x190);
                }
            } else {
                STOP_SOUND(moby, vars->f348)
            }
            speed = length_of(&vars->body->velocity);
            if (!sound_alive(moby, vars->f34A)) {
                vars->f34A = sound_play_moby_pal(8, 4, moby);
            }
            if (vars->body->f2E0 == 0) {
                vars->engine_pitch = (s32)(speed * 4064.0f) + (s32)(fabs_asm(vars->f2E0) * 60000.0f);
            } else if (vars->body->f2E2 > 8) {
                vars->engine_pitch++;
                vars->engine_pitch = vars->engine_pitch < 0xFE1 ? vars->engine_pitch : 0xFE0;
            }
            if (vars->f34A != -1) {
                sound_set_pitch(vars->f34A, vars->engine_pitch);
            }
            nose = moby->fC0;
            side = fabs_asm(dot(nose, unit_of(vars->body->velocity)));
            if (speed > 0.1f && vars->body->f2E0 == 0 && side < 0.89f) {
                if (!sound_alive(moby, vars->f34E)) {
                    vars->f34E = sound_play_moby_pal(0xA, 4, moby);
                }
                if (vars->f34E != -1) {
                    s32 pitch;
                    f32 slide = ratio(side - 0.445f, 0.445f);

                    slide = slide < 1.0f ? slide : 1.0f;
                    slide = slide > 0.0f ? slide : 0.0f;
                    pitch = lerp_int(-0x1FC, -0x3F8, slide);
                    sound_set_pitch(vars->f34E, pitch);
                }
            } else {
                STOP_SOUND(moby, vars->f34E)
            }
            if (vars->body->player != 0 && (vars->body->player->pad->f1A0 & 0x200)) {
                if (!sound_alive(moby, vars->f72A)) {
                    if (vars->body->player->is_local != 0) {
                        Sound *sound;

                        vars->f72A = sound_play_moby_pal(0xE, 0x24, moby);
                        sound = sound_from_handle(vars->f72A);
                        if (sound != 0 && sound->voice != 0) {
                            sound->voice->f19 |= 0x10;
                        }
                    } else {
                        vars->f72A = sound_play_moby_pal(0xE, 4, moby);
                    }
                    vars->state |= 0x80;
                }
            } else {
                vars->state &= 0x7F;
            }
            for (i = 0; i < 4; i++) {
                if (fabs_asm(vars->f3F0[i] - vars->previous_spring_length[i]) > 0.3f) {
                    sound_play_moby_pal(2, 0, moby);
                    break;
                }
            }
            *(vu0_q *)vars->previous_spring_length = *(vu0_q *)vars->f3F0;
        }
    } else if (vars->state == 2) {
        if (moby->f67 != 0xA && moby->f67 != 7 && moby->f67 != 8) {
            vars->state = 1;
        }
    }
}
