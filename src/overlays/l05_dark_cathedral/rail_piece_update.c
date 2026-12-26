/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    s32 count;
    s32 pad04[3];
    vu0_q points[1];
} Path;

typedef struct {
    vu0_q f00;
    Path *path;
    s32 pad14[3];
} RailPiece;

typedef struct {
    s32 from;
    s32 to;
    s32 track;
    s32 pad0C;
    u8 index;
    u8 pad11[3];
    f32 part;
    f32 length;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern f32 fast_asin(f32);
extern f32 math_atan2(f32, f32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern Path *level_paths_l05[];
extern RailPiece *D_002229F4;

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

static __inline__ vu0_q away(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

static __inline__ void set_w(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

/* Lays one piece of a rail between two points, or between two rails while it moves from one to the other. */
void rail_piece_update(Moby *moby) {
    Vars *vars = moby->vars;
    RailPiece *track;
    Path *from, *to;
    vu0_q a, b, step, start, end;
    f32 length, now;
    s32 i;

    if (vars == 0) {
        return;
    }
    track = &D_002229F4[vars->track];
    from = level_paths_l05[vars->from];
    to = level_paths_l05[vars->to];
    if (track->path == 0 || track->path->count < vars->index + 2 || from->count < vars->index + 2 || to->count < vars->index + 2) {
        return;
    }
    if (moby->state == 5) {
        a = *(from->points + vars->index);
        b = *(from->points + vars->index + 1);
        set_w(&track->f00, vu0_w_bits(0));
        length = length_xyz(vu0_sub_xyz(a, b));
    } else {
        s32 acc;
        vu0_q part = vu0_load_x(vars->part);

        a = vu0_lerp_acc(*(from->points + vars->index), *(to->points + vars->index), part, acc);
        b = vu0_lerp_acc(*(from->points + vars->index + 1), *(to->points + vars->index + 1), part, acc);
        length = length_xyz(vu0_sub_xyz(a, b));
        set_w(&track->f00, vu0_w_bits(0x42C80000));
    }
    *(track->path->points + vars->index) = a;
    *(track->path->points + vars->index + 1) = b;
    moby->position = a;
    moby->position = vu0_add_z(moby->position, vu0_const_x(0xBF000000));
    step = vu0_sub_xyz(b, a);
    moby->angle[1] = -fast_asin(vec_z(step) / length_xyz(vu0_set_z(step, vu0_const_x(0))));
    moby->angle[2] = math_atan2(vec_x(step), vec_y(step));
    euler_basis(moby, moby->angle);
    moby_joint_world_position(moby, 1, &start);
    moby_joint_world_position(moby, 0, &end);
    now = length_xyz(away(end, start));
    if (now != 0.0f) {
        moby->basis[0] = vu0_scale_xyz(moby->basis[0], vu0_float_x(length / now));
    }
    vars->length = length;
    {
        Path *path = track->path;

        for (i = 0; i < path->count - 1; i++) {
            set_w(&*(path->points + i), vu0_w_float(length_xyz(vu0_sub_xyz(*(path->points + i), *(path->points + (i + 1) % path->count)))));
        }
    }
}
