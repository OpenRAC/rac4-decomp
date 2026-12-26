#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    struct {
        u8 pad0[0x10];
        s32 f10;
    } *model_class;
    u8 pad28[0x70];
    s32 collision;
} Moby4522F8;

typedef struct {
    s32 cuboid;
    Moby4522F8 *panel;
    u8 pad8[4];
    f32 opacity;
    s16 sound_handle;
    u8 on;
    u8 pad13[5];
    s32 fade_delay;
    s32 delay_left;
} BarrierVars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x8B];
    BarrierVars *pvars;
    u8 padB0[0xE];
    u8 update_flags;
    u8 padBF;
} BarrierMoby;

typedef struct {
    u8 pad0[0x30];
    vu0_q position;
    u8 pad40[0x40];
} Elem80_4522F8;

extern s32 D_00222A98;
extern void panel_barrier_draw(void);
extern s32 game_state;
extern u8 cameras[];
extern Elem80_4522F8 *level_cuboids;

extern void panel_barrier_init(BarrierMoby *);
extern void moby_set_state(BarrierMoby *, s32, s32);
extern s32 timer_tick(s32 *);
extern void callback_list_append(void *, void (*)(void), BarrierMoby *);
extern s32 sound_is_playing_on_moby(BarrierMoby *, s16);
extern s16 sound_play_class_at(s32, s32, BarrierMoby *, void *, s32);
extern s16 sound_play_moby(s32, s32, BarrierMoby *);
extern void sound_stop_handle(s16);

static __inline__ s32 enter_state(BarrierMoby *p) {
    s32 r = (p->update_flags ^ 1) & 1;
    if (r != 0) {
        p->update_flags |= 1;
        return 1;
    }
    return 0;
}

/* Per-frame update of a barrier moby: fades its panel out and back in as it is switched off and
   on, with a delay before each fade, plays its sounds, turns the panel's collision off when
   switched off and queues it for drawing while visible. */
void panel_barrier_update(BarrierMoby *moby) {
    BarrierVars *vars;

    if (moby->state == 0) {
        panel_barrier_init(moby);
    }

    vars = moby->pvars;
    switch (moby->state) {
    case 1:
        if (enter_state(moby)) {
            vars->panel->collision = vars->panel->model_class->f10;
        }
        if (vars->sound_handle != -1) {
            if (sound_is_playing_on_moby(moby, vars->sound_handle) == 0) {
                vars->sound_handle = -1;
            }
        }
        if (vars->sound_handle == -1) {
            if (game_state == 1) {
                vars->sound_handle = sound_play_class_at(1, 4, moby, cameras, 0x2108);
            } else {
                vars->sound_handle = sound_play_moby(1, 4, moby);
            }
        }
        if (vars->on == 0) {
            vars->panel->collision = 0;
            if (vars->sound_handle != -1) {
                sound_stop_handle(vars->sound_handle);
                vars->sound_handle = -1;
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (enter_state(moby)) {
            if (game_state == 1) {
                sound_play_class_at(2, 0, moby, cameras, 0x2108);
            } else {
                sound_play_moby(2, 0, moby);
            }
            vars->delay_left = vars->fade_delay;
        }
        if (timer_tick(&vars->delay_left) != 0) {
            if (vars->on == 1) {
                moby_set_state(moby, 4, -1);
            } else {
                vars->opacity -= 0.05f;
                if (vars->opacity <= 0.0f) {
                    vars->opacity = 0.0f;
                    moby_set_state(moby, 3, -1);
                }
            }
        }
        break;
    case 3:
        if (vars->on == 1) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (enter_state(moby)) {
            if (game_state == 1) {
                sound_play_class_at(0, 0, moby, cameras, 0x2108);
            } else {
                sound_play_moby(0, 0, moby);
            }
            vars->delay_left = vars->fade_delay;
        }
        if (timer_tick(&vars->delay_left) != 0) {
            if (vars->on == 0) {
                moby_set_state(moby, 2, -1);
            } else {
                vars->opacity += 0.05f;
                if (vars->opacity >= 1.0f) {
                    vars->opacity = 1.0f;
                    moby_set_state(moby, 1, -1);
                }
            }
        }
        break;
    }

    if (vars->opacity > 0.0f) {
        void (*fn)(void) = panel_barrier_draw;
        vars->panel->position = ((Elem80_4522F8 *)((u8 *)level_cuboids + (vars->cuboid << 7)))->position;
        callback_list_append(&D_00222A98, fn, moby);
    }
}
