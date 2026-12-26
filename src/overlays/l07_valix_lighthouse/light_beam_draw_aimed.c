/* cflags: @divpad -mvu0-use-vf0-vf14 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_07.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x8];
    s32 index;
    u8 pad0C[0x14 - 0xC];
    f32 phase;
    f32 angle;
    u8 pad1C[0x20 - 0x1C];
    vu0_q point;
    f32 stretch;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q rows[3];
    u8 padF0[0x100 - 0xF0];
} Moby;

extern Moby *moby_array;
extern vu0_q *quad_corners;
extern u32 *quad_colors;
extern f32 (*quad_uvs)[2];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern void matrix_make_rotation_z(vu0_q *, f32);

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ vu0_q half_width(void) {
    return vu0_const_x(0x40B00000);
}

static __inline__ vu0_q load(vu0_q *v) {
    return *v;
}

/* The point a third of the way between two corners; step keeps the way itself. */
static __inline__ void set_third(vu0_q *third, vu0_q *step, vu0_q from, vu0_q to) {
    *step = to;
    *step = vu0_sub_xyz(*step, from);
    *third = vu0_add_xyz(vu0_scale_xyz(*step, vu0_const_x(0x3EA8F5C3)), from);
}

static __inline__ void set_two_thirds(vu0_q *two_thirds, vu0_q *step, vu0_q from) {
    *two_thirds = vu0_add_xyz(vu0_scale_xyz(*step, vu0_const_x(0x3F2B851F)), from);
}

static __inline__ void set_color(s32 i) {
    u32 *colors = quad_colors;

    colors[i] = vu0_const_word(0xFF030303);
}

static __inline__ void set_uv(s32 i, f32 u, f32 v) {
    quad_uvs[i][0] = u;
    quad_uvs[i][1] = v;
}

/* Draws a lamp's light as three strips from the four corners of its source to a square around
   the point it is turned to, reaching out while the phase goes from 3 to 4. */
void light_beam_draw_aimed(Moby *moby) {
    vu0_q corner[4];
    vu0_q rows[3];
    Vars *vars = moby->vars;
    Moby *base = moby_array + vars->index;
    vu0_q near_z, low_z, none;
    vu0_q centre, target, up, side, far;
    s32 i, j, n;

    for (n = 3; n != -1; n--) {
    }
    near_z = vu0_z_const(0x41C80000);
    low_z = vu0_z_const(0x41100000);
    corner[0] = join(vu0_xy_const(0xC1B80000, 0x40800000), near_z);
    corner[1] = join(vu0_xy_const(0x41B80000, 0x40800000), near_z);
    corner[2] = join(vu0_xy_const(0x41B80000, 0x41000000), low_z);
    corner[3] = join(vu0_xy_const(0xC1B80000, 0x41000000), low_z);
    corner[0] = vu0_turn_xyz(corner[0], base->rows);
    corner[0] = vu0_add_xyz(corner[0], base->position);
    corner[1] = vu0_turn_xyz(corner[1], base->rows);
    corner[1] = vu0_add_xyz(corner[1], base->position);
    corner[2] = vu0_turn_xyz(corner[2], base->rows);
    corner[2] = vu0_add_xyz(corner[2], base->position);
    corner[3] = vu0_turn_xyz(corner[3], base->rows);
    corner[3] = vu0_add_xyz(corner[3], base->position);
    centre = vu0_add_xyz(corner[0], corner[1]);
    centre = vu0_add_xyz(centre, corner[2]);
    centre = vu0_add_xyz(centre, corner[3]);
    centre = vu0_scale_xyz(centre, vu0_const_x(0x3E800000));
    matrix_make_rotation_z(rows, -0.34906584f - vars->angle);
    none = vu0_xy_const(0, 0);
    far = vu0_add_xyz(vars->point, vu0_scale_xyz(join(none, vu0_z_const(0xC18D999A)), vu0_const_x(0x3F000000)));
    far = vu0_sub_xyz(far, base->position);
    far = vu0_turn_xyz(far, rows);
    far = vu0_add_xyz(far, base->position);
    target = load(&far);
    up = join(none, vu0_z_const(0x41180000));
    side = vu0_cross_xyz(up, vu0_sub_xyz(target, centre), up);
    vu0_normalize(&side);
    if (vars->phase < 3.0f) {
        return;
    }
    if (vars->phase < 4.0f) {
        far = vu0_sub_xyz(target, centre);
        far = vu0_scale_xyz(far, vu0_float_x(vars->phase - 3.0f));
        far = vu0_scale_xyz(far, vu0_float_x(vars->stretch + 1.0f));
        far = vu0_add_xyz(far, centre);
    } else {
        far = vu0_sub_xyz(target, centre);
        far = vu0_scale_xyz(far, vu0_float_x(vars->stretch + 1.0f));
        far = vu0_add_xyz(far, centre);
    }
    {
        vu0_q end[4];
        vu0_q third[4];
        vu0_q two_thirds[4];
        s32 k;
        vu0_q step0, step1, step2, step3;

        for (k = 3; k != -1; k--) {
        }
        end[0] = vu0_add_xyz(vu0_sub_xyz(far, vu0_scale_here(side, half_width())), up);
        end[1] = vu0_add_xyz(vu0_add_xyz(far, vu0_scale_here(side, half_width())), up);
        end[2] = vu0_sub_xyz(vu0_add_xyz(far, vu0_scale_here(side, half_width())), up);
        end[3] = vu0_sub_xyz(vu0_sub_xyz(far, vu0_scale_here(side, half_width())), up);
        for (k = 3; k != -1; k--) {
        }
        for (k = 3; k != -1; k--) {
        }
        for (k = 0; k < 4; k++) {
            set_third(&third[0], &step0, corner[0], end[0]);
            set_third(&third[1], &step1, corner[1], end[1]);
            set_third(&third[2], &step2, corner[2], end[2]);
            set_third(&third[3], &step3, corner[3], end[3]);
            set_two_thirds(&two_thirds[0], &step0, corner[0]);
            set_two_thirds(&two_thirds[1], &step1, corner[1]);
            set_two_thirds(&two_thirds[2], &step2, corner[2]);
            set_two_thirds(&two_thirds[3], &step3, corner[3]);
        }
        if (vars->phase < 3.0f) {
            return;
        }
        gs_set_blend_mode(&quad_corners, 1, 1, 1);
        gs_set_texture(&quad_corners, 0x16);
        /* FAKEMATCH: the loop note keeps the set-up of the last loop behind these stores (sched1 lifts it among them). */
        do {
            set_color(0);
            set_color(1);
            set_color(2);
            set_color(3);
            set_color(4);
            set_color(5);
            set_color(6);
            set_color(7);
            set_uv(0, 0.0f, 0.0f);
            set_uv(1, 0.0f, 1.0f);
            set_uv(2, 0.33f, 0.0f);
            set_uv(3, 0.33f, 1.0f);
            set_uv(4, 0.66f, 0.0f);
            set_uv(5, 0.66f, 1.0f);
            set_uv(6, 1.0f, 0.0f);
            set_uv(7, 1.0f, 1.0f);
        } while (0);
        for (i = 0, j = 1; i < 3; i++) {
            quad_corners[0] = *(end + i);
            quad_corners[1] = *(end + j);
            quad_corners[2] = *(two_thirds + i);
            quad_corners[3] = *(two_thirds + j);
            quad_corners[4] = *(third + i);
            quad_corners[5] = *(third + j);
            quad_corners[6] = *(corner + i);
            quad_corners[7] = *(corner + j);
            draw_buffers_submit(&quad_corners, 8, 1, 1);
        }
    }
}
