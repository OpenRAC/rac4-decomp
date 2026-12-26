#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x24];
    struct {
        u8 pad0[0x10];
        s32 f10;
    } *model_class;
    u8 pad28[0x70];
    s32 collision;
} Moby445D28;

typedef struct {
    u8 pad0[8];
    Moby445D28 *blocker;
    f32 strength;
    u8 pad10[4];
    s16 sound_handle;
    u8 want_off;
    u8 pad17;
    s32 delay;
    s32 delay_left;
} Vars445D28;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x8B];
    Vars445D28 *pvars;
    u8 padB0[0xE];
    u8 update_flags;
    u8 padBF;
} Parent445D28;

extern s32 D_00222A98;
extern void fading_barrier_draw_band(void);
extern s32 game_state;
extern u8 cameras[];

extern void fading_barrier_init(Parent445D28 *);
extern void moby_set_state(Parent445D28 *, s32, s32);
extern s32 timer_tick(s32 *);
extern void callback_list_append(void *, void (*)(void), Parent445D28 *);
extern s32 sound_is_playing_on_moby(Parent445D28 *, s16);
extern s16 sound_play_class_at(s32, s32, Parent445D28 *, void *, s32);
extern s16 sound_play_moby(s32, s32, Parent445D28 *);
extern void sound_stop_handle(s16);

static __inline__ s32 enter_state(Parent445D28 *p) {
    s32 r = (p->update_flags ^ 1) & 1;
    if (r != 0) {
        p->update_flags |= 1;
        return 1;
    }
    return 0;
}

/* Runs a barrier that fades out when asked to turn off and back in when asked to turn on, after
   a delay. While it shows it is drawn and hums, and its linked moby is solid only when it is
   fully on. */
void fading_barrier_update(Parent445D28 *arg0) {
    Vars445D28 *vars;

    if (arg0->state == 0) {
        fading_barrier_init(arg0);
    }

    vars = arg0->pvars;
    switch (arg0->state) {
    case 1:
        if (enter_state(arg0)) {
            vars->strength = 1.0f;
            vars->blocker->collision = vars->blocker->model_class->f10;
        }
        if (vars->want_off == 1) {
            vars->blocker->collision = 0;
            moby_set_state(arg0, 2, -1);
        }
        break;
    case 2:
        if (enter_state(arg0)) {
            vars->delay_left = vars->delay;
        }
        if (timer_tick(&vars->delay_left) != 0) {
            if (vars->want_off == 0) {
                moby_set_state(arg0, 4, -1);
            } else {
                vars->strength -= 0.05f;
                if (vars->strength <= 0.0f) {
                    vars->strength = 0.0f;
                    moby_set_state(arg0, 3, -1);
                }
            }
        }
        break;
    case 3:
        if (enter_state(arg0)) {
            vars->strength = 0.0f;
        }
        if (vars->want_off == 0) {
            moby_set_state(arg0, 4, -1);
        }
        break;
    case 4:
        if (enter_state(arg0)) {
            vars->delay_left = vars->delay;
        }
        if (timer_tick(&vars->delay_left) != 0) {
            if (vars->want_off == 1) {
                moby_set_state(arg0, 2, -1);
            } else {
                vars->strength += 0.05f;
                if (vars->strength >= 1.0f) {
                    vars->strength = 1.0f;
                    moby_set_state(arg0, 1, -1);
                }
            }
        }
        break;
    }

    if (vars->strength > 0.0f) {
        callback_list_append(&D_00222A98, fading_barrier_draw_band, arg0);
        if (vars->sound_handle != -1) {
            if (sound_is_playing_on_moby(arg0, vars->sound_handle) == 0) {
                vars->sound_handle = -1;
            }
        }
        if (vars->sound_handle == -1) {
            if (game_state == 1) {
                vars->sound_handle = sound_play_class_at(0, 4, arg0, cameras, 0x20DC);
            } else {
                vars->sound_handle = sound_play_moby(0, 4, arg0);
            }
        }
    } else if (vars->sound_handle != -1) {
        sound_stop_handle(vars->sound_handle);
        vars->sound_handle = -1;
    }
}
