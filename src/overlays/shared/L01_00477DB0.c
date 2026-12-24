/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xFC];
    s32 kind;
    vu0_q points[10][15];
    u8 padA60[0xA8C - 0xA60];
    s32 alpha;
    f32 scroll;
    s32 core_alpha;
    s32 count;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern void func_L01_00477CF8(vu0_q *, vu0_q, vu0_q, f32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044D938(void *, s32, s32, s32);
extern void func_0044DAB0(void *, s32);
extern s32 func_0047ED10(s32);
extern s32 func_00453C68(s32, s32, f32);
extern vu0_q *D_00222B10;
extern struct {
    s32 *colors;
    f32 (*texcoords)[2];
} D_00222B14;
extern u8 D_003AC8C0[];
extern vu0_q D_002301C0;

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Copies a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Counts down over an array whose elements need no setting up. */
static __inline__ void construct(s32 count) {
    s32 left;

    for (left = count - 1; left != -1; left--) {
    }
}

/* Whether a vector is zero on the ground. */
static __inline__ s32 is_zero(vu0_q v) {
    return vec_x(v) == 0.0f && vec_z(v) == 0.0f;
}

/* Puts a float into the last lane of a vector in memory. */
static __inline__ void set_width(vu0_q *v, f32 width) {
    *v = vu0_set_w(*v, vu0_w_float(width));
}

/* A number in memory. */
static __inline__ s32 number(const s32 *p) {
    return *p;
}

/* Clears the last lane of a vector in memory. */
static __inline__ void clear_width(vu0_q *v) {
    *v = vu0_set_w(*v, vu0_w_bits(0));
}

/* Puts the four corners of a flat streak between two points that faces the camera, and draws it. */
static __inline__ void draw_corners(const vu0_q *from_, const vu0_q *to_, f32 width, f32 height) {
    vu0_q saved[2];
    vu0_q eye = vu0_sub_xyz(D_002301C0, *from_);
    vu0_q along = vu0_sub_xyz(*to_, *from_);
    vu0_q lift, side, near_side, far_side, t;

    t = vu0_cross_xyz(along, eye, along);
    t = vu0_resize_in(t, width, saved);
    side = t;
    set_vec(&t, &eye);
    lift = vu0_resize_copy_in(t, -height, saved);
    t = side;
    t = vu0_add_xyz(t, lift);
    near_side = t;
    far_side = vu0_sub_xyz(lift, side);
    D_00222B10[0] = vu0_add_xyz(*from_, near_side);
    D_00222B10[1] = vu0_add_xyz(*from_, far_side);
    D_00222B10[2] = vu0_add_xyz(*to_, near_side);
    D_00222B10[3] = vu0_add_xyz(*to_, far_side);
    func_0044DAB0(&D_00222B10, 1);
}

/* Copies a strip's texture coordinates, scaled and moved. */
static __inline__ void set_uv(const f32 (*uv)[2], f32 scale, f32 x, f32 y) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_00222B14.texcoords[i][0] = uv[i][0] * scale + x;
        D_00222B14.texcoords[i][1] = uv[i][1] + y;
    }
}

/* Draws ten lightning trails: a wide scrolling strip along each one, then a thin bright line over it. */
void func_L01_00477DB0(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q corners[4];
    vu0_q point, next;
    f32 width, first;
    s32 i, n, color;

    construct(4);
    vars->scroll += 0.1f;
    if (vars->scroll > 4.0f) {
        vars->scroll -= 4.0f;
    }
    func_0044D538(&D_00222B10, 0x17);
    func_0044D2B8(&D_00222B10, 1, 1, 1);
    color = 0x205080;
    if (vars->kind == 2) {
        color = func_0047ED10(0);
    }
    color |= vars->alpha << 24;
    D_00222B14.colors[0] = color;
    D_00222B14.colors[1] = color;
    D_00222B14.colors[2] = color;
    D_00222B14.colors[3] = color;
    for (i = 0; i < 10; i++) {
        point = *(vars->points[i]);
        width = vec_w(point);
        clear_width(&point);
        D_00222B14.colors[0] = color;
        D_00222B14.colors[1] = color;
        D_00222B14.texcoords[0][0] = -vars->scroll;
        D_00222B14.texcoords[0][1] = 0.0f;
        D_00222B14.texcoords[1][0] = -vars->scroll;
        D_00222B14.texcoords[1][1] = 1.0f;
        first = width;
        for (n = 0; n < number(&vars->count) - 1; n++) {
            f32 along, u;

            next = *(vars->points[i] + n + 1);
            if ((u8)is_zero(next)) {
                break;
            }
            along = vec_w(next);
            func_L01_00477CF8(corners, point, next, 0.6f);
            if (n > 0) {
                vu0_q half = vu0_lit_x(0.5f);

                D_00222B10[n * 2] = vu0_scale_xyz(vu0_add_xyz(D_00222B10[n * 2], corners[0]), half);
                D_00222B10[n * 2 + 1] = vu0_scale_xyz(vu0_add_xyz(D_00222B10[n * 2 + 1], corners[1]), half);
            } else {
                D_00222B10[n * 2] = corners[0];
                D_00222B10[n * 2 + 1] = corners[1];
            }
            D_00222B10[n * 2 + 2] = corners[2];
            D_00222B10[n * 2 + 3] = corners[3];
            along *= width;
            u = -vars->scroll + along * along * 3.0f;
            D_00222B14.texcoords[n * 2 + 2][0] = u;
            D_00222B14.texcoords[n * 2 + 2][1] = 0.0f;
            D_00222B14.texcoords[n * 2 + 3][0] = u;
            D_00222B14.texcoords[n * 2 + 3][1] = 1.0f;
            D_00222B14.colors[n * 2 + 2] = color;
            D_00222B14.colors[n * 2 + 3] = color;
            point = next;
        }
        func_0044D938(&D_00222B10, n * 2 + 2, 1, 1);
        set_width(vars->points[i], first);
    }
    func_0044D538(&D_00222B10, 8);
    func_0044D2B8(&D_00222B10, 0, 1, 1);
    for (i = 0; i < 10; i++) {
        point = *(vars->points[i]);
        width = vec_w(point);
        clear_width(&point);
        first = width;
        for (n = 1; n < number(&vars->count); n++) {
            f32 end, length, start, full;
            s32 from, to, near_color, far_color;

            next = *(vars->points[i] + n);
            if ((u8)is_zero(next)) {
                break;
            }
            end = vu0_lane_w(next);
            length = end - vu0_lane_w(point);
            from = vars->core_alpha << 24 | 0x40F0;
            to = vars->core_alpha << 24 | 0x9FAEBD;
            if (vars->kind == 2) {
                from = func_0047ED10(vars->core_alpha);
                to = func_0047ED10(vars->core_alpha);
            }
            full = 1.0f;
            start = (end - length) * width;
            near_color = func_00453C68(from, to, start);
            far_color = func_00453C68(from, to, end * width);
            D_00222B14.colors[0] = near_color;
            D_00222B14.colors[1] = near_color;
            D_00222B14.colors[2] = far_color;
            D_00222B14.colors[3] = far_color;
            set_uv((const f32 (*)[2])entry(D_003AC8C0, 3), length * width, full - start, 0.0f);
            draw_corners(&point, &next, 0.2f, 0.0f);
            point = next;
        }
        set_width(vars->points[i], first);
    }
}
