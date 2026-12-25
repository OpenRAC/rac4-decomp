/* cflags: @divpad -G16 -fno-strict-aliasing -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    vu0_q *points;
    u32 *colors;
    TexCoord *coords;
} DrawContext;

typedef struct {
    u32 c[4];
} Colors;


typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 padC;
    vu0_q f10;
    vu0_q f20[30];
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern DrawContext D_00222B10;
extern vu0_q D_002301C0[];
extern vu0_q D_002301E0[];
extern vu0_q D_003AC880[];
extern u8 D_003AC8C0[];

extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044D6D0(void *, s32);
extern void func_0044D938(void *, s32, s32, s32);
extern void func_0044DAB0(void *, s32);
extern void func_00453718(void *, const void *, u32);
extern s32 func_00453C68(s32, s32, f32);
extern f32 func_004757A0(f32 *, f32, f32);

/* Copies a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Puts the four corners of a flat streak between two points that faces the camera, and draws it. */
static __inline__ void draw_corners(const vu0_q *from_, const vu0_q *to_, f32 width, f32 height) {
    vu0_q saved[2];
    vu0_q eye = vu0_sub_xyz(D_002301C0[0], *from_);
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
    D_00222B10.points[0] = vu0_add_xyz(*from_, near_side);
    D_00222B10.points[1] = vu0_add_xyz(*from_, far_side);
    D_00222B10.points[2] = vu0_add_xyz(*to_, near_side);
    D_00222B10.points[3] = vu0_add_xyz(*to_, far_side);
    func_0044DAB0(&D_00222B10, 1);
}

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Four times a vector. */
static __inline__ vu0_q four_times(vu0_q v) {
    return vu0_scale_xyz(v, vu0_const_x(0x40800000));
}

/* Four times the first and the second axis of a frame. */
static __inline__ vu0_q reach_x(const vu0_q *m) {
    return four_times(m[0]);
}

static __inline__ vu0_q reach_y(const vu0_q *m) {
    return four_times(m[1]);
}

static __inline__ void edges(vu0_q *points, const vu0_q *at, const vu0_q *side) {
    D_00222B10.points[0] = vu0_add_xyz(*at, *side);
    D_00222B10.points[2] = *at;
    D_00222B10.points[4] = vu0_sub_xyz(*at, *side);
}

/* What is left of a whole. */
static __inline__ f32 left(f32 full, f32 used) {
    return full - used;
}

/* The axis up. */
static __inline__ vu0_q up_axis(void) {
    vu0_q v[1];

    v[0] = vu0_rotated_axis();
    return v[0];
}

/* The way back. */
static __inline__ vu0_q back_of(const vu0_q *v) {
    return vu0_neg_xyz(*v);
}

/* A vector at right angles to an axis and a way. */
static __inline__ vu0_q across_up(vu0_q up, vu0_q way) {
    vu0_q axis[1];

    axis[0] = up;
    return vu0_cross_xyz(axis[0], way, axis[0]);
}

/* The way to the side of a trail, as long as the trail is wide. */
static __inline__ vu0_q across(vu0_q up, vu0_q way, f32 width) {
    return vu0_resize_copy(vu0_cross_xyz(up, way, up), width);
}

/* A vector as long as asked; a zero vector stays zero. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());
    register vu0_q r __asm__("vf7"); /* FAKEMATCH: a pin; global-alloc serves this copy (3 references, 12 insns) before the second row (4, 25) and gives it $vf6. */
    vu0_q out;
    s32 q;

    r = v;
    saved[0] = sum;
    if (vu0_resize_test(length, sum, q)) {
        vu0_resize_product(out, r, q);
    } else {
        out = vu0_clear_xyz(v);
    }
    return out;
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_reduce_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* A corner of a sheet of one by one. */
static __inline__ vu0_q corner(s32 index) {
    return D_003AC880[index];
}

/* A corner turned by the four rows of a sheet. */
static __inline__ void turn(vu0_q *out, vu0_q v, vu0_q first, const vu0_q *rows) {
    vu0_q turned[1];
    s32 acc;

    turned[0] = vu0_turn4_row(v, first, rows[1], rows[2], rows[3], acc);
    *out = turned[0];
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

/* Places the four corners of a sheet around a position, a little in front of it, and draws it. */
static __inline__ void draw_sheet(const vu0_q *basis, const vu0_q *position, f32 size) {
    vu0_q m[4];
    vu0_q *rows = m;
    vu0_q x = basis[0];
    s32 i;

    set_rows(rows, x, scaled(basis[1], size), scaled(basis[2], size),
             vu0_set_w(vu0_add_xyz(resized(x, -0.1f), *position), vu0_w_bits(0x3F800000)));
    for (i = 0; i < 4; i++) {
        const vu0_q *row = m;

        turn(&D_00222B10.points[i], corner(i), row[0], row);
    }
    func_0044DAB0(&D_00222B10, 1);
}

/* Draws a missile's cross of light, its trail as a strip and a flare at each point of the trail. */
void func_L01_0049C210(Moby *moby) {
    Colors colors = {{0xFF0000FF, 0xFF0000FF, 0xFF, 0xFF}};
    vu0_q end;
    f32 width;
    vu0_q start;
    vu0_q here;
    vu0_q side;
    vu0_q last;
    vu0_q next;
    Vars *vars = moby->vars;
    f32 u;
    f32 fade;
    s32 head;
    s32 index;
    s32 i;
    s32 k;

    func_0044D538(&D_00222B10, 0x16);
    func_0044D2B8(&D_00222B10, 1, 1, 1);
    func_00453718(D_00222B10.colors, &colors, sizeof(colors));
    func_00453718(D_00222B10.coords, entry(D_003AC8C0, 3), 0x20);
    {
    end = vu0_add_xyz(moby->position, reach_x(moby->basis));
    draw_corners(&moby->position, &end, 0.025f, 0.0f);
    end = vu0_sub_xyz(moby->position, reach_x(moby->basis));
    draw_corners(&moby->position, &end, 0.025f, 0.0f);
    end = vu0_add_xyz(moby->position, reach_y(moby->basis));
    draw_corners(&moby->position, &end, 0.025f, 0.0f);
    end = vu0_sub_xyz(moby->position, reach_y(moby->basis));
    draw_corners(&moby->position, &end, 0.025f, 0.0f);
    }

    head = vars->f4;
    start = ((vu0_q *)vars)[head + 2];
    last = start;
    width = 1.0f;
    side = vu0_resize_copy(across_up(vu0_rotated_axis(), back_of(&vars->f10)), width);
    u = fade = 0.0f;
    func_0044D2B8(&D_00222B10, 1, 1, 1);
    func_0044D538(&D_00222B10, 0x45);
    func_0044D6D0(&D_00222B10, 1);
    index = head - 1;
    if (index < 0) {
        index += 30;
    }
    D_00222B10.coords[0].v = 0.0f;
    D_00222B10.coords[1].v = 0.0f;
    D_00222B10.coords[2].v = 0.5f;
    D_00222B10.coords[3].v = 0.5f;
    D_00222B10.coords[4].v = 1.0f;
    D_00222B10.coords[5].v = 1.0f;
    edges(D_00222B10.points, &start, &side);
    D_00222B10.colors[0] = 0xFF2040FF;
    D_00222B10.colors[1] = 0xFF2040FF;
    D_00222B10.colors[2] = 0xFF2040FF;
    D_00222B10.colors[3] = 0xFF2040FF;
    D_00222B10.colors[4] = 0xFF2040FF;
    D_00222B10.colors[5] = 0xFF2040FF;
    for (i = 0; i < vars->f8 - 1; i++) {
        s32 alpha;
        vu0_q older = last;

        head = index;
        fade = 1.0f - (f32)i / (f32)(vars->f8 - 2);
        index--;
        if (index < 0) {
            index += 30;
        }
        here = ((vu0_q *)vars)[head + 2];
        last = here;
        func_004757A0(&width, 0.0f, 0.016666667f);
        if (i < vars->f8 - 2) {
            next = ((vu0_q *)vars)[index + 2];
        } else {
            next = here;
        }
        side = across(up_axis(), vu0_sub_xyz(next, older), width);
        D_00222B10.points[1] = D_00222B10.points[0];
        D_00222B10.points[3] = D_00222B10.points[2];
        D_00222B10.points[5] = D_00222B10.points[4];
        D_00222B10.points[0] = vu0_add_xyz(here, side);
        D_00222B10.points[2] = here;
        D_00222B10.points[4] = vu0_sub_xyz(here, side);
        D_00222B10.coords[1].u = u;
        D_00222B10.coords[3].u = u;
        D_00222B10.coords[5].u = u;
        u += length(vars->f10) / width;
        D_00222B10.coords[0].u = u;
        D_00222B10.coords[2].u = u;
        D_00222B10.coords[4].u = u;
        D_00222B10.colors[1] = D_00222B10.colors[0];
        D_00222B10.colors[3] = D_00222B10.colors[2];
        D_00222B10.colors[5] = D_00222B10.colors[4];
        alpha = (s32)(fade * 255.0f);
        if (alpha > 255) {
            alpha = 255;
        }
        if (alpha < 0) {
            alpha = 0;
        }
        D_00222B10.colors[0] = (alpha << 24) | 0x2040FF;
        D_00222B10.colors[2] = (alpha << 24) | 0x2040FF;
        D_00222B10.colors[4] = (alpha << 24) | 0x2040FF;
        func_0044D938(&D_00222B10, 6, 1, 1);
    }

    func_0044D538(&D_00222B10, 0x41);
    func_00453718(D_00222B10.coords, entry(D_003AC8C0, 3), 0x20);
    D_00222B10.colors[0] = 0x90606090;
    D_00222B10.colors[1] = 0x90606090;
    D_00222B10.colors[2] = 0x90606090;
    D_00222B10.colors[3] = 0x90606090;
    for (k = 0; k < 30; k++) {
        f32 age = vu0_lane_w(((vu0_q *)vars)[k + 2]);

        if (age > 0.0f) {
            f32 size = left(1.0f, age) * 4.0f;
            s32 color = func_00453C68(0x606090, 0x90606090, age);

            D_00222B10.colors[0] = color;
            D_00222B10.colors[1] = color;
            D_00222B10.colors[2] = color;
            D_00222B10.colors[3] = color;
            draw_sheet(D_002301E0, &((vu0_q *)vars)[k + 2], size);
        }
    }
}
