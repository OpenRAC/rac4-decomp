#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 x10;
} Snd_446DA0;

typedef struct {
    u8 pad0[0x24];
    Snd_446DA0 *model_class;
    u8 pad28[0x98 - 0x28];
    s32 collision;
} Obj_446DA0;

typedef struct {
    u8 pad0[8];
    Obj_446DA0 *blocker;
    f32 strength;
    u8 pad10[4];
    s16 sound_handle;
    u8 want_off;
    u8 pad17;
    s32 delay;
    s32 delay_left;
} Vars_446DA0;

typedef struct {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[0xAC - 0x21];
    Vars_446DA0 *xAC;
    u8 padB0[0xBE - 0xB0];
    u8 xBE;
} Moby_446DA0;

extern s32 D_00222B98;
extern u8 cameras[];
extern s32 game_state;

extern s32 fading_barrier_init(Moby_446DA0 *);
extern void fading_barrier_draw_band();
extern void func_00474368(void *, s32, s32);
extern s32 timer_tick_pal(s32 *);
extern void callback_list_append_pal(void *, void (*)(), void *);
extern s32 sound_is_playing_on_moby_pal(void *, s32);
extern s32 sound_play_class_at(s32, s32, void *, void *, s32);
extern s32 sound_play_moby_pal(s32, u32, void *);
extern void sound_stop_handle(s32);

void fading_barrier_update(Moby_446DA0 *m) {
    Vars_446DA0 *p;
    s32 first;

    if (m->x20 == 0) {
        fading_barrier_init(m);
    }
    p = m->xAC;
    switch (m->x20) {
    case 1:
        if ((m->xBE ^ 1) & 1) {
            m->xBE |= 1;
            first = 1;
        } else {
            first = 0;
        }
        if (first) {
            p->strength = 1.0f;
            p->blocker->collision = p->blocker->model_class->x10;
        }
        if (p->want_off == 1) {
            p->blocker->collision = 0;
            func_00474368(m, 2, -1);
        }
        break;
    case 2:
        if ((m->xBE ^ 1) & 1) {
            m->xBE |= 1;
            first = 1;
        } else {
            first = 0;
        }
        if (first) {
            p->delay_left = ((p->delay << 2) + p->delay + 2) / 6;
        }
        if (timer_tick_pal(&p->delay_left)) {
            if (p->want_off == 0) {
                func_00474368(m, 4, -1);
            } else {
                p->strength -= 0.060000002f;
                if (p->strength <= 0.0f) {
                    p->strength = 0.0f;
                    func_00474368(m, 3, -1);
                }
            }
        }
        break;
    case 3:
        if ((m->xBE ^ 1) & 1) {
            m->xBE |= 1;
            first = 1;
        } else {
            first = 0;
        }
        if (first) {
            p->strength = 0.0f;
        }
        if (p->want_off == 0) {
            func_00474368(m, 4, -1);
        }
        break;
    case 4:
        if ((m->xBE ^ 1) & 1) {
            m->xBE |= 1;
            first = 1;
        } else {
            first = 0;
        }
        if (first) {
            p->delay_left = ((p->delay << 2) + p->delay + 2) / 6;
        }
        if (timer_tick_pal(&p->delay_left)) {
            if (p->want_off == 1) {
                func_00474368(m, 2, -1);
            } else {
                p->strength += 0.060000002f;
                if (1.0f <= p->strength) {
                    p->strength = 1.0f;
                    func_00474368(m, 1, -1);
                }
            }
        }
        break;
    }
    if (0.0f < p->strength) {
        callback_list_append_pal(&D_00222B98, fading_barrier_draw_band, m);
        if (p->sound_handle != -1) {
            if (sound_is_playing_on_moby_pal(m, p->sound_handle) == 0) {
                p->sound_handle = -1;
            }
            if (p->sound_handle != -1) {
                return;
            }
        }
        if (game_state == 1) {
            p->sound_handle = sound_play_class_at(0, 4, m, cameras, 0x20DC);
        } else {
            p->sound_handle = sound_play_moby_pal(0, 4, m);
        }
    } else if (p->sound_handle != -1) {
        sound_stop_handle(p->sound_handle);
        p->sound_handle = -1;
    }
}
