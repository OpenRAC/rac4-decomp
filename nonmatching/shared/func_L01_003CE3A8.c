/* Not matching yet: BYTES 145/1212 (86 words differ) (tools/try_func.py func_L01_003CE3A8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf11 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0[0x54];
    s32 path;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x20];
    s32 *cuboids;
    u8 pad24[0xC];
} Path;

typedef struct {
    u8 pad0[0x20];
    Path paths[1];
} Paths;

typedef struct {
    vu0_q axes[3];
    vu0_q position;
    vu0_q inverse[3];
    u8 pad70[0x10];
} Cuboid;

typedef struct {
    vu0_q points[9];
} Polygon;

extern Paths *D_00222C18;
extern Cuboid *D_00222DA0;
extern s32 D_00390250[];

Moby *D_00220B70 = 0;

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* The distance of a point from a plane whose offset is in w. */
static __inline__ f32 distance(const vu0_q *plane, const vu0_q *point) {
    return dot(*plane, *point) - vec_w(*plane);
}

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ vu0_q join_zw(vu0_q zw, vu0_q xy) {
    return pcpyld_asm(zw, xy);
}

static __inline__ vu0_q smaller(vu0_q a, vu0_q b) {
    __asm__("vmini.xyz %0, %0, %1" : "+j"(a) : "j"(b));
    return a;
}

static __inline__ vu0_q larger(vu0_q a, vu0_q b) {
    __asm__("vmax.xyz %0, %0, %1" : "+j"(a) : "j"(b));
    return a;
}



static __inline__ s32 is_behind(f32 d) {
    return d < 0.0f;
}

static __inline__ f32 lane_y(const vu0_q *v) {
    return vec_y(*v);
}

static __inline__ f32 lane_z(const vu0_q *v) {
    return vec_z(*v);
}

/* A point taken from an origin and turned by a matrix. */
static __inline__ vu0_q turned(const vu0_q *origin, vu0_q point, const vu0_q *m) {
    s32 acc;
    vu0_q v = vu0_sub_xyz(point, *origin);

    return vu0_turn4_row(v, m[0], m[1], m[2], vu0_unit_r(), acc);
}

static __inline__ void clear_points(Polygon *polygons) {
    s32 i, j;

    for (i = 1; i != -1; i--) {
        for (j = 8; j != -1; j--) {}
    }
}

/* Cuts the front face of a path's box with four planes and gives the corner and the two sides of the rectangle around what
 * is left: 1 when nothing was cut off, 0 when something was, -1 when nothing is left. */
s32 func_L01_003CE3A8(s32 point, vu0_q *planes, vu0_q *corner, vu0_q *side_y, vu0_q *side_z) {
    s32 counts[2];
    Polygon polygons[2];
    Cuboid *box = &D_00222DA0[*(D_00222C18->paths[D_00220B70->vars->path].cuboids + D_00390250[point])];
    vu0_q center = vu0_add_xyz(box->position, vu0_scale_xyz(box->axes[0], vu0_const_x(0x3F800000)));
    s32 cut;
    s32 *count;
    s32 now;
    s32 i, number;
    vu0_q scale;

    *corner = vu0_add_xyz(vu0_add_xyz(center, box->axes[1]), box->axes[2]);
    scale = vu0_const_x(0xC0000000);
    *side_y = vu0_scale_xyz(box->axes[1], scale);
    *side_z = vu0_scale_xyz(box->axes[2], scale);
    clear_points(polygons);
    now = 0;
    counts[0] = 4;
    polygons[0].points[0] = *corner;
    polygons[0].points[1] = vu0_add_xyz(*corner, *side_y);
    polygons[0].points[2] = vu0_add_xyz(polygons[0].points[1], *side_z);
    polygons[0].points[3] = vu0_add_xyz(*corner, *side_z);
    polygons[0].points[4] = *corner;
    cut = 0;
    for (i = 0; i < 4; i++) {

        vu0_q *from = polygons[now].points;
        vu0_q *to = polygons[now ^ 1].points;
        vu0_q plane = planes[i];
        f32 last = distance(&plane, from);

        s32 j;
        s32 *kept = &counts[now ^ 1];
        s32 outside;

        count = &counts[now];
        outside = is_behind(last);
        *kept = 0;
        cut |= outside;
        for (j = 0; j < *count; j++) {
            f32 here = distance(&plane, &from[j + 1]);

            if (outside) {
                if (here >= 0.0f) {
                    outside = 0;
                    to[*kept] = vu0_lerp_xyz(from[j], from[j + 1], vu0_float_x(last / (last - here)));
                    (*kept)++;
                }
            } else {
                to[*kept] = from[j];
                (*kept)++;
                if (here < 0.0f) {
                    outside = 1;
                    cut = 1;
                    to[*kept] = vu0_lerp_xyz(from[j], from[j + 1], vu0_float_x(last / (last - here)));
                    (*kept)++;
                }
            }
            last = here;
        }
        to[*kept] = to[0];
        now ^= 1;
    }
    count = &counts[now];
    number = *count;
    if (number == 0) {
        return -1;
    } else {
        vu0_q low = pcpyld_asm(vu0_pair_const_q(0x3F800000, 0), vu0_pair_const_q(0, 0x3F800000));
        vu0_q high = pcpyld_asm(vu0_pair_const_q(0xBF800000, 0), vu0_pair_const_q(0, 0xBF800000));
        vu0_q *axes = box->axes;
        s32 j;
        const vu0_q *points = polygons[now].points;
        f32 y, z;
for (j = 0; j < number; j++) {
            vu0_q v = turned(&center, points[j], box->inverse);

            high = larger(high, v);
            low = smaller(low, v);
        }
        y = vec_y(high);
        z = vec_z(high);
        *corner = vu0_add_xyz(vu0_add_xyz(center, vu0_scale_xyz(axes[1], vu0_float_x(y))), vu0_scale_xyz(axes[2], vu0_float_x(z)));
        *side_y = vu0_scale_xyz(axes[1], vu0_float_x(vec_y(low) - y));
        *side_z = vu0_scale_xyz(axes[2], vu0_float_x(vec_z(low) - z));
        if (cut) {
            return 0;
        }
        return 1;
    }
}
