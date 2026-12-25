/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/resident_data.h"

typedef struct { u8 pad0[0x10]; vu0_q position; } Body;
typedef struct { u8 pad0[0x450]; Body *body; } Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[3], alpha;
    u8 pad24[0xE];
    s16 draw_dist;
    u8 pad34[0x78];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

/* One step of the pulse: its time, how bright it is, how long and how wide. */
typedef struct { f32 time, light, length, width; } Key;
typedef struct { f32 u, v; } TexCoord;
typedef struct {
    vu0_q position;
    u8 pad10[0x280];
    vu0_q rows[4];
    u8 pad2D0[0x1A0];
} Camera;

extern vu0_q *D_00222910;
extern struct { s32 *colors; TexCoord *texcoords; } D_00222914;
extern s32 D_00222928;
extern s32 current_view;
extern s32 game_frame_count;
typedef struct { vu0_q rows[4]; u8 pad40[0x430]; } Axes;

extern Camera D_0022D100[];
extern Axes D_0022D390[];
extern Key D_003A7310[];
extern vu0_q D_003A7710[];
extern TexCoord quad_uv_table[];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit_quad(void *, s32);
extern s32 func_00452D98(void *, vu0_q *, f32, f32);
extern void copy_aligned(void *, const void *, u32);
extern s32 color_mix(s32, s32, f32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern f32 rand_range(f32, f32);
extern f32 lerp_float(f32, f32, f32);

/* The distance between two points. */
static __inline__ f32 distance_to(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2], v = vu0_sub_xyz(*a, *b);

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Sets the texture coordinates of the strip to an entry of the table. */
static __inline__ void set_picture(const TexCoord *table, s32 index) {
    copy_aligned(D_00222914.texcoords, table + index * 4, 0x20);
}

/* A point so far back along the third axis of a basis. */
static __inline__ void back_along(vu0_q *out, const vu0_q *point, const vu0_q *basis, vu0_q length) {
    *out = vu0_sub_xyz(*point, vu0_scale_xyz(basis[2], length));
}

/* From a to b by t. */
static __inline__ f32 blend(const f32 *a, const f32 *b, f32 t) {
    return lerp_float(*a, *b, t);
}

/* Sets a corner of the strip to the sum of two vectors. */
static __inline__ void put(s32 index, const vu0_q *a, const vu0_q *b) {
    D_00222910[index] = vu0_add_xyz(*a, *b);
}

/* The color of the flash: orange, its alpha different in every frame. */
static __inline__ s32 flash_color(const f32 *fade) {
    return ((s32)(rand_range(32.0f, 64.0f) * *fade) << 24) + 0x102040;
}

/* Takes 1 off a phase above 1 and says whether it did. */
static __inline__ s32 wrap(f32 *phase) {
    if (*phase > 1.0f) {
        *phase -= 1.0f;
        return 1;
    }
    return 0;
}

/* Gives the four corners of the strip one color. */
static __inline__ void set_colors(s32 color) {
    D_00222914.colors[0] = color;
    D_00222914.colors[1] = color;
    D_00222914.colors[2] = color;
    D_00222914.colors[3] = color;
}

static __inline__ void sub_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}
static __inline__ void add_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}
static __inline__ void cross_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_cross_xyz(*b, *a, *b);
}
static __inline__ void set_w_of(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

/* a x b with the caller's ACC variable; w comes from old. */
static __inline__ void cross_by(vu0_q *out, const vu0_q *old, const vu0_q *a, const vu0_q *b, s32 *acc) {
    vu0_q r = *old;

    r = vu0_cross_acc(r, *a, *b, *acc);
    *out = r;
}

/* A length as the x lane of a vector. */
static __inline__ vu0_q length_lane(const f32 *length) {
    return vu0_float_x(*length);
}

/* How far at is on the way between two times. */
static __inline__ f32 part_of(f32 at, const f32 *from, const f32 *to) {
    return (at - *from) / (*to - *from);
}

/* Draws a strip along a line that faces the camera, with the texture and colors of the context. */
static __inline__ void draw_line(const vu0_q *from, const vu0_q *to, const f32 *width, f32 height) {
    s32 acc;
    vu0_q eye, along;
    vu0_q t, lift, side, near_side, far_side;

    sub_to(&eye, &D_0022D100[0].position, from);
    sub_to(&along, to, from);
    cross_to(&near_side, &eye, &along);
    t = vu0_resize_at_acc(&near_side, *width, &acc);
    side = t;
    t = vu0_resize_at_acc(&eye, -height, &acc);
    set_vec(&lift, &t);
    sub_to(&t, &lift, &side);
    set_vec(&far_side, &t);
    add_to(&t, &side, &lift);
    set_vec(&near_side, &t);
    put(0, from, &near_side);
    put(1, from, &far_side);
    put(2, to, &near_side);
    put(3, to, &far_side);
    draw_buffers_submit_quad(&D_00222910, 1);
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, const vu0_q *x, const vu0_q *y, const vu0_q *z, const vu0_q *w) {
    m[0] = *x;
    m[1] = *y;
    m[2] = *z;
    m[3] = *w;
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
    set_vec(out, turned);
}

/* Draws a sprite that faces the camera. */
static __inline__ void draw_sprite(const vu0_q *at, f32 width, f32 height, f32 depth) {
    vu0_q m[4];
    vu0_q *axes = m;
    vu0_q eye, row, view, side, up, right, high, base, spot;
    s32 acc;
    s32 i;

    set_vec(&spot, at);
    sub_to(&side, &D_0022D100[0].position, &spot);
    set_vec(&eye, &side);
    set_vec(&row, &D_0022D390[current_view].rows[0]);
    set_vec(&view, &side);
    cross_by(&side, &view, &row, &view, &acc);
    cross_by(&up, &side, &view, &side, &acc);
    right = vu0_resize_at_acc(&side, width, &acc);
    high = vu0_resize_at_acc(&up, height, &acc);
    base = vu0_resize_at_acc(&eye, depth, &acc);
    add_to(&base, &base, at);
    set_w_of(&base, vu0_w_const(0x3F80));
    set_rows(axes, &view, &right, &high, &base);
    for (i = 0; i < 4; i++) {
        const vu0_q *rows = m;

        turn(&D_00222910[i], corner(i), rows[0], rows);
    }
    draw_buffers_submit_quad(&D_00222910, 1);
}

/* Draws the pulses that leave the two muzzles of a gun as strips that shrink with their distance, and a flickering flash at
 * each muzzle. All of it fades with the distance to the camera. */
void func_L05_004F3320(Moby *moby) {
    f32 distance, range, close, fade;
    s32 i;

    if (func_00452D98(&D_00222928, &moby->vars->body->position, moby->draw_dist, 4.0f) == -1) {
        return;
    }
    distance = distance_to(&moby->position, &D_0022D100[0].position);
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
        const vu0_q *basis;
        vu0_q point, end, middle;
        f32 phase, width, height, back;
        s32 key = 0;
        s32 count = 0;
        s32 color;

        moby_joint_world_position(moby, i + 1, &point);
        basis = moby->basis;
        back_along(&point, &point, basis, vu0_const_x(0x3E4CCCCD)); /* 0.2f */
        phase = (f32)((game_frame_count + i * 4) % 16) * 0.125f;
        count = wrap(&phase);
        phase *= 0.7f;
        gs_set_texture(&D_00222910, 63);
        gs_set_blend_mode(&D_00222910, 0, 1, 1);
        for (; phase < 1.0f; phase += 0.7f) {
            const Key *last;
            const Key *next;
            f32 t, length;
            s32 odd = count & 1;

            while (D_003A7310[key + 1].time < phase) {
                key++;
            }
            last = &D_003A7310[key];
            next = &D_003A7310[key + 1];
            t = part_of(phase, &last->time, &next->time);
            length = blend(&last->length, &next->length, t) * 3.0f;
            width = blend(&last->width, &next->width, t) * 1.25f;
            color = color_mix(0x80000000, 0x80204080, blend(&last->light, &next->light, t) * fade);
            set_colors(color);
            if ((u8)odd) {
                set_picture(quad_uv_table, 4);
            } else {
                set_picture(quad_uv_table, 3);
            }
            back_along(&end, &point, moby->basis, length_lane(&length));
            draw_line(&point, &end, &width, 0.1f);
            count++;
        }
        back = 0.8f;
        color = flash_color(&fade);
        width = rand_range(back, 1.0f);
        height = rand_range(back, 1.0f);
        back = height + -0.3f;
        back_along(&middle, &point, moby->basis, length_lane(&back));
        gs_set_texture(&D_00222910, 12);
        set_colors(color);
        set_picture(quad_uv_table, 4);
        draw_sprite(&middle, width, height, -0.5f);
    }
}
