/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0xD0];
    vu0_q fD0;
} Moby412630;

typedef struct {
    u8 pad0[0x20];
    s32 light_handle;
    s32 light_timer;
} MuzzleLightVars;

typedef struct {
    u8 pad0[0x5C0];
    vu0_q gun_forward;
    u8 pad5D0[0x2660 - 0x5D0];
    u8 f2660;
} ScopeHero;

typedef struct {
    vu0_q scale;
    vu0_q pos;
} Beam2676C0;

extern Beam2676C0 dynamic_lights[];
extern s32 timer_tick_pal(s32 *);
extern void point_light_remove(s32);
extern s32 point_light_add_dynamic_pal(void *, f32, u32, f32);
extern void moby_joint_world_position_pal(void *, s32, vu0_q *);

/* Keeps the beam at the end of an object's joint, pointing back or ahead, and shrinks it as its time runs out. */
void scoped_rifle_update_muzzle_light(u8 *moby, ScopeHero *hero) {
    MuzzleLightVars *data = *(MuzzleLightVars **)(moby + 0xAC);
    vu0_q joint;
    vu0_q offset;

    if (data->light_timer == 0) {
        return;
    }
    if (timer_tick_pal(&data->light_timer)) {
        if (data->light_handle >= 0) {
            point_light_remove(data->light_handle);
        }
        data->light_handle = -1;
        return;
    }
    if (data->light_handle == -1) {
        data->light_handle = point_light_add_dynamic_pal(moby + 0x10, 10.0f, 0xFF0000FF, 0.0f);
    }
    if (data->light_handle >= 0) {
        f32 t;

        moby_joint_world_position_pal(moby, 0, &joint);
        if (hero->f2660) {
            offset = vu0_resize_at(&((Moby412630 *)moby)->fD0, -1.5f);
        } else {
            offset = vu0_resize_at(&hero->gun_forward, 1.5f);
        }
        (&dynamic_lights[0].pos)[data->light_handle * 2] = vu0_add_xyz(joint, offset);
        (&dynamic_lights[0].pos)[data->light_handle * 2] = vu0_set_w((&dynamic_lights[0].pos)[data->light_handle * 2], vu0_w_bits(0x41200000));
        t = (f32)data->light_timer / 25.0f;
        {
            u64 zw = vu0_pair_const(0, 0);

            (&dynamic_lights[0].pos)[data->light_handle * 2 - 1] = vu0_set_xyz((&dynamic_lights[0].pos)[data->light_handle * 2 - 1], vu0_pack(vu0_pair_floats(t * 0.75f, t), zw));
        }
    }
}
