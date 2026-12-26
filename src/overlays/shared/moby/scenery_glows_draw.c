/* cflags: @divpad -mvu0-use-vf0-vf12 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s32 list;
    u8 pad04[0x2C];
    s32 color;
    s32 colorFar;
    s32 squared;
    f32 minimum;
    f32 nx, ny, nz;
    f32 radius;
    f32 x, y, z;
    f32 fade;
    f32 clip;
    u8 pad64[8];
    s32 allSides;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    vu0_q q;
} Vector;

extern u16 **tie_group_members;
extern vu0_q (*level_tie_matrices)[4];
extern vu0_q *level_tie_bounds;
extern vu0_q camera_position;
extern s32 view_classify_sphere(vu0_q *, f32);
extern void glow_list_add(vu0_q *, s32 *, vu0_q *, s32 *, s32 *);
extern s32 ui_player_set_mode_level(s32, s32, f32);
extern void glow_quads_draw(s32, vu0_q *, s32 *, f32, f32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* A vector scaled to length 1. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r = v;

    vu0_normalize_sum(&r, vu0_sum_ones(vu0_mul(r, r)));
    return r;
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_ones(vu0_mul(a, b));

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Moves a point. */
static __inline__ void advance(vu0_q *p, vu0_q by) {
    *p = vu0_add_xyz(*p, by);
}

typedef struct {
    s32 n;
} Counter;

/* Draws a glow at every scenery piece of a list that is in view, brighter the more its front faces the camera. */
void scenery_glows_draw(Moby *moby) {
    vu0_q positions[70];
    s32 colors[70];
    Vector sphere;
    Vector position;
    Counter count;
    vu0_q toCamera;
    vu0_q front;
    s32 color;
    s32 i;
    Vars *vars;
    u16 *entry;

    /* The 70 positions are set up one by one, with nothing to do for each. */
    for (i = 69; i != -1; i--) {
    }
    vars = moby->vars;
    count.n = 0;
    entry = tie_group_members[vars->list];
    while (entry && ((s16)entry[-1] >= 0 || entry == tie_group_members[vars->list])) {
        s32 index = *entry & 0x7FFF;
        vu0_q *matrix = level_tie_matrices[index];

        if (!matrix) break;
        sphere.q = *(vu0_q *)((u8 *)level_tie_bounds + (index << 5));
        sphere.q = vu0_set_w(sphere.q, vu0_w_float(vu0_read_w(sphere.q) + vars->radius));
        if (view_classify_sphere(&sphere.q, vars->clip) >= 0) {
            position.q = matrix[3];
            advance(&position.q, vu0_turn(join(vu0_load_pair(vars->x, vars->y), vu0_load_pair(vars->z, 0)), matrix));
            if (vars->allSides) {
                glow_list_add(&position.q, &vars->color, positions, colors, &count.n);
            } else {
                f32 facing;

                toCamera = unit(vu0_sub_xyz(camera_position, position.q));
                front = join(vu0_load_pair(vars->nx, vars->ny), vu0_load_pair(vars->nz, 0));
                front = vu0_turn_self(front, matrix);
                front = unit(front);
                facing = dot(toCamera, front);
                if (vars->minimum < facing) {
                    facing = facing * 0.5f + 0.5f;
                    if (vars->squared) facing *= facing;
                    color = ui_player_set_mode_level(vars->colorFar, vars->color, facing);
                    glow_list_add(&position.q, &color, positions, colors, &count.n);
                }
            }
        }
        entry++;
    }
    glow_quads_draw(count.n, positions, colors, vars->radius, vars->fade);
}
