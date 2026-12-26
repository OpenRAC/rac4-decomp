/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_13.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    u8 playing;
    u8 pad11[0xB];
    void *owner;
} Sound;

typedef struct {
    vu0_q slide;
    vu0_q swing;
    vu0_q start;
    vu0_q angle;
    s32 pressedBy;
    s16 duration;
    s16 pad46;
    s16 locks;
    s16 pad4A;
    s32 sound;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x49];
    u16 timer;
    u8 pad6C[0x40];
    Vars *vars;
    u8 padB0[0xE];
    u8 flags;
    u8 padBF[0x31];
    vu0_q rotation;
} Door;

extern u8 *hero_list[];
extern s32 cuboid_contains_point(void *, s32, s32);
extern void moby_apply_start_offsets_l13(Door *);
extern Sound *sound_from_handle(s16);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern void sound_stop_handle(s32);
extern void func_00474368(void *, s32, s32);

/* A number of 60 Hz frames in 50 Hz frames. */
static __inline__ s32 frames_50(s32 n) {
    return (n * 5 + 2) / 6;
}

/* Whether the sound behind the handle still belongs to the door and is playing. */
static __inline__ s32 sound_alive(Door *door, s16 handle) {
    s32 alive = 0;
    Sound *sound = sound_from_handle(handle);
    if (sound != 0 && door == sound->owner) {
        alive = sound->playing != 0;
    }
    return alive;
}

/* Sets the door's rotation and keeps a copy on the stack, as the disc stores it there. */
static __inline__ void set_rotation(Door *door, vu0_q *copy, vu0_q value) {
    copy[0] = value;
    door->rotation = value;
}

/* Puts the door the given fraction of the way along its slide and swing. */
static __inline__ void place_door(Door *door, Vars *vars, vu0_q *angle, f32 ratio) {
    vu0_q slide = vars->slide;
    vu0_q amount = vu0_float_x(ratio);
    vu0_q swing;

    door->position = vu0_add_xyz(vars->start, vu0_scale_xyz(slide, amount));
    swing = vars->swing;
    set_rotation(door, angle, vu0_add_xyz(vars->angle, vu0_scale_xyz(swing, amount)));
}

/* Stops the door's sound, if it has one. */
static __inline__ void stop_sound(Vars *vars) {
    if (vars->sound != -1) {
        sound_stop_handle(vars->sound);
    }
    vars->sound = -1;
}

/* Runs a sliding door: waits for someone to press its switch, then moves it open and closed over the set time. */
void switch_sliding_door_update_l13(Door *door) {
    s32 pressed = 0;
    Vars *vars;
    s32 n;
    vu0_q angle[1]; /* written only: the disc stores the rotation to the stack */

    vars = door->vars;
    if (!(door->flags & 4)) {
        if (vars->pressedBy >= 0) {
            u8 *player = hero_list[0];
            s32 i;

            for (i = 0; i < 10; i++, player = hero_list[i]) {
                if (player != 0 && cuboid_contains_point(player + 0xA0, vars->pressedBy, 0)) {
                    if (vars->locks != 0) {
                        door->flags |= 4;
                    }
                    pressed = 1;
                    break;
                }
            }
        }
    } else {
        pressed = 1;
    }
    switch (door->state) {
    case 0:
        moby_apply_start_offsets_l13(door);
        break;
    case 1:
        if (!sound_alive(door, vars->sound)) {
            vars->sound = sound_play_moby_pal(0, 4, door);
        }
        n = door->timer;
        if (n >= frames_50(vars->duration)) {
            {
                vu0_q slide = vars->slide;

                door->position = vu0_add_xyz(vars->start, slide);
            }
            {
                vu0_q swing = vars->swing;

                set_rotation(door, angle, vu0_add_xyz(vars->angle, swing));
            }
            stop_sound(vars);
            func_00474368(door, 2, -1);
        } else if (!pressed) {
            func_00474368(door, 3, -1);
            door->timer = frames_50(vars->duration) - n;
        } else {
            place_door(door, vars, angle, (f32)n / (f32)vars->duration);
        }
        break;
    case 2:
        if (!pressed) {
            func_00474368(door, 3, -1);
        }
        break;
    case 3:
        if (!sound_alive(door, vars->sound)) {
            vars->sound = sound_play_moby_pal(0, 4, door);
        }
        n = door->timer;
        if (frames_50(vars->duration) < n) {
            door->position = vars->start;
            set_rotation(door, angle, vars->angle);
            stop_sound(vars);
            func_00474368(door, 4, -1);
        } else if (pressed == 1) {
            func_00474368(door, 1, -1);
            door->timer = frames_50(vars->duration) - n;
        } else {
            place_door(door, vars, angle, 1.0f - (f32)n / (f32)vars->duration);
        }
        break;
    case 4:
        if (pressed == 1) {
            func_00474368(door, 1, -1);
        }
        break;
    }
    door->timer++;
}
