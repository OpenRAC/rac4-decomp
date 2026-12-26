#include "pal/particle_table.h"
#include "pal/l01_callback_head.h"
#include "pal/object_callback.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Tgt {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[0x9B];
    s16 xBC;
} Tgt;

typedef struct AreaBurstVars {
    s32 x0;
    s32 frames_left;
    void *x8;
    void *xC;
    s32 x10;
    s32 target_class_id;
    Tgt *target;
    u8 *x1C;
} AreaBurstVars;

typedef struct Moby {
    u8 pad0[0x10];
    f32 x10[4];
    u8 state;
    u8 pad21[0x8B];
    AreaBurstVars *pvars;
} Moby;

typedef struct E { s32 x0; } E;
extern E D_00222C50;
extern void screen_white_fade_draw(void *);

extern s32 timer_tick_pal(s32 *p);
extern f32 math_cos(f32 x);
extern void point_light_remove(s32 x);
extern void moby_delete_pal(void *p);
extern void moby_joint_world_position_pal(Tgt *t, s32 a, f32 *out);
extern s32 rand_int_pal(s32 a, s32 b);
extern void func_00474368(Moby *m, s32 a, s32 b);
extern void sound_play_class_on_moby_pal(s32 a, s32 b, Moby *m, s32 c);
extern u8 *func_L00_0061AB40(f32 *a, void *b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, f32 i, f32 j, f32 k);
extern void area_fx_held_sparks_spawn(Moby *m);
extern void area_fx_spiral_add(Moby *m);
extern void area_fx_orbit_sparks_update(Moby *m);
extern void area_fx_pushed_sparks_update(Moby *m);

// Per-frame update of a timed moby: state 0 starts it, state 3 runs the countdown and spawns effects, state 4 frees it when the timer ends.
void area_fx_burst_update(Moby *m) {
    f32 pos[4];
    AreaBurstVars *v;
    u8 *p;
    Tgt *t;
    s32 i;
    s32 n;
    s32 c;
    s32 six;

    v = m->pvars;
    if (v->x1C != 0) {
        *v->x1C = 1;
    }
    t = v->target;
    if (t == 0 || t->x20 == 0xFE || t->x20 == 0xFD || t->xBC != v->target_class_id) {
        *v->x1C = 0;
        v->frames_left = 0;
        func_00474368(m, 4, -1);
    } else {
        moby_joint_world_position_pal(t, 0, m->x10);
    }
    switch (m->state) {
    case 0:
        m->state = 3;
        v->frames_left = 0x64;
        sound_play_class_on_moby_pal(0x2E, 0x100, m, 0x23F7);
        break;
    case 3:
        if ((v->frames_left & 7) == 0) {
            area_fx_spiral_add(m);
        }
        timer_tick_pal(&v->frames_left);
        six = 6;
        area_fx_held_sparks_spawn(m);
        moby_joint_world_position_pal(v->target, 0, pos);
        for (i = 1; i >= 0; i--) {
            n = (rand_int_pal(10, 0x14) * 5 + 2) / six;
            c = rand_int_pal(-1, -3);
            p = func_L00_0061AB40(pos, &D_00222C50, n, 0x72E3EC, c, 0x30, 0, 0, 31500.002f, 157500.0f, -0.00040000002f);
            if (p != 0) {
                p[2] = particle_texture_table.x1A0[rand_int_pal(0, 3)];
            }
        }
        if (v->frames_left < 0x22) {
            m->state = 4;
        }
        break;
    case 4:
        if (timer_tick_pal(&v->frames_left) != 0 && v->x0 == 0) {
            if (v->x8 != 0) {
                moby_delete_pal(v->x8);
            }
            if (v->xC != 0) {
                moby_delete_pal(v->xC);
            }
            if (v->x10 != -1) {
                point_light_remove(v->x10);
            }
            *v->x1C = 0;
            moby_delete_pal(m);
            return;
        }
        break;
    }
    math_cos((1.0f - (f32)v->frames_left / 100.0f) * 6.2831855f - 3.1415927f);
    area_fx_orbit_sparks_update(m);
    area_fx_pushed_sparks_update(m);
    callback_list_append_pal(&draw_callbacks, screen_white_fade_draw, m);
}
