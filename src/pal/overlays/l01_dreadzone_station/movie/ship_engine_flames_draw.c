/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    vu0_q row[4];
} Matrix;

typedef struct {
    u8 pad0[0x70];
    s32 state;
    u8 pad74[0x1000];
} ScriptedScene;

extern s32 game_frame_count;
f32 scene_ship_thrust = 0.0f;
extern s32 draw_camera;
extern ScriptedScene scripted_scene;

extern s32 color_mix_pal(s32, s32, f32);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern f32 lerp_float_pal(f32, f32, f32);
extern void tube_draw(s32 *, vu0_q *, s32, s32, s32, s32, f32);
extern Matrix scene_screen_get_joint_matrix(Moby *, s32);

/* Gets the place of a ship. */
static __inline__ void get_place(Matrix *out, Moby *moby) {
    *out = scene_screen_get_joint_matrix(moby, 0);
}

/* A colour with its opacity scaled. */
static __inline__ s32 faded(s32 color, f32 scale) {
    s32 rest = color & 0xFFFFFF;
    s32 alpha = (s32)((f32)((u32)(color & 0xFF000000) >> 24) * scale);

    return rest | (alpha << 24);
}

/* Draws the flames of a ship's two engines, growing with the thrust. */
void ship_engine_flames_draw(Moby *moby) {
    vu0_q nozzle[4];
    vu0_q layer[4];
    Matrix ship;
    f32 scroll, thrust, side_scale, length_scale, alpha_scale, age, side, length;
    s32 i, color;

    get_place(&ship, moby);
    scroll = (f32)(game_frame_count % 5) / 5.0f;
    thrust = scene_ship_thrust;
    thrust *= thrust;
    side_scale = lerp_float_pal(2.0f, 1.0f, thrust);
    length_scale = lerp_float_pal(0.1f, 1.0f, thrust);
    alpha_scale = lerp_float_pal(0.0f, 1.0f, thrust);
    nozzle[0] = ship.row[0];
    nozzle[1] = ship.row[1];
    nozzle[2] = ship.row[2];
    nozzle[3] = ship.row[3];
    nozzle[0] = vu0_scale_xyz(nozzle[0], vu0_const_x(0x3F800000));
    if (scripted_scene.state == 10) {
        moby_joint_world_position_pal(moby, 4, &nozzle[3]);
    } else {
        vu0_q place[1], xy, zw;

        xy = vu0_pair_const_q(0xBFA66666, 0x3FB5C28F);
        zw = vu0_pair_const_q(0x3F59999A, 0x3F800000);
        place[0] = vu0_turn4(vu0_join(xy, zw), ship.row);
        nozzle[3] = place[0];
        nozzle[3] = vu0_add_xyz(nozzle[3], vu0_scale_xyz(nozzle[1], vu0_const_x(0)));
    }
    for (i = 0; i < 4; i++) {
        age = (f32)((game_frame_count + i * 2) % 8) / 8.0f;
        age *= age;
        side = (age * -0.3f + 0.4f) * side_scale;
        length = age * 3.5f * length_scale + 0.5f;
        color = color_mix_pal(0x80406080, 0xD0204080, age);
        color = faded(color, alpha_scale);
        {
            vu0_q along = vu0_scale_xyz(nozzle[0], vu0_float_x(length));
            vu0_q wide = vu0_float_x(side);
            vu0_q a = vu0_scale_xyz(nozzle[2], wide);
            vu0_q b = vu0_scale_xyz(nozzle[1], wide);
            vu0_q end = vu0_sub_xyz(nozzle[3], along);

            layer[0] = a;
            layer[1] = b;
            layer[3] = end;
            layer[2] = along;
        }
        tube_draw(&draw_camera, layer, 21, color, 5, 1, scroll + age);
    }
    if (scripted_scene.state == 10) {
        moby_joint_world_position_pal(moby, 5, &nozzle[3]);
    } else {
        vu0_q place[1], xy, zw;

        xy = vu0_pair_const_q(0xBFA66666, 0xBFB5C28F);
        zw = vu0_pair_const_q(0x3F59999A, 0x3F800000);
        place[0] = vu0_turn4(vu0_join(xy, zw), ship.row);
        nozzle[3] = place[0];
        nozzle[3] = vu0_add_xyz(nozzle[3], vu0_scale_xyz(nozzle[1], vu0_const_x(0)));
    }
    for (i = 0; i < 4; i++) {
        age = (f32)((game_frame_count + i * 2) % 8) / 8.0f;
        age *= age;
        side = (age * -0.3f + 0.4f) * side_scale;
        length = age * 3.5f * length_scale + 0.5f;
        color = color_mix_pal(0x80406080, 0xD0204080, age);
        color = faded(color, alpha_scale);
        {
            vu0_q along = vu0_scale_xyz(nozzle[0], vu0_float_x(length));
            vu0_q wide = vu0_float_x(side);
            vu0_q a = vu0_scale_xyz(nozzle[2], wide);
            vu0_q b = vu0_scale_xyz(nozzle[1], wide);
            vu0_q end = vu0_sub_xyz(nozzle[3], along);

            layer[0] = a;
            layer[1] = b;
            layer[3] = end;
            layer[2] = along;
        }
        tube_draw(&draw_camera, layer, 21, color, 5, 1, scroll + age);
    }
}
