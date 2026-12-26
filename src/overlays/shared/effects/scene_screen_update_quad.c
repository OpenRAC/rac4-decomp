/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    vu0_q corners[4];
    vu0_q position;
    vu0_q color;
    s16 start;
    s16 end;
    s16 fade_in;
    s16 fade_out;
    s32 parts[4];
} Quad;

typedef struct {
    s32 start;
    s32 end;
    u8 pad08[0x14 - 8];
    s32 transparent;
} Picture;

typedef struct {
    vu0_q position;
    vu0_q color;
    vu0_q *corners;
    f32 f24;
    f32 f28;
    s32 f2C;
    u8 pad30[8];
    f32 fade;
    void *parts[4];
} SceneScreenState;

typedef struct {
    u8 pad000[0x74];
    s32 time;
    u8 pad078[0x98 - 0x78];
    SceneScreenState *effect;
    u8 pad09C[0x1F0 - 0x9C];
    void *mobys[1];
} Scene;

typedef struct {
    u8 pad00[0x11];
    u8 f11;
    u8 pad12[2];
    f32 f14;
} DrawState;

extern void callback_list_append(void *, void (*)(void), s32);
extern void scene_screen_set_picture(vu0_q *, Picture *, s32);
extern void scene_screen_set_noise(vu0_q *, s32);
extern void scene_screen_draw(void);
extern void scene_screen_draw_noise(void);
extern vu0_q scene_screen_default_corner_vectors[4];
s32 scene_screen_drawn_time = -1;
vu0_q *scene_screen_default_corners = scene_screen_default_corner_vectors;
extern s16 D_001DFC4A[];
extern u8 early_draw_callbacks;
extern u8 late_draw_callbacks;
extern DrawState D_0022C690[];
extern Scene scripted_scene[];
extern SceneScreenState scene_screen[];

static __inline__ f32 lower(f32 a, f32 b) {
    return a > b ? b : a;
}

static __inline__ f32 higher(f32 a, f32 b) {
    return a < b ? b : a;
}

/* Sets up the screen effect of a scene for this frame from four given corners, while the scene is inside the time of
 * the screen: opens and closes the quad by pulling its corners together, and asks for the picture and the noise to be
 * drawn. Also points the scene at the effect and its four extra mobys, or clears that pointer. */
void scene_screen_update_quad(Quad *quad, Picture *picture, s32 noise, s32 show_noise) {
    s32 active = 1;
    s32 i;

    if (scripted_scene[0].time >= quad->start && scripted_scene[0].time <= quad->end) {
        f32 x = 1.0f;
        f32 y = 1.0f;
        f32 width, height;
        f32 square_a, square_b, square_c, square_d;
        vu0_q sum_a, sum_b, sum_c, sum_d;
        vu0_q saved[1];
        s32 acc;
        vu0_q left, right, top, bottom;

        if (scripted_scene[0].time < quad->start + quad->fade_in) {
            f32 fade;
            f32 limit = 0.4f;

            scene_screen[0].fade = fade = higher(lower((f32)(scripted_scene[0].time - quad->start) / (f32)quad->fade_in, 1.0f), 0.001f);
            if (fade < limit) {
                fade = 1.0f - fade / limit;
                fade = 1.0f - fade * fade * fade * fade;
                x = fade;
                y = fade;
            }
        } else if (quad->end - quad->fade_out < scripted_scene[0].time) {
            f32 fade, part;

            scene_screen[0].fade = fade = higher(lower((f32)(quad->end - quad->fade_out - scripted_scene[0].time) / (f32)quad->fade_out, -0.001f), -1.0f);
            x = fade * fade * fade + 1.0f;
            part = fade + 1.0f;
            y = part * part;
        } else {
            scene_screen[0].fade = 0.0f;
        }
        left = quad->corners[0];
        left = vu0_sub_xyz(left, quad->corners[2]);
        right = quad->corners[1];
        right = vu0_sub_xyz(right, quad->corners[3]);
        top = quad->corners[0];
        top = vu0_sub_xyz(top, quad->corners[1]);
        bottom = quad->corners[2];
        bottom = vu0_sub_xyz(bottom, quad->corners[3]);
        saved[0] = sum_a = vu0_sum_acc(vu0_square(left), vu0_ones(), acc);
        square_a = vu0_read_x(sum_a);
        saved[0] = sum_b = vu0_sum_acc(vu0_square(right), vu0_ones(), acc);
        square_b = vu0_read_x(sum_b);
        saved[0] = sum_c = vu0_sum_acc(vu0_square(top), vu0_ones(), acc);
        square_c = vu0_read_x(sum_c);
        saved[0] = sum_d = vu0_sum_acc(vu0_square(bottom), vu0_ones(), acc);
        square_d = vu0_read_x(sum_d);
        width = sqrt_asm(square_a + square_b);
        height = sqrt_asm(square_c + square_d);
        if (scene_screen[0].corners == 0) {
            scene_screen[0].corners = scene_screen_default_corners;
        }
        if (height < width) {
            scene_screen[0].f24 = 1.0f;
            scene_screen[0].f28 = height / width;
        } else {
            scene_screen[0].f28 = 1.0f;
            scene_screen[0].f24 = width / height;
        }
        scene_screen[0].position = quad->position;
        scene_screen[0].color = quad->color;
        for (i = 0; i < 4; i++) {
            scene_screen[0].corners[i] = quad->corners[i];
        }
        if (scene_screen[0].fade != 0.0f) {
            vu0_q across, down, shift_right, shift_top, shift_left, shift_bottom;

            x = (1.0f - x) * 0.5f;
            y = (1.0f - y) * 0.5f;
            across = vu0_float_x(x);
            down = vu0_float_x(y);
            shift_right = vu0_scale_xyz(right, across);
            shift_top = vu0_scale_xyz(top, down);
            shift_left = vu0_scale_xyz(left, across);
            shift_bottom = vu0_scale_xyz(bottom, down);
            scene_screen[0].corners[0] = vu0_sub_xyz(scene_screen[0].corners[0], shift_right);
            scene_screen[0].corners[0] = vu0_sub_xyz(scene_screen[0].corners[0], shift_top);
            scene_screen[0].corners[1] = vu0_sub_xyz(scene_screen[0].corners[1], shift_left);
            scene_screen[0].corners[1] = vu0_add_xyz(scene_screen[0].corners[1], shift_top);
            scene_screen[0].corners[2] = vu0_add_xyz(scene_screen[0].corners[2], shift_right);
            scene_screen[0].corners[2] = vu0_sub_xyz(scene_screen[0].corners[2], shift_bottom);
            scene_screen[0].corners[3] = vu0_add_xyz(scene_screen[0].corners[3], shift_left);
            scene_screen[0].corners[3] = vu0_add_xyz(scene_screen[0].corners[3], shift_bottom);
        }
        if (picture != 0 && picture->start <= scripted_scene[0].time && scripted_scene[0].time <= picture->end) {
            scene_screen_set_picture(scene_screen[0].corners, picture, 1);
            if (scene_screen_drawn_time != scripted_scene[0].time) {
                scene_screen_drawn_time = scripted_scene[0].time;
                if (D_001DFC4A[0] != 0) {
                    callback_list_append(&late_draw_callbacks, scene_screen_draw, 0);
                } else {
                    callback_list_append(&early_draw_callbacks, scene_screen_draw, 0);
                }
            }
            if (picture->transparent == 0) {
                active = 0;
            }
        }
        if (noise != 0 && show_noise != 0) {
            scene_screen_set_noise(scene_screen[0].corners, noise);
            if (D_001DFC4A[0] != 0) {
                callback_list_append(&late_draw_callbacks, scene_screen_draw_noise, 0);
            } else {
                callback_list_append(&early_draw_callbacks, scene_screen_draw_noise, 0);
            }
            if (D_0022C690[0].f11 != 0) {
                active = 0;
            }
        }
    } else {
        active = 0;
    }
    if (active != 0 && quad->parts[0] >= 0) {
        scripted_scene[0].effect = scene_screen;
        for (i = 0; i < 4; i++) {
            if (quad->parts[i] >= 0) {
                scripted_scene[0].effect->parts[i] = scripted_scene[0].mobys[quad->parts[i]];
            } else {
                scripted_scene[0].effect->parts[i] = 0;
            }
        }
    } else {
        scripted_scene[0].effect = 0;
    }
}
