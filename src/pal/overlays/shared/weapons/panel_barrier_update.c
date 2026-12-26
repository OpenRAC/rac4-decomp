#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    s32 x10;
} Snd_453578;

typedef struct {
    u8 pad0[0x10];
    u128 x10;
    u8 pad20[0x24 - 0x20];
    Snd_453578 *x24;
    u8 pad28[0x98 - 0x28];
    s32 x98;
} Obj_453578;

typedef struct {
    s32 cuboid;
    Obj_453578 *panel;
    u8 pad8[4];
    f32 opacity;
    s16 sound_handle;
    u8 on;
    u8 pad13[0x18 - 0x13];
    s32 fade_delay;
    s32 delay_left;
} BarrierVars;

typedef struct {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[0xAC - 0x21];
    BarrierVars *xAC;
    u8 padB0[0xBE - 0xB0];
    u8 xBE;
} Moby_453578;

extern s32 D_00222B98;
extern u8 cameras[];
extern s32 game_state;
extern u8 *level_cuboids;

extern void panel_barrier_init(Moby_453578 *);
extern void panel_barrier_draw();
extern void func_00474368(void *, s32, s32);
extern s32 timer_tick_pal(s32 *);
extern void callback_list_append_pal(void *, void (*)(), void *);
extern s32 sound_is_playing_on_moby_pal(void *, s32);
extern s32 sound_play_class_at(s32, s32, void *, void *, s32);
extern s32 sound_play_moby_pal(s32, u32, void *);
extern void sound_stop_handle(s32);

void panel_barrier_update(Moby_453578 *m) {
    BarrierVars *p;
    s32 first;

    if (m->x20 == 0) {
        panel_barrier_init(m);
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
            p->panel->x98 = p->panel->x24->x10;
        }
        if (p->sound_handle != -1) {
            if (sound_is_playing_on_moby_pal(m, p->sound_handle) == 0) {
                p->sound_handle = -1;
            }
            if (p->sound_handle != -1) {
                goto playing;
            }
        }
        if (game_state == 1) {
            p->sound_handle = sound_play_class_at(1, 4, m, cameras, 0x2108);
        } else {
            p->sound_handle = sound_play_moby_pal(1, 4, m);
        }
    playing:
        if (p->on == 0) {
            p->panel->x98 = 0;
            if (p->sound_handle != -1) {
                sound_stop_handle(p->sound_handle);
                p->sound_handle = -1;
            }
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
            if (game_state == 1) {
                sound_play_class_at(2, 0, m, cameras, 0x2108);
            } else {
                sound_play_moby_pal(2, 0, m);
            }
            p->delay_left = ((p->fade_delay << 2) + p->fade_delay + 2) / 6;
        }
        if (timer_tick_pal(&p->delay_left)) {
            if (p->on == 1) {
                func_00474368(m, 4, -1);
            } else {
                p->opacity -= 0.060000002f;
                if (p->opacity <= 0.0f) {
                    p->opacity = 0.0f;
                    func_00474368(m, 3, -1);
                }
            }
        }
        break;
    case 3:
        if (p->on == 1) {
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
            if (game_state == 1) {
                sound_play_class_at(0, 0, m, cameras, 0x2108);
            } else {
                sound_play_moby_pal(0, 0, m);
            }
            p->delay_left = ((p->fade_delay << 2) + p->fade_delay + 2) / 6;
        }
        if (timer_tick_pal(&p->delay_left)) {
            if (p->on == 0) {
                func_00474368(m, 2, -1);
            } else {
                p->opacity += 0.060000002f;
                if (1.0f <= p->opacity) {
                    p->opacity = 1.0f;
                    func_00474368(m, 1, -1);
                }
            }
        }
        break;
    }
    if (0.0f < p->opacity) {
        p->panel->x10 = *(u128 *)((p->cuboid << 7) + level_cuboids + 0x30);
        callback_list_append_pal(&D_00222B98, panel_barrier_draw, m);
    }
}
