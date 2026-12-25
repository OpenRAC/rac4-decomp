/* cflags: @divpad -mvu0-use-vf0-vf12 */
/* PAL near miss. SIZE ours 1880 / disc 1872.
 * Check: python3 tools/check_func.py --version pal func_004509E0 nonmatching/pal/game/func_004509E0.c --diff */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

/* Texture coordinates of a corner. */
typedef struct {
    f32 u, v;
} TexCoord;

/* A matrix. */
typedef struct {
    vu0_q row[4];
} Matrix;

/* The camera. */
typedef struct {
    vu0_q position;
    u8 pad10[0x40 - 0x10];
    vu0_q up;
} Camera;

/* The buffers of the quads that are drawn next. */
typedef struct {
    vu0_q *points;
    u32 *colors;
} Buffers;

extern Buffers D_00221370;
extern TexCoord *D_L00_00222358;
extern Camera D_00229CC0;

extern void func_0044D960(void *, s32, s32, s32);
extern void func_0044DBE0(void *, s32);
extern void func_0044DFE0(void *, s32, s32, s32);
extern void func_0044E090(void *, s32, const void *, const void *, const void *, s32, s32);
extern void func_004FF1E8(vu0_q *, f32);
extern void func_004FF228(vu0_q *, f32);

/* A row of the matrix that vu0_quat_rows left in vf27 to vf29, turned by the rows x, y and z. */
#define quat_row_by(row, x, y, z, state, acc)                                                         \
    __extension__({                                                                                   \
        vu0_q r_;                                                                                     \
        __asm__("vmulax.xyzw ACC, %1, $vf" #row "x" : "=l"(acc) : "j"(x), "h"(state));                \
        __asm__("vmadday.xyzw ACC, %2, $vf" #row "y" : "=l"(acc) : "0"(acc), "j"(y), "h"(state));     \
        __asm__("vmaddz.xyzw %0, %2, $vf" #row "z" : "=j"(r_) : "l"(acc), "j"(z), "h"(state));        \
        r_;                                                                                           \
    })

/* Turns a matrix about its own x axis. */
static __inline__ void turn_axis(vu0_q *m, s32 axis, f32 angle) {
    vu0_q rot[4];
    vu0_q word, quat;
    vu0_q x = m[0], y = m[1], z = m[2];
    s32 state, acc;

    vu0_store_unit(&rot[3]);
    quat = vu0_axis_turn(axis, vu0_word(angle * 0.5f), word);
    __asm__("vmove.xyzw $vf15, %1" : "=h"(state) : "j"(quat) : "vf15");
    vu0_axis_done(word);
    __asm__("vcallms 0xD28\n\tvnop" : "=h"(state), "=l"(acc) : "0"(state) : "vf27", "vf28", "vf29");
    __asm__("sqc2 $vf27, %0" : "=m"(rot[0]) : "h"(state));
    __asm__("sqc2 $vf28, %0" : "=m"(rot[1]) : "h"(state), "m"(rot[0]));
    __asm__("sqc2 $vf29, %0" : "=m"(rot[2]) : "h"(state), "m"(rot[1]));
    m[0] = quat_row_by(27, x, y, z, state, acc);
    m[1] = quat_row_by(28, x, y, z, state, acc);
    m[2] = quat_row_by(29, x, y, z, state, acc);
}

/* A point by a matrix. */
static __inline__ vu0_q place_by(vu0_q v, Matrix m) {
    vu0_q saved[1];

    saved[0] = vu0_turn4(v, m.row);
    return saved[0];
}

/* A point by a matrix. */
static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q saved[1];

    saved[0] = vu0_turn4(v, m);
    return saved[0];
}

/* A vector of length 1. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* A vector times a scale. */
static __inline__ vu0_q scaled(vu0_q v, const vu0_q *scale) {
    return vu0_scale_xyz(v, *scale);
}

/* A point moved on. */
static __inline__ vu0_q moved(vu0_q v, const vu0_q *way) {
    return vu0_add_xyz(v, *way);
}

static __inline__ void put_yz(TexCoord *to, vu0_q v) {
    *to = *(TexCoord *)((f32 *)&v + 1);
}

#define CORNER(spoke)                                \
    {                                                \
        vu0_q spot, second, way;                     \
        {                                            \
            *points = place_by(spoke, m);            \
        }                                            \
        points++;                                    \
        *colors = 0x80808080;                        \
        *tints = color;                              \
        colors++;                                    \
        tints++;                                     \
        way = scaled(spoke, &half);                  \
        spot = moved(way, &centre);                  \
        put_yz(spots, spot);                         \
        second = turned(way, ring);                  \
        put_yz(others, second);                      \
        spots++;                                     \
        others++;                                    \
    }

/* Draws a disc that faces the camera, once in each of two textures: the second is turned and has a colour of its own. */
void func_004509E0(void *unused, const vu0_q *place, s32 texture, s32 tint, u32 color, f32 size, f32 zoom, f32 unused2,
                   f32 angle, f32 spin, f32 depth, s32 add) {
    vu0_q step[3];
    Matrix m;

    {
        vu0_q spot = *place;
        vu0_q up = D_00229CC0.up;
        vu0_q x = unit(vu0_sub_xyz(D_00229CC0.position, spot));
        vu0_q side;
        s32 acc;

        side = unit(vu0_cross_acc(x, up, x, acc));
        m.row[1] = side;
        m.row[2] = vu0_cross_acc(side, x, side, acc);
        m.row[0] = x;
        m.row[3] = spot;
    }
    func_004FF228(step, -0.3926991f);
    if (angle != 0.0f) {
        turn_axis(m.row, 0, angle);
    }
    {
        vu0_q ring[4];
        vu0_q half = vu0_float_here(1.0f / zoom * 0.5f);
        vu0_q wide = vu0_float_here(size);
        vu0_q ones = vu0_pair_const_q(0x3F800000, 0x3F800000);
        vu0_q flip = vu0_lower_pair(ones, vu0_pair_const_q(0x3F800000, 0xBF800000));
        vu0_q spoke = vu0_join(vu0_pair_const_q(0, 0), ones);
        vu0_q near = vu0_pair_const_q(0, 0x3F000000);
        vu0_q centre = vu0_join(near, vu0_pair_const_q(0x3F000000, 0x3F800000));
        vu0_q ahead = vu0_scale_xyz(m.row[0], vu0_float_here(depth));
        vu0_q *points;
        u32 *colors, *tints;
        TexCoord *spots, *others;
        s32 i;

        m.row[3] = vu0_add_xyz(m.row[3], ahead);
        m.row[1] = vu0_scale_xyz(m.row[1], wide);
        m.row[2] = vu0_scale_xyz(m.row[2], wide);
        func_004FF1E8(ring, spin);
        ring[3] = centre;
        points = D_00221370.points;
        spots = D_L00_00222358;
        colors = D_00221370.colors;
        tints = colors + 32;
        others = spots + 32;
        CORNER(spoke);
        spoke = vu0_turn_self(spoke, step);
        for (i = 0; i < 7; i++) {
            vu0_q other;

            CORNER(spoke);
            other = vu0_mul_xyz(spoke, vu0_from_quad(flip));
            CORNER(other);
            spoke = vu0_turn_self(spoke, step);
        }
        CORNER(spoke);
    }
    func_0044DBE0(&D_00221370, texture);
    func_0044D960(&D_00221370, 8, 2, 1);
    func_0044DFE0(&D_00221370, 16, 1, 1);
    func_0044DBE0(&D_00221370, tint);
    if (add) {
        func_0044D960(&D_00221370, 10, 1, 1);
    } else {
        func_0044D960(&D_00221370, 9, 1, 1);
    }
    func_0044E090(&D_00221370, 16, D_00221370.points, D_00221370.colors + 32, D_L00_00222358 + 32, 1, 1);
}
