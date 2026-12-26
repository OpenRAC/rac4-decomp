/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x30];
    vu0_q position;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0xC];
    s16 kind;
} Moby;

f32 shield_arc_max_alpha = 0;
s32 shield_arc_color = 0;
s32 shield_arc_color_class_1192 = 0;
extern s16 shield_arc_frames_left[] __attribute__((section(".sdata")));
extern s16 shield_arc_alphas[] __attribute__((section(".sdata")));
extern s16 shield_arc_lifetimes[] __attribute__((section(".sdata")));
extern f32 shield_arc_alpha_scale;
extern vu0_q shield_arc_points[][10];
extern void ribbon_draw_through_points(vu0_q *, s32, s32, s32, f32, f32, f32, s32, s32, s32);

/* *out = *in. */
static __inline__ void vec_copy(vu0_q *out, vu0_q *in) {
    *out = *in;
}

/* Moves the shield's five arcs of ten points with its position, fades each with the time it has left, and draws
 * those that are still on. */
void shield_arcs_draw(Moby *moby) {
    vu0_q position;
    vu0_q steps[10];
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 alpha;
    s32 color;

    position = moby->vars->position;
    for (i = 0; i < 5; i++) {
        if (shield_arc_frames_left[i] != 0) {
            /* The original declared the steps here as an array of vectors with an empty constructor. */
            for (n = 9; n != -1; n--) {
            }
            for (j = 1; j < 10; j++) {
                vu0_q *from = &shield_arc_points[i][j - 1];
                vu0_q start = *from;
                steps[j] = vu0_sub_xyz(shield_arc_points[i][j], start);
            }
            vec_copy(&shield_arc_points[i][0], &position);
            shield_arc_points[i][0] = vu0_set_w(shield_arc_points[i][0], vu0_w_bits(0x3D23D70A));
            for (j = 1; j < 10; j++) {
                shield_arc_points[i][j] = vu0_add_xyz(shield_arc_points[i][j - 1], steps[j]);
                shield_arc_points[i][j] = vu0_set_w(shield_arc_points[i][j], vu0_w_bits(0x3D23D70A));
            }
            if (shield_arc_frames_left[i] > 0) {
                shield_arc_alphas[i] = shield_arc_max_alpha * ((f32)shield_arc_frames_left[i] / (f32)shield_arc_lifetimes[i]);
            } else {
                shield_arc_alphas[i] = 0;
            }
        }
    }
    for (k = 0; k < 5; k++) {
        if (shield_arc_frames_left[k] != 0) {
            alpha = shield_arc_alphas[k];
            alpha = (s32)((f32)alpha * shield_arc_alpha_scale) << 24;
            color = shield_arc_color;
            if (moby->kind == 0x1192) {
                color = shield_arc_color_class_1192;
            }
            ribbon_draw_through_points(shield_arc_points[k], 0x17, 0xE, 0xA, 0.0f, 4.0f, 0.0f, alpha | 0x7F7F7F, alpha | color, 1);
        }
    }
}
