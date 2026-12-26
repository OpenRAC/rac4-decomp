/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad000[0x5A0];
    u8 sparks[6][0x80];
    f32 scale;
    f32 phase;
    s32 charge;
} Vars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0x8B];
    Vars *vars;
} Moby;

extern u8 draw_callbacks[4];
u32 drone_beam_flash_color = 0xff2040ff;

extern s32 rand_below_pal(s32);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern void moby_joint_world_matrix_pal(Moby *, s32, vu0_q *);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern void particle_spawn_flat_ring(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);
extern void drone_draw_pulsing_glow(Moby *);
extern void func_L01_004CA370(Moby *, void *, vu0_q, vu0_q, vu0_q, f32, f32);

/* A point moved half way along a vector. */
static __inline__ vu0_q half_ahead(vu0_q point, vu0_q way) {
    return vu0_add_xyz(point, vu0_scale_xyz(way, vu0_const_x(0x3F000000)));
}

/* Draws a glow that charges up in one state and dies down in the others: six jets from the object's two ends while it has a charge, else two sparks. */
void drone_draw_charge_glow(Moby *moby, f32 scale) {
    Vars *vars = moby->vars;
    vu0_q m[4];
    vu0_q point, spot;

    if (moby->state == 9) {
        if (vars->charge < 12) {
            vars->charge++;
        }
    } else if (vars->charge > 0) {
        vars->charge--;
    }
    if (vars->charge != 0) {
        vu0_q back, center, front, middle;
        f32 length = scale * 9.0f + -6.0f;
        f32 level = vars->charge / 12.0f;

        moby_joint_world_matrix_pal(moby, 1, m);
        back = m[0];
        back = vu0_neg_xyz(back);
        center = m[3];
        center = half_ahead(center, back);
        moby_joint_world_position_pal(moby, 3, &point);
        func_L01_004CA370(moby, vars->sparks[0], point, center, back, length, level);
        moby_joint_world_position_pal(moby, 4, &point);
        func_L01_004CA370(moby, vars->sparks[1], point, center, back, length, level);
        moby_joint_world_position_pal(moby, 5, &point);
        func_L01_004CA370(moby, vars->sparks[2], point, center, back, length, level);
        moby_joint_world_matrix_pal(moby, 0, m);
        front = m[0];
        middle = m[3];
        middle = half_ahead(middle, front);
        moby_joint_world_position_pal(moby, 6, &point);
        func_L01_004CA370(moby, vars->sparks[3], point, middle, front, length, level);
        moby_joint_world_position_pal(moby, 7, &point);
        func_L01_004CA370(moby, vars->sparks[4], point, middle, front, length, level);
        moby_joint_world_position_pal(moby, 8, &point);
        func_L01_004CA370(moby, vars->sparks[5], point, middle, front, length, level);
        vars->scale = scale;
    } else {
        moby_joint_world_position_pal(moby, 1, &spot);
        particle_spawn_flat_ring(&spot, 2, scale, scale, drone_beam_flash_color, 0, rand_below_pal(5), 0, 0.0f, 0);
        moby_joint_world_position_pal(moby, 0, &spot);
        particle_spawn_flat_ring(&spot, 2, scale, scale, drone_beam_flash_color, 0, rand_below_pal(5), 0, 0.0f, 0);
        vars->scale = scale;
    }
    callback_list_append_pal(&draw_callbacks, drone_draw_pulsing_glow, moby);
}
