/* cflags: -mvu0-use-vf0-vf2 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Pad {
    char _p0[0x10C];
    f32 left_stick_y;
    char _p110[0x90];
    s32 buttons;
} Pad;
typedef struct Player {
    char _p0[0x370];
    s32 state_frames;
    char _p374[0x46];
    s16 input_lock_timer;
    char _p3BC[0x2210];
    s32 state;
    char _p25D0[0x9D];
    u8 is_local;
    char _p266E[0x892];
    Pad *pad;
} Player;
typedef struct Seats {
    char _p0[0x2B8];
    Player *driver;
} Seats;
typedef struct Vars {
    char _p0[0x170];
    Seats *body;
    char _p174[0x87];
    u8 sound_state;
    char _p1FC[0x24];
    s16 engine_sound;
    s16 idle_sound;
    s16 thrust_sound;
    s16 turn_sound;
    f32 wobble_angle;
    char _p22C[0x40];
    s16 button_sound;
    char _p26E[0x32];
    vu0_q velocity;
    char _p2B0[0x10];
    f32 turn_rate;
} Vars;
typedef struct Moby {
    char _p0[0x67];
    u8 f67;
    char _p68[0x44];
    Vars *pvars;
} Moby;
typedef struct Voice {
    char _p0[0x19];
    u8 f19;
} Voice;
typedef struct Sound {
    char _p0[4];
    Voice *voice;
    char _p8[8];
    u8 is_playing;
    char _p11[0xB];
    Moby *moby;
} Sound;

extern Sound *sound_from_handle(s16);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void sound_stop_handle(s16);
extern s32 vehicle_has_driver(Moby *);
extern s32 sound_set_volume(s16, s32);
extern s32 sound_set_pitch(s16, s32);
extern f32 angle_add(f32, f32);
extern f32 math_sin(f32);
extern s32 lerp_int(s32, s32, f32);

static inline s32 sound_alive(Moby *moby, s16 handle) {
    s32 alive = 0;
    Sound *sound = sound_from_handle(handle);
    if (sound != 0 && moby == sound->moby) {
        if (sound->is_playing) {
            alive = 1;
        }
    }
    return alive;
}

static inline f32 length_of(const vu0_q *v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(*v), vu0_ones()), saved));
}

/* Updates a vehicle's sounds by state: an idle loop while nobody drives it, and engine, turning,
   thrust and button-held loops while it has a driver. Stops them in moby states 7, 8 and 10. */
void vehicle_update_sounds(Moby *moby) {
    Vars *vars = moby->pvars;
    Player *player = vars->body->driver;
    Pad *pad = 0;

    if (player != 0) {
        if (player->input_lock_timer == 0) {
            pad = player->pad;
        }
        if (player->state == 0x31 && player->state_frames == 0) {
            sound_play_moby(1, 0, moby);
        }
    }
    switch (vars->sound_state) {
    case 2:
        if (moby->f67 != 0xA && moby->f67 != 7 && moby->f67 != 8) {
            vars->sound_state = 1;
        }
        break;
    case 1:
        if (vehicle_has_driver(moby)) {
            sound_stop_handle(vars->idle_sound);
            vars->sound_state = 0;
        } else if (moby->f67 == 0xA) {
            sound_stop_handle(vars->idle_sound);
            sound_stop_handle(vars->thrust_sound);
            sound_stop_handle(vars->engine_sound);
            sound_stop_handle(vars->turn_sound);
            sound_stop_handle(vars->button_sound);
            sound_play_moby(0, 0, moby);
            vars->sound_state = 2;
        } else if (moby->f67 == 7 || moby->f67 == 8) {
            sound_stop_handle(vars->idle_sound);
            sound_stop_handle(vars->thrust_sound);
            sound_stop_handle(vars->engine_sound);
            sound_stop_handle(vars->turn_sound);
            sound_stop_handle(vars->button_sound);
            vars->sound_state = 2;
        } else {
            if (!sound_alive(moby, vars->idle_sound)) {
                vars->idle_sound = sound_play_moby(3, 4, moby);
            }
            sound_set_volume(vars->idle_sound, 0x300);
        }
        break;
    case 0:
        if (!vehicle_has_driver(moby)) {
            sound_stop_handle(vars->thrust_sound);
            sound_stop_handle(vars->engine_sound);
            sound_stop_handle(vars->turn_sound);
            sound_stop_handle(vars->button_sound);
            vars->sound_state = 1;
        } else if (moby->f67 == 0xA) {
            sound_stop_handle(vars->thrust_sound);
            sound_stop_handle(vars->engine_sound);
            sound_stop_handle(vars->turn_sound);
            sound_stop_handle(vars->button_sound);
            sound_play_moby(0, 0, moby);
            vars->sound_state = 2;
        } else {
            f32 speed, wobble_offset, turn_amount, thrust_amount;
            s32 pitch, volume;

            if (!sound_alive(moby, vars->engine_sound)) {
                vars->engine_sound = sound_play_moby(2, 4, moby);
            }
            speed = length_of(&vars->velocity);
            vars->wobble_angle = angle_add(vars->wobble_angle, 0.07853982f);
            wobble_offset = math_sin(vars->wobble_angle);
            pitch = lerp_int(-0x17D, 0x477, speed);
            sound_set_pitch(vars->engine_sound, pitch + (s32)(wobble_offset * 40.0f));
            sound_set_volume(vars->engine_sound, 0x300);
            turn_amount = fabs_asm(vars->turn_rate);
            if (turn_amount > 0.00001f) {
                if (!sound_alive(moby, vars->turn_sound)) {
                    vars->turn_sound = sound_play_moby(5, 4, moby);
                }
                turn_amount *= 2.0f;
                turn_amount = turn_amount < 1.0f ? turn_amount : 1.0f;
                turn_amount = turn_amount > 0.0f ? turn_amount : 0.0f;
                volume = lerp_int(0x258, 0x2EE, turn_amount);
                sound_set_volume(vars->turn_sound, volume);
                pitch = lerp_int(0, 0x2FA, turn_amount);
                sound_set_pitch(vars->turn_sound, pitch);
            } else {
                sound_stop_handle(vars->turn_sound);
            }
            thrust_amount = 0.0f;
            if (pad != 0) {
                thrust_amount = pad->left_stick_y;
            }
            if (thrust_amount > 0.0001f) {
                if (!sound_alive(moby, vars->thrust_sound)) {
                    vars->thrust_sound = sound_play_moby(4, 4, moby);
                }
                volume = lerp_int(0, 0x200, thrust_amount);
                pitch = lerp_int(-0xFE, 0xFE, thrust_amount);
                sound_set_volume(vars->thrust_sound, volume);
                sound_set_pitch(vars->thrust_sound, pitch);
            } else {
                sound_stop_handle(vars->thrust_sound);
            }
            if (pad != 0 && (pad->buttons & 0x200)) {
                if (!sound_alive(moby, vars->button_sound)) {
                    if (vars->body->driver->is_local != 0) {
                        Sound *sound;
                        vars->button_sound = sound_play_moby(0xB, 0x24, moby);
                        sound = sound_from_handle(vars->button_sound);
                        if (sound != 0 && sound->voice != 0) {
                            sound->voice->f19 |= 0x10;
                        }
                    } else {
                        vars->button_sound = sound_play_moby(0xB, 4, moby);
                    }
                }
            } else {
                sound_stop_handle(vars->button_sound);
            }
        }
        break;
    }
}
