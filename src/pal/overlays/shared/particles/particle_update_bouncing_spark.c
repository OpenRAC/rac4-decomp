/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q velocity;
    f32 red;
    f32 green;
    f32 blue;
    f32 alpha;
} Vars;

typedef struct {
    u8 type;
    u8 blend;
    u8 texture;
    u8 render;
    u32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern struct { s32 v; } D_0021EEA8;
extern vu0_q coll_hit_point[];
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 timer_tick_short(s16 *);
extern u32 color_from_floats(f32, f32, f32, f32);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern void particle_free(Particle *);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);
extern s32 vector_any_component_below(vu0_q, f32);

/* Flies, falls and bounces to a stop as a spark while its colour fades; a spark stored with negative colours
 * fades green slowly and red quickly, the others the reverse. */
void particle_update_bouncing_spark(Particle *p) {
    Vars *vars;
    vu0_q next;
    f32 red;
    f32 green;
    f32 blue;
    s32 swapped;

    if (p != 0) {
        vars = &p->vars;
        red = vars->red;
        green = vars->green;
        blue = vars->blue;
        swapped = 0;
        if (red < 0.0f || green < 0.0f || blue < 0.0f) {
            red = -red;
            swapped = 1;
            green = -green;
            blue = -blue;
        }
        platform_carry_point(&p->position, &p->position, 0);
        p->position = vu0_sub_z(p->position, vu0_float_x(vu0_lane_w(vars->velocity)));
        vars->alpha += 0.0f;
        p->size += -120.00001f;
        next = vu0_add_xyz(p->position, vars->velocity);
        if (vu0_moved(vars->velocity, vu0_zero_r(), vu0_const_x(0))) {
            if (coll_test_line(&p->position, &next, 6, 0, 0)) {
                p->position = coll_hit_point[0];
                qzero(&vars->velocity);
                p->size += p->size;
            } else {
                p->position = next;
                if (D_0021EEA8.v) {
                    vu0_q up = gravity_get_direction(p->position, 0);
                    vu0_q step;
                    f32 fall = vec_w(vars->velocity);

                    step = up;
                    if (fall != 0.0f) {
                        step = vu0_scale_xyz(step, vu0_float_x(-fall));
                        vars->velocity = vu0_add_xyz(vars->velocity, step);
                    } else {
                        step = vu0_scale_xyz(up, vu0_const_x(0x3C14A2BA));
                        vars->velocity = vu0_add_xyz(vars->velocity, step);
                    }
                } else {
                    f32 fall = vec_w(vars->velocity);

                    if (fall != 0.0f) {
                        vars->velocity = vu0_add_z(vars->velocity, vu0_float_x(fall));
                    } else {
                        vars->velocity = vu0_add_z(vars->velocity, vu0_const_x(0xBC14A2BA));
                    }
                }
            }
        }
        if (vars->alpha <= 0.0f || timer_tick_short(&p->life) || p->size < 0.0f || vector_any_component_below(next, 0.01f)) {
            particle_free(p);
            return;
        }
        if (!swapped) {
            red += -0.012f;
            if (red < 0.0f) {
                red = 0.0f;
            }
            green += -0.036012f;
            if (green < 0.0f) {
                green = 0.0f;
            }
        } else {
            green += -0.012f;
            if (green < 0.0f) {
                green = 0.0f;
            }
            red += -0.036012f;
            if (red < 0.0f) {
                red = 0.0f;
            }
        }
        blue += -0.060000002f;
        if (blue < 0.0f) {
            blue = 0.0f;
        }
        vars->alpha += 0.0f;
        if (vars->alpha < 0.0f) {
            vars->alpha = 0.0f;
        }
        p->color = color_from_floats(red, green, blue, vars->alpha);
        if (swapped > 0) {
            vars->red = -red;
            vars->green = -green;
            vars->blue = -blue;
        } else {
            vars->red = red;
            vars->green = green;
            vars->blue = blue;
        }
        p->angle--;
    }
}
