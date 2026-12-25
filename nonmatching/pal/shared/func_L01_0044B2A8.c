/* cflags: @divpad -mvu0-use-vf0-vf9 */
/* PAL near miss. BYTES 85/2296 (61 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_0044B2A8 nonmatching/pal/shared/func_L01_0044B2A8.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xF0];
    s16 kind;
    u8 padF2[0xA];
    f32 phase;
    u8 pad100[0x38];
    s16 owner;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

typedef struct {
    f32 u;
    f32 v;
} Uv;

extern vu0_q D_L01_003A66D0[2];
extern vu0_q D_L01_003A66F0[2];
vu0_q *D_L01_00221680[1] = { D_L01_003A66D0 };
vu0_q *D_L01_00221684[1] = { D_L01_003A66F0 };
extern vu0_q *D_L00_00222350[2];
extern u32 *D_L00_00222354[2];
extern Uv *D_L00_00222358[2];

extern f32 func_00454158(f32);
extern f32 func_00454328(f32, f32);
extern f32 func_00475FB0(f32, f32, f32);
extern void func_0044D960(void *, s32, s32, s32);
extern void func_0044DBE0(void *, s32);
extern void func_0044DFE0(void *, s32, s32, s32);

#define put(n, color)                         \
    {                                         \
        D_L00_00222354[0][n] = color;         \
        D_L00_00222358[0][n].u = 0.0f;        \
        D_L00_00222358[0][n].v = 0.0f;        \
    }

static __inline__ void repeat(s32 n, s32 from) {
    D_L00_00222354[0][n] = D_L00_00222354[0][from];
    D_L00_00222358[0][n].u = D_L00_00222358[0][from].u;
    D_L00_00222358[0][n].v = D_L00_00222358[0][from].v;
    D_L00_00222350[0][n] = D_L00_00222350[0][from];
}

#define turn_onto(v, m, origin)                                                             \
    __extension__({                                                                         \
        const vu0_q *m_ = (m);                                                              \
        vu0_q v_ = (v), r_ = (origin);                                                      \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "+l"(acc) : "j"(m_[0]), "j"(v_));              \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m_[1]), "j"(v_));   \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m_[2]), "j"(v_));   \
        __asm__("vmaddw.xyzw %0, %0, $vf0w" : "+j"(r_) : "l"(acc));                         \
        r_;                                                                                 \
    })

/* The way behind a moby with these axes. */
static __inline__ vu0_q behind(const vu0_q *m, f32 distance) {
    return vu0_scale_xyz(m[2], vu0_float_x(-distance));
}

static __inline__ u32 pick(s32 which, u32 a, u32 b) {
    return which ? a : b;
}

/* A vector made one long. */
static __inline__ vu0_q unit_of(vu0_q v, s32 *acc) {
    vu0_normalize_sum(&v, vu0_sum_acc(vu0_mul(v, v), vu0_ones(), *acc));
    return v;
}

/* Turns the vector at `at` about an axis. A macro: the cleared vector and the word of the root of 2 are variables of the loop
 * that turns the vector, so the compiler moves both in front of it. */
#define TURN_ABOUT(at, axis, angle)                                                                                   \
    {                                                                                                                 \
        vu0_q clear, quat, unit, lanes, scaled, *out = (at), *made = &quat, from = *(at), way = *(axis);              \
        f32 turn = (angle);                                                                                           \
        s32 word, vf15;                                                                                               \
                                                                                                                      \
        unit = unit_of(way, &acc);                                                                                          \
        word = vu0_root2_word();                                                                                      \
        clear = vu0_clear();                                                       \
        lanes = vu0_c60_apart(turn * 0.5f, vf15);                                                                           \
        *made = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), clear, lanes);                                                \
        scaled = vu0_scale_by_word(quat, word);                                                                       \
        *out = vu0_spin_back_acc(from, scaled, acc);                                                                           \
    }

/* Draws the four flickering fins round a shot's tail, each a strip that fades to black. */
void func_L01_0044B2A8(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q mirror[3];
    vu0_q v;
    vu0_q axis;
    f32 length, part, size, glow;
    u32 color, edge;
    s32 i, j, k, n, acc;

    length = 1.0f;
    if (vec_z(vu0_neg_xyz(moby->basis[2])) > 0.0f) {
        length = 2.0f;
    }
    size = length * (vars->kind != 5 ? 0.3f : 0.5f);
    color = vars->kind != 5 ? 0xFF102030 : 0xFF301010;
    edge = 0x80000000;
    if (vars->kind != 5) {
        edge = 0x80000000;
    }
    if (vars->owner == -1 && vars->kind != 5) {
        if (vars->kind == 0) {
            color = 0xFF103010;
        }
    }
    glow = func_00454158(vars->phase) * 0.5f + 0.5f;
    vars->phase = func_00454328(vars->phase, 0.12566371f);
    size *= func_00475FB0(0.8f, 1.1f, glow);
    axis = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0));
    for (i = 0; i < 4; i++) {
        func_0044D960(D_L00_00222350, 1, 1, 1);
        func_0044DBE0(D_L00_00222350, 0x16);
        mirror[0] = moby->basis[0];
        mirror[1] = moby->basis[1];
        mirror[2] = moby->basis[2];
        switch (i) {
        case 2:
            mirror[1] = vu0_neg_xyz(mirror[1]);
            break;
        case 0:
            mirror[0] = vu0_neg_xyz(mirror[0]);
            break;
        }
        n = 0;
        for (j = 0; j < 2; j++) {
            v = D_L01_00221680[0][j];
            TURN_ABOUT(&v, &axis, i * 90.0f * 0.017453292f);
            put(n, color);
            D_L00_00222350[0][n] = turn_onto(v, moby->basis, moby->pos);
            n++;
            v = D_L01_00221684[0][j];
            TURN_ABOUT(&v, &axis, i * 90.0f * 0.017453292f);
            put(n, edge);
            D_L00_00222350[0][n] = turn_onto(v, moby->basis, moby->pos);
            D_L00_00222350[0][n] = vu0_add_xyz(D_L00_00222350[0][n], behind(moby->basis, size));
            n++;
        }
        for (k = 1; k >= 0; k--) {
            v = D_L01_00221680[0][k];
            TURN_ABOUT(&v, &axis, i * 90.0f * 0.017453292f);
            put(n, color);
            D_L00_00222350[0][n] = turn_onto(v, mirror, moby->pos);
            n++;
            v = D_L01_00221684[0][k];
            TURN_ABOUT(&v, &axis, i * 90.0f * 0.017453292f);
            put(n, edge);
            D_L00_00222350[0][n] = turn_onto(v, mirror, moby->pos);
            D_L00_00222350[0][n] = vu0_add_xyz(D_L00_00222350[0][n], behind(moby->basis, size));
            n++;
        }
        repeat(n, 0);
        n++;
        repeat(n, 1);
        n++;
        func_0044DFE0(D_L00_00222350, n, 1, 1);
    }
}
