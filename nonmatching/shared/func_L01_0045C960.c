/* Not matching yet: SIZE ours 2908 / disc 2940 (tools/try_func.py func_L01_0045C960 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Holder;

typedef struct {
    u8 pad000[0x5F0];
    Holder *f5F0;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x32 - 0x20];
    s16 f32_;
    u8 pad34[0xAC - 0x34];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
} Key;

typedef struct {
    vu0_q position;
    u8 pad10[0x470 - 0x10];
} View;

typedef struct {
    vu0_q rows[4];
    u8 pad40[0x470 - 0x40];
} Axes;

/* The points of the blade's edge, in the space of its bone. */
extern vu0_q D_0021C8C0[];
vu0_q *D_002217A8 = D_0021C8C0;

extern vu0_q *D_00222B10;
extern struct {
    s32 *colors;
    void *texcoords;
} D_00222B14;
extern s32 D_00222B28[2];
extern s32 D_0021DDB8;
extern s32 D_0021DD9C;
extern vu0_q D_002301C0;
extern Axes D_00230450[];
extern Key D_003A6C60[];
extern vu0_q D_003AC880[];
extern u8 D_003AC8C0[];

extern s32 func_00452D98(void *, vu0_q *, f32, f32);
extern void func_0046C978(Moby *, s32, vu0_q *);
extern void func_0046C880(void *, s32, vu0_q *);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_00453718(void *, const void *, u32);
extern void func_0044DAB0(void *, s32);
extern s32 func_00453C68(s32, s32, f32);
extern f32 func_004756D0(f32, f32, f32);
extern f32 func_004725D8(f32, f32);

/* Entry i of a table of texture coordinates. */
static __inline__ const u8 *entry(const u8 *table, s32 i) {
    return table + i * 0x20;
}

/* Length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* The four corners' colour. */
static __inline__ void set_colors(s32 color) {
    D_00222B14.colors[0] = color;
    D_00222B14.colors[1] = color;
    D_00222B14.colors[2] = color;
    D_00222B14.colors[3] = color;
}

/* Cross product of a and b with the caller's ACC variable; w comes from old. */
static __inline__ vu0_q cross(vu0_q old, vu0_q a, vu0_q b, s32 *acc) {
    old = vu0_cross_acc(old, a, b, *acc);
    return old;
}

/* The way from one point to another. */
static __inline__ vu0_q offset_a(const vu0_q *to, const vu0_q *from) {
    return vu0_sub_xyz(*to, *from);
}
static __inline__ vu0_q offset_b(const vu0_q *from, const vu0_q *to) {
    vu0_q start = *from;
    return vu0_sub_xyz(*to, start);
}
static __inline__ vu0_q offset_c(const vu0_q *to, vu0_q from) {
    return vu0_sub_xyz(*to, from);
}
static __inline__ vu0_q offset_d(vu0_q from, const vu0_q *to) {
    return vu0_sub_xyz(*to, from);
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* A row of a view's matrix. */
static __inline__ const vu0_q *facing(const Axes *axes, s32 i) {
    return axes[i].rows;
}

/* Makes the matrix of a sprite that faces the camera: axes and centre. eye is the line of sight, then the centre. */
static __inline__ void place(const vu0_q *at, f32 width, f32 height, f32 depth, vu0_q *m) {
    vu0_q eye, row, view, side, up, right, high, base;
    s32 acc;

    eye = vu0_sub_xyz(D_002301C0, *at);
    row = D_00230450[D_0021DD9C].rows[0];
    view = eye;
    side = cross(view, row, view, &acc);
    up = cross(side, view, side, &acc);
    vu0_resize_into(right, side, width);
    vu0_resize_into(high, up, height);
    vu0_resize_into(base, eye, depth);
    base = vu0_add_xyz(base, *at);
    base = vu0_set_w(base, vu0_w_const(0x3F80));
    set_rows(m, view, right, high, base);
}

/* A corner turned by the four rows of a sheet. */
static __inline__ void turn(vu0_q *out, vu0_q v, vu0_q first, const vu0_q *rows) {
    vu0_q turned[1];
    s32 acc;

    turned[0] = vu0_turn4_row(v, first, rows[1], rows[2], rows[3], acc);
    *out = turned[0];
}

/* A corner of a sheet of one by one. */
static __inline__ vu0_q corner(s32 index) {
    return D_003AC880[index];
}

/* v turned and moved by the four rows of m. */
static __inline__ vu0_q turn_point(vu0_q v, const vu0_q *m) {
    vu0_q r;

    __asm__("vmulax.xyzw ACC, %1, %0x" : "+j"(v) : "j"(m[0]));
    __asm__("vmadday.xyzw ACC, %1, %0y" : "+j"(v) : "j"(m[1]));
    __asm__("vmaddaz.xyzw ACC, %1, %0z" : "+j"(v) : "j"(m[2]));
    __asm__("vmaddw.xyzw %0, %1, %2w" : "=j"(r) : "j"(m[3]), "j"(v));
    return r;
}

/* The point at v turned and moved by m. */
static __inline__ void put_at(vu0_q *out, const vu0_q *v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = turn_point(*v, m);
    *out = r[0];
}

/* Draws a sprite that faces the camera. */
static __inline__ void draw_sprite(const vu0_q *at, f32 width, f32 height, f32 depth) {
    vu0_q m[4];
    vu0_q *rows = m;
    s32 i;

    place(at, width, height, depth, rows);
    for (i = 0; i < 4; i++) {
        const vu0_q *row = m;

        turn(&D_00222B10[i], corner(i), row[0], row);
    }
    func_0044DAB0(&D_00222B10, 1);
}

/* v at another length, or 0 where it has none; the caller's two slots hold the sum. */
static __inline__ vu0_q resized(vu0_q v, f32 length, vu0_q *saved) {
    vu0_q r, product, scale, sum, weight;
    s32 bits, state, word;

    r = v;
    weight = vu0_ones();
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));
    product = vu0_mul(r, r);
    sum = vu0_sum_lo_xyz(product, weight);
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(state) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(state));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

/* Draws a strip between two points, turned to the camera. */
static __inline__ void draw_strip(const vu0_q *from, const vu0_q *to, f32 width, f32 depth) {
    vu0_q view, way, side, across, a, b;
    s32 acc;
    vu0_q saved[2];

    view = offset_d(*from, &D_002301C0);
    way = vu0_sub_xyz(*to, *from);
    a = resized(vu0_cross_xyz(way, view, way), width, saved);
    side = a;
    b = resized(view, -depth, saved);
    a = vu0_add_xyz(side, b);
    b = vu0_sub_xyz(b, side);
    D_00222B10[0] = vu0_add_xyz(*from, a);
    D_00222B10[1] = vu0_add_xyz(*from, b);
    D_00222B10[2] = vu0_add_xyz(*to, a);
    D_00222B10[3] = vu0_add_xyz(*to, b);

    func_0044DAB0(&D_00222B10, 1);
}

/* A point below another one along the third row of a matrix. */
static __inline__ vu0_q below(vu0_q from, const vu0_q *axes, vu0_q length) {
    return vu0_sub_xyz(from, vu0_scale_xyz(axes[2], length));
}

/* Copies the texture coordinates of the one or the other end of the strip. */
static __inline__ void set_texture(const u8 *table, u8 odd) {
    if (odd) {
        func_00453718(D_00222B14.texcoords, entry(table, 4), 0x20);
    } else {
        func_00453718(D_00222B14.texcoords, entry(table, 3), 0x20);
    }
}

/* Draws the glowing edges of an object's two blades, the flares at their roots and those of its holder. */
void func_L01_0045C960(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q base;
    vu0_q tip;
    vu0_q point;
    f32 range, distance, fade, near;
    s32 i, j, color;

    if (func_00452D98(D_00222B28, &vars->f5F0->position, moby->f32_, 4.0f) == -1) {
        return;
    }
    distance = length_of(vu0_sub_xyz(moby->position, D_002301C0));
    range = moby->f32_;
    near = range - 10.0f;
    if (distance < near) {
        fade = 1.0f;
    } else {
        if (distance > range - 0.0f) {
            return;
        }
        fade = 1.0f - (distance - near) / 10.0f;
    }
    for (i = 0; i < 2; i++) {
        s32 k = 0;
        s32 n = 0;
        f32 at, width, height;

        func_0046C978(moby, i + 1, &base);
        at = (D_0021DDB8 + i * 4) % 16 * 0.125f;
        base = below(base, moby->basis, vu0_const_x(0x3E4CCCCD));
        if (at > 1.0f) {
            at -= 1.0f;
            n = 1;
        }
        at *= 0.7f;
        func_0044D538(&D_00222B10, 0x3F);
        func_0044D2B8(&D_00222B10, 0, 1, 1);
        while (at < 1.0f) {
            f32 part, length, size;
            const u8 *table = D_003AC8C0;
            s32 odd = n & 1;
            const Key *key, *next;

            while (D_003A6C60[k + 1].f0 < at) {
                k++;
            }
            key = &D_003A6C60[k];
            next = &D_003A6C60[k + 1];
            part = (at - key->f0) / (next->f0 - key->f0);
            length = func_004756D0(key->f8, next->f8, part) * 3.0f;
            size = func_004756D0(key->fC, next->fC, part) * 1.25f;
            color = func_00453C68(0x80000000, 0x80204080, func_004756D0(key->f4, next->f4, part) * fade);
            set_colors(color);
            set_texture(table, odd);
            tip = below(base, moby->basis, vu0_float_x(length));
            draw_strip(&base, &tip, size, 0.1f);
            n++;
            at += 0.7f;
        }
        height = 0.8f;
        color = ((s32)(func_004725D8(32.0f, 64.0f) * fade) << 24) + 0x102040;
        at = func_004725D8(height, 1.0f);
        height = func_004725D8(height, 1.0f);
        point = below(base, moby->basis, vu0_float_x(height + -0.3f));
        func_0044D538(&D_00222B10, 0xC);
        set_colors(color);
        func_00453718(D_00222B14.texcoords, entry(D_003AC8C0, 4), 0x20);
        draw_sprite(&point, at, height, -0.5f);
    }
    {
        vu0_q bone[4];

        func_0046C880(vars->f5F0, 8, bone);
        func_0044D538(&D_00222B10, 0xB);
        func_0044D2B8(&D_00222B10, 0, 1, 1);
        color = func_00453C68(0x80000000, 0x80102040, fade);
        set_colors(color);
        func_00453718(D_00222B14.texcoords, entry(D_003AC8C0, 4), 0x20);
        for (j = 0; j < 6; j++) {
            put_at(&point, &D_002217A8[j], bone);
            draw_sprite(&point, 0.4f, 0.3f, 0.1f);
        }
    }
}
