/* cflags: @divpad -fno-expensive-optimizations -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s32 count;
    u8 pad4[0xC];
    union {
        vu0_q position;
        f32 lane[4];
    } point;
    vu0_q next;
} Path;

typedef struct {
    u8 pad00[0x10];
    Path *path;
} Route;

typedef struct {
    u8 pad00[0x100];
    Route *route;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    f32 u, v;
} Coord;

extern vu0_q *quad_corners;
/* The colours and texture coordinates of the strip's points. */
extern struct { s32 *colors; Coord *coords; } quad_colors;
extern s32 draw_camera[2];
extern vu0_q camera_position;
extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void draw_arrays_submit(void *, s32, vu0_q *, s32 *, Coord *, s32, s32);
extern s32 color_mix(s32, s32, f32);
extern s32 camera_test_segment_in_view(void *, vu0_q, vu0_q, f32, f32);

static __inline__ f32 camera_distance(const vu0_q *place) {
    vu0_q saved[2];
    s32 acc;
    vu0_q offset = vu0_sub_xyz(*place, camera_position);

    offset = vu0_mul(offset, offset);
    saved[0] = vu0_sum_acc(offset, vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* The path seen from its point i: only point and next are meant. */
static __inline__ Path *point_of(Path *path, s32 i) {
    return (Path *)((i * 16) + (s32)path);
}

static __inline__ vu0_q *place_of(Path *path, s32 i) {
    return &((Path *)((i * 16) + (s32)path))->point.position;
}

/* The point a ring stands at: the first ring of a piece at its start, the others one point on. */
static __inline__ s32 ring_at(s32 first, s32 i) {
    return first ? i : i + 1;
}

static __inline__ vu0_q cross_with(vu0_q along, const vu0_q *side) {
    return vu0_cross_xyz(along, *side, along);
}

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ vu0_q plus(const vu0_q *a, const vu0_q *b) {
    return vu0_add_xyz(*a, *b);
}

static __inline__ vu0_q less(const vu0_q *a, const vu0_q *b) {
    return vu0_sub_xyz(*a, *b);
}

static __inline__ void raise(vu0_q *v, const vu0_q *height) {
    *v = vu0_add_z(*v, *height);
}

/* Draws a glowing tube of three sides along a path, from one colour to the other, in pieces of at most 24 points.
 * A piece ends where the path leaves sight. The tube is thinnest at both ends of the path and fades with the distance from the camera. */
void path_tube_draw(Moby *moby, vu0_q side, f32 lift, f32 length, f32 scroll, f32 width, s32 texture, s32 color, s32 color_end, s32 mode, f32 fade_start, f32 fade_end) {
    Path *path = moby->vars->route->path;
    f32 phase;
    s32 i, n, first;
    u8 more;

    if (path == 0) {
        return;
    }
    phase = 0.0f;
    gs_set_texture(&quad_corners, texture);
    gs_set_blend_mode(&quad_corners, mode, 1, 1);
    for (i = 0; i < path->count - 1;) {
        first = 1;
        n = 0;
        phase -= cvtsw_asm(cvtws_asm(phase));
        while ((more = i < path->count - 1 && n < 0x30 && phase + vec_x(vu0_w_quad(point_of(path, i)->point.position)) < length * 16.0f
                && camera_test_segment_in_view(draw_camera, point_of(path, i)->point.position, point_of(path, i)->next, 80.0f, 0.5f) != -1)) {
            vu0_q axis = side;
            s32 at = ring_at(first, i);
            s32 before, after;
            vu0_q along, normal, out, up;
            f32 size, v, t, away;
            s32 c;

            if (!first) {
                phase += point_of(path, i)->point.lane[3];
            }
            after = at + 1 < path->count - 1 ? at + 1 : path->count - 1;
            before = at - 1 > -1 ? at - 1 : 0;
            along = vu0_sub_xyz(point_of(path, after)->point.position, point_of(path, before)->point.position);
            normal = unit_of(cross_with(along, &axis));
            size = 0.0f;
            if (at != path->count - 1 && at != 0) {
                size = width;
            }
            out = vu0_scale_xyz(side, vu0_float_x(size));
            quad_corners[n] = (quad_corners[n + 0x61] = plus(place_of(path, at), &out), quad_corners[n + 0x61]);
            normal = vu0_scale_xyz(normal, vu0_float_x(size));
            quad_corners[n + 1] = (quad_corners[n + 0x30] = plus(place_of(path, at), &normal), quad_corners[n + 0x30]);
            quad_corners[n + 0x31] = (quad_corners[n + 0x60] = less(place_of(path, at), &normal), quad_corners[n + 0x60]);
            if (at != path->count - 1 || at != 0) {
                up = vu0_from_quad(vu0_load_x(lift));
                raise(&quad_corners[n], &up);
                raise(&quad_corners[n + 0x30], &up);
                raise(&quad_corners[n + 0x60], &up);
                raise(&quad_corners[n + 1], &up);
                raise(&quad_corners[n + 0x31], &up);
                raise(&quad_corners[n + 0x61], &up);
            }
            v = phase / length - 8.0f + scroll;
            quad_colors.coords[n].u = 0.0f;
            quad_colors.coords[n + 1].u = quad_colors.coords[n + 0x30].u = 0.333f;
            quad_colors.coords[n + 0x31].u = quad_colors.coords[n + 0x60].u = 0.666f;
            quad_colors.coords[n + 0x61].u = 1.0f;
            quad_colors.coords[n].v = quad_colors.coords[n + 0x30].v = quad_colors.coords[n + 0x60].v = quad_colors.coords[n + 1].v = quad_colors.coords[n + 0x31].v = quad_colors.coords[n + 0x61].v = v;
            t = ((f32)i / (f32)(path->count - 1) - fade_start) / (fade_end - fade_start);
            t = t > 1.0f ? 1.0f : t;
            t = t < 0.0f ? 0.0f : t;
            c = color_mix(color, color_end, t);
            away = camera_distance(&point_of(path, at)->point.position);
            if (away > 4096.0f) {
                away = (sqrt_asm(away) - 64.0f) * 0.0625f;
                c = color_mix(c, c & 0xFFFFFF, away > 1.0f ? 1.0f : away);
            }
            quad_colors.colors[n] = quad_colors.colors[n + 0x30] = quad_colors.colors[n + 0x60] = quad_colors.colors[n + 1] = quad_colors.colors[n + 0x31] = quad_colors.colors[n + 0x61] = c;
            n += 2;
            if (first) {
                first = 0;
            } else {
                i++;
            }
        }
        if (first) {
            i++;
            phase += point_of(path, i)->point.lane[3];
        } else {
            draw_arrays_submit(&quad_corners, n, quad_corners, quad_colors.colors, quad_colors.coords, 1, 1);
            draw_arrays_submit(&quad_corners, n, quad_corners + 0x30, quad_colors.colors + 0x30, quad_colors.coords + 0x30, 1, 1);
            draw_arrays_submit(&quad_corners, n, quad_corners + 0x60, quad_colors.colors + 0x60, quad_colors.coords + 0x60, 1, 1);
        }
    }
}
