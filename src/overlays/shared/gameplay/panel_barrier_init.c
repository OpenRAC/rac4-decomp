/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x24];
    f32 size;
} Class;

typedef struct {
    s32 cuboid;
    struct Moby *child;
    f32 longest;
    f32 fC;
    s16 f10;
    u8 f12;
} PanelBarrierVars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Class *class_data;
    u8 pad28[8];
    u8 alpha;
    u8 f31;
    s16 f32;
    u16 flags;
    u8 pad36[0x3A];
    f32 scale;
    u8 pad74[0x38];
    PanelBarrierVars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

typedef struct {
    vu0_q rows[3];
    vu0_q position;
    u8 pad40[0x40];
} Cuboid;

extern Cuboid *level_cuboids[1];
extern Moby *moby_spawn(s32, s32);
extern void moby_update_bounds(Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern void matrix_normalize_rows_shared(vu0_q *);

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Makes the flat panel of a moby and fits it to a cuboid of the level. */
void panel_barrier_init(Moby *moby) {
    PanelBarrierVars *vars = moby->vars;
    Moby *child;

    moby->flags |= 1;
    child = moby_spawn(0x24F3, 0);
    if (child != 0) {
        Cuboid *cuboid;
        f32 height, width;

        child->f31 = 0;
        child->f32 = 0;
        child->flags |= 0x107;
        child->alpha = 0;
        cuboid = &level_cuboids[0][vars->cuboid];
        child->position = cuboid->position;
        child->basis[0] = cuboid->rows[0];
        child->basis[1] = cuboid->rows[1];
        child->basis[2] = cuboid->rows[2];
        matrix_normalize_rows_shared(child->basis);
        height = length(cuboid->rows[2]);
        width = length(cuboid->rows[1]);
        if (height < width) {
            vars->longest = width;
            child->scale = child->class_data->size * width * 2.0f;
            child->basis[2] = vu0_scale_xyz(child->basis[2], vu0_float_x(height / width));
            child->basis[0] = vu0_scale_xyz(child->basis[0], vu0_float_x(0.15f / width));
        } else {
            vars->longest = height;
            child->scale = child->class_data->size * height * 2.0f;
            child->basis[1] = vu0_scale_xyz(child->basis[1], vu0_float_x(width / height));
            child->basis[0] = vu0_scale_xyz(child->basis[0], vu0_float_x(0.15f / height));
        }
        moby_update_bounds(child);
    }
    vars->child = child;
    vars->f10 = -1;
    vars->fC = 1.0f;
    vars->f12 = 1;
    moby_set_state(moby, 1, -1);
}
