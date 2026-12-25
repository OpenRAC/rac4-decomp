/* cflags: -mvu0-use-vf0-vf9 @divpad */
/* PAL near miss. SIZE ours 7056 / disc 7240.
 * Check: python3 tools/check_func.py --version pal func_L01_00442B18 nonmatching/pal/shared/func_L01_00442B18.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 time, alpha, streak_alpha, size, streak_len, streak_width;
} Key;

typedef struct {
    s32 joint;
    f32 length;
    f32 size;
    s16 life;
    u8 flip;
    u8 timer;
    union { struct { u32 head, streak; } c; u64 both; } color;
    f32 angle;
    u8 orient;
    u8 trail;
    u8 pad1E;
    u8 trail_orient;
    s32 trail_joint;
    f32 trail_length;
    f32 trail_size;
    f32 trail_angle;
    u32 trail_color;
    u32 trail_streak_color;
    f32 trail_time;
    f32 trail_step;
    vu0_q offset;
    vu0_q dir;
    vu0_q trail_offset;
    vu0_q trail_dir;
} Vars;

typedef struct Moby Moby;
struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x10];
    u8 drawn;
    u8 pad32[0x38];
    u16 age;
    u8 pad6C[0x40];
    Vars *vars;
    u8 padB0[8];
    Moby *parent;
    u8 padBC[4];
    vu0_q basis[3];
};

typedef struct { f32 u, v; } St;
typedef struct { vu0_q side; u8 pad[0x460]; } Camera;

/* Fade of the trail's brightness and size, then width, length and depth of the glow, then length, width and lift of the streak. */
f32 D_L01_00221628 = 0.25f;
f32 D_L01_0022162C = 0.5f;
f32 D_L01_00221630 = 1.0f;
f32 D_L01_00221634 = 0.1f;
f32 D_L01_00221638 = 0.1f;
f32 D_L01_0022163C = 8.0f;
f32 D_L01_00221640 = 1.0f;
f32 D_L01_00221644 = 0.1f;

extern vu0_q *D_L00_00222350;
extern u32 *D_L00_00222354;
extern St *D_L00_00222358;
extern u8 *D_002214F4;
extern s32 D_0021DE40;
extern s32 D_0021DE24;
extern vu0_q D_L00_0022CAC0[];
extern Camera D_L01_00230550[];
extern Key D_L01_003A6578[];
extern Key D_L01_003A6620[];
extern vu0_q D_003CFFF0[];
extern u8 D_004B1210[];

extern void func_0046C6B0(void *);
extern void func_0046D160(void *, s32, vu0_q *);
extern void func_0044D960(void *, s32, s32, s32);
extern void func_0044DBE0(void *, s32);
extern void func_0044E158(void *, s32);
extern void func_00453F30(void *, const void *, u32);
extern u32 func_00454480(u32, u32, f32);
extern f32 func_00475FB0(f32, f32, f32);

static __inline__ u8 *entry(u8 *table, s32 i) {
    return table + i * 0x20;
}

static __inline__ f32 noise(s32 seed)
{
    s32 h = seed ^ (seed << 13);

    return 1.0f - (f32)((h * (h * h * 0x3D73 + 0xC0AE5) + 0x5208DD0D) & 0x7FFFFFFF) * 9.31322575e-10f;
}

/* v through the four columns of m. */
static __inline__ vu0_q transform(vu0_q v, const vu0_q *m) {
    vu0_q r;
    vu0_q acc[1];

    __asm__("vmulax.xyzw ACC, %1, %2x" : "=m"(acc[0]) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyzw ACC, %1, %2y" : "=m"(acc[0]) : "j"(m[1]), "j"(v), "m"(acc[0]));
    __asm__("vmaddaz.xyzw ACC, %1, %2z" : "=m"(acc[0]) : "j"(m[2]), "j"(v), "m"(acc[0]));
    __asm__("vmaddw.xyzw %0, %1, %2w" : "=j"(r) : "j"(m[3]), "j"(v), "m"(acc[0]));
    acc[0] = r;
    return r;
}

/*H*/
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    vu0_q acc[1];

    __asm__("vopmula.xyz ACC, %1, %2" : "=m"(acc[0]) : "j"(a), "j"(b));
    __asm__("vopmsub.xyz %0, %0, %1" : "+j"(b) : "j"(a), "m"(acc[0]));
    return b;
}

/* The same with the result in a vector of its own. */
static __inline__ vu0_q cross_new(vu0_q a, vu0_q b) {
    vu0_q r;
    vu0_q acc[1];

    __asm__("vopmula.xyz ACC, %1, %2" : "=m"(acc[0]) : "j"(a), "j"(b));
    __asm__("vopmsub.xyz %0, %3, %2" : "=j"(r) : "0"(b), "j"(a), "j"(b), "m"(acc[0]));
    return r;
}

static __inline__ vu0_q z_axis(void) {
    vu0_q v;
    vu0_q r[1];

    v = vu0_rotated_axis();
    r[0] = v;
    return v;
}

/* v scaled to a length; a zero vector stays zero. */
static __inline__ void normalize(vu0_q *v) {
    vu0_q product, sum, r;
    vu0_q saved[2];
    vu0_q *unit = v;
    s32 bits;

    product = vu0_square(*v);
    __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[1]) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(vu0_ones()), "j"(product), "m"(saved[1]));
    __asm__("qmfc2 %0, %1" : "=r"(bits) : "j"(sum));
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=m"(saved[1]) : "j"(sum), "m"(saved[0]), "r"(bits));
    if (bits) {
        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r));
        *unit = r;
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r));
        *v = r;
        saved[1] = r;
    }
}

static __inline__ vu0_q sin_cos(f32 angle) {
    vu0_q pair;
    vu0_q busy[1];

    __asm__("qmtc2.ni %1, $vf15" : "=m"(busy[0]) : "r"(vu0_word(angle)) : "vf15");
    __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(pair) : "m"(busy[0]) : "vf15");
    return pair;
}

/* Turns v by the quaternion q, scaled by the square root of two here. */
static __inline__ vu0_q turn(vu0_q v, vu0_q q) {
    vu0_q t;
    vu0_q acc[1];
    q = vu0_scale(q, vu0_root2_x());
    __asm__("vopmula.xyz ACC, %1, %2" : "=m"(acc[0]) : "j"(q), "j"(v));
    __asm__("vmaddaw.xyz ACC, %1, %2w" : "=m"(acc[0]) : "j"(v), "j"(q), "m"(acc[0]));
    __asm__("vopmsub.xyz %0, %1, %2" : "=j"(t) : "j"(v), "j"(q), "m"(acc[0]));
    __asm__("vopmula.xyz ACC, %1, %2" : "=m"(acc[0]) : "j"(q), "j"(t));
    __asm__("vmaddaw.xyz ACC, %1, $vf0w" : "=m"(acc[0]) : "j"(v), "m"(acc[0]));
    __asm__("vopmsub.xyz %0, %1, %2" : "+j"(v) : "j"(t), "j"(q), "m"(acc[0]));
    return v;
}

/* The rotation by an angle about an axis, from the sine and cosine of half of it. */
static __inline__ vu0_q axis_turn(vu0_q axis, vu0_q pair) {
    vu0_q q;

    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(q) : "j"(axis), "j"(pair));
    return vu0_sub_y_w(q, vu0_clear(), pair);
}

/* A quad facing the camera, turned by an angle, moved towards the camera by depth. */
static __inline__ void billboard(vu0_q *position, f32 angle, f32 width, f32 height, f32 depth) {
    vu0_q m[4];
    vu0_q dir, side, up, pair, q, end;
    s32 i;

    dir = vu0_sub_xyz(D_L00_0022CAC0[0], *position);
    normalize(&dir);
    pair = sin_cos(angle * 0.5f);
    side = cross(D_L01_00230550[D_0021DE24].side, dir);
    up = cross(dir, side);
    q = axis_turn(dir, pair);
    dir = turn(dir, q);
    side = turn(side, q);
    up = turn(up, q);
    side = vu0_resize_copy(side, width);
    up = vu0_resize_copy(up, height);
    end = vu0_add_xyz(vu0_resize_copy(dir, depth), *position);
    __asm__("vmove.w %0, $vf0" : "+j"(end));
    m[0] = dir;
    m[1] = side;
    m[2] = up;
    m[3] = end;
    for (i = 0; i < 4; i++) {
        D_L00_00222350[i] = transform(D_003CFFF0[i], m);
    }
    func_0044E158(&D_L00_00222350, 1);
}

/* A quad between two points, width across the view, lifted towards the camera. */
static __inline__ void streak(vu0_q *start, vu0_q *end, f32 width, f32 lift) {
    vu0_q view, side, sum, diff;

    view = vu0_sub_xyz(D_L00_0022CAC0[0], *start);
    side = cross_new(view, vu0_sub_xyz(*end, *start));
    side = vu0_resize(side, width);
    view = vu0_resize_copy(view, -lift);
    sum = vu0_add_xyz(side, view);
    diff = vu0_sub_xyz(view, side);
    D_L00_00222350[0] = vu0_add_xyz(*start, sum);
    D_L00_00222350[1] = vu0_add_xyz(*start, diff);
    D_L00_00222350[2] = vu0_add_xyz(*end, sum);
    D_L00_00222350[3] = vu0_add_xyz(*end, diff);
    func_0044E158(&D_L00_00222350, 1);
}

static __inline__ void set_colors(u32 color) {
    D_L00_00222354[0] = color;
    D_L00_00222354[1] = color;
    D_L00_00222354[2] = color;
    D_L00_00222354[3] = color;
}

static __inline__ u32 brighten(u32 color, f32 k) {
    u32 r = color & 0xFF000000;
    s32 i;

    for (i = 0; i < 3; i++) {
        s32 c = (s32)(color & (0xFF << (i * 8))) >> (i * 8);

        c = (s32)((f32)c * k);
        if (c >= 0x100) {
            c = 0xFF;
        }
        r |= c << (i * 8);
    }
    return r;
}

/* The basis of a shot: its direction, then two normals, from the parent's up axis or the z axis. */
#define ORIENT(row, parent, dir)                     \
    {                                                \
        row[0] = dir;                                \
        if (parent != 0) {                           \
            row[1] = cross(parent->basis[2], dir);   \
        } else {                                     \
            row[1] = cross(z_axis(), dir);           \
        }                                            \
        normalize(&row[1]);                          \
        row[2] = cross(row[0], row[1]);              \
        normalize(&row[2]);                          \
    }

static __inline__ void copy_basis(vu0_q *to, const vu0_q *from) {
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
}

static __inline__ void copy_matrix(vu0_q *to, const vu0_q *from) {
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
    to[3] = from[3];
}

/* Draws a shot's glow: the head, the streak and the fading trail behind it. */
void func_L01_00442B18(Moby *moby)
{
    Vars *vars;
    Key *k0, *k1;
    f32 t, frac;
    vu0_q end;
    s32 seed;

    if (moby == 0) {
        return;
    }
    if (moby->state == 0xFE) {
        return;
    }
    if (moby->state == 0xFD) {
        return;
    }
    if (moby->parent != 0) {
        if (moby->parent->state == 0xFE) {
            return;
        }
        if (moby->parent->state == 0xFD) {
            return;
        }
    }
    if (moby->parent->drawn == 0) {
        return;
    }
    vars = moby->vars;
    k0 = 0;
    k1 = 0;
    seed = D_0021DE40 * (((u8 *)moby - D_002214F4) >> 8);
    t = (f32)moby->age / (f32)vars->life;
    frac = 0.0f;
    if (vars->color.both != 0) {
        s32 i = 0;

        while (D_L01_003A6578[i + 1].time < t) {
            i++;
        }
        k0 = &D_L01_003A6578[i];
        k1 = &D_L01_003A6578[i + 1];
        frac = (t - k0->time) / (k1->time - k0->time);
        if (vars->joint >= 0) {
            vu0_q m[4];

            if (moby->parent == 0 || moby->parent->state == 0xFE || moby->parent->state == 0xFD) {
                func_0046C6B0(moby);
                return;
            }
            func_0046D160(moby->parent, vars->joint, m);
            moby->pos = transform(vars->offset, m);
            if (vars->orient) {
                vu0_q dir;

                dir = transform(vars->dir, m);

                ORIENT(moby->basis, moby->parent, dir);
            } else {
                copy_basis(moby->basis, m);
            }
        }
    }
    func_0044D960(&D_L00_00222350, 0, 1, 1);
    if (vars->color.c.head != 0) {
        f32 size, width, len, depth, alpha;
        u32 color;

        size = func_00475FB0(k0->size, k1->size, frac);
        width = D_L01_00221630 * vars->size * size;
        len = D_L01_00221634 * vars->size;
        depth = D_L01_00221638 * vars->size;
        alpha = func_00475FB0(k0->alpha, k1->alpha, frac);
        if (1.0f < alpha) {
            color = brighten(vars->color.c.head, alpha);
        } else {
            color = func_00454480(vars->color.c.head & 0xFF000000, vars->color.c.head, alpha);
        }
        set_colors(color);
        func_0044DBE0(&D_L00_00222350, 0x41);
        func_00453F30(D_L00_00222358, entry(D_004B1210, 3), 0x20);
        end = vu0_add_xyz(moby->pos, vu0_scale_xyz(moby->basis[0], vu0_float_x(len)));
        billboard(&end, vars->angle, width, width, depth);
        {
            f32 w1, w2, a;

            w1 = width * (noise(seed++) * 0.45f + 0.5f);
            w2 = width * (noise(seed++) * 0.45f + 0.5f);
            a = noise(seed++) * 3.14159274f;
            billboard(&end, a, w1, w2, depth);
        }
    }
    if (vars->color.c.streak != 0) {
        f32 len, width, lift, alpha;
        u32 color;

        len = D_L01_0022163C * vars->length * func_00475FB0(k0->streak_len, k1->streak_len, frac);
        width = D_L01_00221640 * vars->size * func_00475FB0(k0->streak_width, k1->streak_width, frac);
        lift = D_L01_00221644 * vars->size;
        alpha = func_00475FB0(k0->streak_alpha, k1->streak_alpha, frac);
        if (1.0f < alpha) {
            color = brighten(vars->color.c.streak, alpha);
        } else {
            color = func_00454480(vars->color.c.streak & 0xFF000000, vars->color.c.streak, alpha);
        }
        set_colors(color);
        func_0044DBE0(&D_L00_00222350, 0x3F);
        if (vars->flip) {
            func_00453F30(D_L00_00222358, entry(D_004B1210, 4), 0x20);
        } else {
            func_00453F30(D_L00_00222358, entry(D_004B1210, 3), 0x20);
        }
        end = vu0_add_xyz(moby->pos, vu0_scale_xyz(moby->basis[0], vu0_float_x(len)));
        streak(&moby->pos, &end, width, lift);
    }
    if (vars->trail) {
        vu0_q m[4];
        f32 fade, fade2;
        f32 s;
        s32 i;

        fade = func_00475FB0(1.0f, D_L01_00221628, t);
        fade2 = func_00475FB0(1.0f, D_L01_0022162C, t);
        if (vars->trail_joint >= 0) {
            vu0_q pm[4];

            func_0046D160(moby->parent, vars->trail_joint, pm);
            m[3] = transform(vars->trail_offset, pm);
            if (vars->trail_orient) {
                vu0_q dir;

                dir = transform(vars->trail_dir, pm);

                ORIENT(m, moby->parent, dir);
            } else {
                copy_matrix(m, pm);
            }
        } else {
            copy_basis(m, moby->basis);
            vu0_store_axis(&m[3]);
            m[3] = vars->trail_offset;
        }
        i = 0;
        for (s = 0.0f; s < t && s + vars->trail_time < 1.0f; s += vars->trail_step) {
            f32 age, f, size, width, len, depth, alpha;
            s32 n;
            s32 odd;
            u32 color;

            odd = i++ & 1;
            if (s + vars->trail_time < t) {
                continue;
            }
            age = (t - s) / vars->trail_time;
            n = 0;
            while (D_L01_003A6620[n + 1].time < age) {
                n++;
            }
            k0 = &D_L01_003A6620[n];
            k1 = &D_L01_003A6620[n + 1];
            f = (age - k0->time) / (k1->time - k0->time);
            size = func_00475FB0(k0->size, k1->size, f);
            width = D_L01_00221630 * vars->trail_size * size * fade2;
            len = D_L01_00221634 * vars->trail_size * fade2;
            depth = D_L01_00221638 * vars->trail_size * fade2;
            alpha = func_00475FB0(k0->alpha, k1->alpha, f);
            color = func_00454480(vars->trail_color & 0xFF000000, vars->trail_color, alpha * fade);
            set_colors(color);
            func_0044DBE0(&D_L00_00222350, 0x41);
            func_00453F30(D_L00_00222358, entry(D_004B1210, 3), 0x20);
            end = vu0_add_xyz(m[3], vu0_scale_xyz(m[0], vu0_float_x(len)));
            billboard(&end, vars->trail_angle, width, width, depth);
            {
                f32 w1, w2, a;

                w1 = width * (noise(seed++) * 0.45f + 0.5f);
                w2 = width * (noise(seed++) * 0.45f + 0.5f);
                a = noise(seed++) * 3.14159274f;
                billboard(&end, a, w1, w2, depth);
            }
            {
                f32 slen, swidth, lift;

                slen = D_L01_0022163C * vars->trail_length * func_00475FB0(k0->streak_len, k1->streak_len, f) * fade2;
                swidth = D_L01_00221640 * vars->trail_size * func_00475FB0(k0->streak_width, k1->streak_width, f) * fade2;
                lift = D_L01_00221644 * vars->trail_size * fade2;
                alpha = func_00475FB0(k0->streak_alpha, k1->streak_alpha, f);
                color = func_00454480(vars->trail_streak_color & 0xFF000000, vars->trail_streak_color, alpha * fade);
                set_colors(color);
                func_0044DBE0(&D_L00_00222350, 0x3F);
                if (odd & 0xFF) {
                    func_00453F30(D_L00_00222358, entry(D_004B1210, 4), 0x20);
                } else {
                    func_00453F30(D_L00_00222358, entry(D_004B1210, 3), 0x20);
                }
                end = vu0_add_xyz(m[3], vu0_scale_xyz(m[0], vu0_float_x(slen)));
                streak(&m[3], &end, swidth, lift);
            }
        }
    }
}
