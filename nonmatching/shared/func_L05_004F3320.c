/* Not matching yet: BYTES 1328/2196 (445 words differ) (tools/try_func.py func_L05_004F3320 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Body;

typedef struct {
    u8 pad0[0x450];
    Body *body;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[3];
    u8 alpha;
    u8 pad24[0xE];
    s16 draw_dist;
    u8 pad34[0x78];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

/* One step of the pulse: its time, how bright it is, how long and how wide. */
typedef struct {
    f32 time;
    f32 light;
    f32 length;
    f32 width;
} Key;

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    vu0_q rows[4];
    u8 pad40[0x430];
} Axes;

extern vu0_q *D_00222910;
extern struct {
    s32 *colors;
    TexCoord *texcoords;
} D_00222914;
extern s32 D_00222928;
extern s32 D_0021DD9C;
extern s32 D_0021DDB8;
extern vu0_q D_0022D100[];
extern Axes D_0022D390[];
extern Key D_003A7310[];
extern vu0_q D_003A7710[];
extern TexCoord D_003A7750[];

extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044DAB0(void *, s32);
extern s32 func_00452D98(void *, vu0_q *, f32, f32);
extern void func_00453718(void *, const void *, u32);
extern s32 func_00453C68(s32, s32, f32);
extern void func_0046C978(Moby *, s32, vu0_q *);
extern f32 func_004725D8(f32, f32);
extern f32 func_004756D0(f32, f32, f32);

static __inline__ vu0_q from_camera(const vu0_q *camera, const vu0_q *p) {
    return vu0_sub_xyz(*camera, *p);
}

static __inline__ void eye_out(vu0_q *out, const vu0_q *camera, const vu0_q *p) {
    *out = vu0_sub_xyz(*camera, *p);
}
static __inline__ vu0_q from_camera3(const vu0_q *camera, const vu0_q *p) {
    vu0_q v = *camera;
    return vu0_sub_xyz(v, *p);
}
static __inline__ vu0_q from_camera4(const vu0_q *camera, vu0_q p) {
    return vu0_sub_xyz(*camera, p);
}
#define EYE1(e, p) e = from_camera(D_0022D100, p)
#define EYE2(e, p) e = from_camera(D_0022D100, p)

/* Cross product of a and b with the caller's ACC variable; w comes from old. */
static __inline__ vu0_q cross(vu0_q old, vu0_q a, vu0_q b, s32 *acc) {
    old = vu0_cross_acc(old, a, b, *acc);
    return old;
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Sets the texture coordinates of the strip to an entry of the table. */
static __inline__ void set_picture(const TexCoord *table, s32 index) {
    func_00453718(D_00222914.texcoords, table + index * 4, 0x20);
}

/* A point so far back along the third axis of a basis. */
static __inline__ void back_along(vu0_q *out, vu0_q point, const vu0_q *basis, vu0_q length) {
    *out = vu0_sub_xyz(point, vu0_scale_xyz(basis[2], length));
}

/* Gives the four corners of the strip one color. */
static __inline__ void set_colors(s32 color) {
    D_00222914.colors[0] = color;
    D_00222914.colors[1] = color;
    D_00222914.colors[2] = color;
    D_00222914.colors[3] = color;
}

/* Draws a strip along a line that faces the camera, with the texture and colors of the context. */
static __inline__ void draw_line(const vu0_q *from, const vu0_q *to, f32 width, f32 height) {
    s32 acc;
    vu0_q eye, along;
    vu0_q t, lift, side, near_side, far_side;

    EYE1(eye, from);
    along = vu0_sub_xyz(*to, *from);
    t = vu0_cross_xyz(along, eye, along);
    t = vu0_resize_at_acc(&t, width, &acc);
    side = t;
    lift = vu0_resize_at_acc(&eye, -height, &acc);
    t = side;
    t = vu0_add_xyz(t, lift);
    near_side = t;
    far_side = vu0_sub_xyz(lift, side);
    D_00222910[0] = vu0_add_xyz(*from, near_side);
    D_00222910[1] = vu0_add_xyz(*from, far_side);
    D_00222910[2] = vu0_add_xyz(*to, near_side);
    D_00222910[3] = vu0_add_xyz(*to, far_side);
    func_0044DAB0(&D_00222910, 1);
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* A corner of a sprite of one by one. */
static __inline__ vu0_q corner(s32 index) {
    return D_003A7710[index];
}

/* A corner turned by the four rows of a sprite. */
static __inline__ void turn(vu0_q *out, vu0_q v, vu0_q first, const vu0_q *rows) {
    vu0_q turned[1];
    s32 acc;

    turned[0] = vu0_turn4_row(v, first, rows[1], rows[2], rows[3], acc);
    *out = turned[0];
}

/* Draws a sprite that faces the camera. */
static __inline__ void draw_sprite(const vu0_q *at, f32 width, f32 height, f32 depth) {
    vu0_q m[4];
    vu0_q *axes = m;
    vu0_q eye, row, view, side, up, right, high, base;
    s32 acc;
    s32 i;

    { const vu0_q *camera = D_0022D100; eye = vu0_sub_xyz(*camera, *at); }
    row = D_0022D390[D_0021DD9C].rows[0];
    view = eye;
    side = cross(view, row, view, &acc);
    up = cross(side, view, side, &acc);
    right = vu0_resize_at_acc(&side, width, &acc);
    high = vu0_resize_at_acc(&up, height, &acc);
    vu0_resize_into(base, eye, depth);
    eye = vu0_add_xyz(base, *at);
    base = eye;
    base = vu0_set_w(base, vu0_w_const(0x3F80));
    set_rows(axes, view, right, high, base);
    for (i = 0; i < 4; i++) {
        const vu0_q *rows = m;

        turn(&D_00222910[i], corner(i), rows[0], rows);
    }
    func_0044DAB0(&D_00222910, 1);
}

/* Draws the pulses that leave the two muzzles of a gun as strips that shrink with their distance, and a flickering flash at each muzzle. All of it fades with the distance to the camera. */
void func_L05_004F3320(Moby *moby) {
    f32 distance, range, close, fade;
    s32 i;

    if (func_00452D98(&D_00222928, &moby->vars->body->position, moby->draw_dist, 4.0f) == -1) {
        return;
    }
    distance = length_of(vu0_sub_xyz(moby->position, D_0022D100[0]));
    range = moby->draw_dist;
    close = range - 10.0f;
    if (distance < close) {
        fade = 1.0f;
    } else if (range - 0.0f < distance) {
        return;
    } else {
        fade = 1.0f - (distance - close) / 10.0f;
    }
    if (moby->alpha < 128) {
        fade *= moby->alpha * 0.0078125f;
    }
    for (i = 0; i < 2; i++) {
        vu0_q point;
        vu0_q end;
        vu0_q middle;
        f32 phase, width, low, t, wide, high;
        s32 key = 0;
        s32 count = 0;
        s32 color;

        func_0046C978(moby, i + 1, &point);
        back_along(&point, point, moby->basis, vu0_const_x(0x3E4CCCCD));
        phase = (f32)((D_0021DDB8 + i * 4) % 16) * 0.125f;
        if (phase > 1.0f) {
            count = 1;
            phase -= 1.0f;
        }
        phase *= 0.7f;
        func_0044D538(&D_00222910, 63);
        func_0044D2B8(&D_00222910, 0, 1, 1);
        for (; phase < 1.0f; phase += 0.7f) {
            const Key *last;
            const Key *next;
            f32 length;
            s32 odd = count & 1;

            while (D_003A7310[key + 1].time < phase) {
                key++;
            }
            last = &D_003A7310[key];
            next = &D_003A7310[key + 1];
            t = (phase - last->time) / (next->time - last->time);
            length = func_004756D0(last->length, next->length, t) * 3.0f;
            width = func_004756D0(last->width, next->width, t) * 1.25f;
            color = func_00453C68(0x80000000, 0x80204080, func_004756D0(last->light, next->light, t) * fade);
            set_colors(color);
            if ((u8)odd) {
                set_picture(D_003A7750, 4);
            } else {
                set_picture(D_003A7750, 3);
            }
            back_along(&end, point, moby->basis, vu0_float_x(length));
            draw_line(&point, &end, width, 0.1f);
            count++;
        }
        width = 0.8f;
        color = ((s32)(func_004725D8(32.0f, 64.0f) * fade) << 24) + 0x102040;
        wide = func_004725D8(width, 1.0f);
        width = func_004725D8(width, 1.0f);
        high = width;
        back_along(&middle, point, moby->basis, vu0_float_x(high + -0.3f));
        func_0044D538(&D_00222910, 12);
        set_colors(color);
        set_picture(D_003A7750, 4);
        draw_sprite(&middle, wide, high, -0.5f);
    }
}
