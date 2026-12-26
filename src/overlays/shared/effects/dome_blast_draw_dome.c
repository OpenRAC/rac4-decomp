/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xAC - 0x21];
    void *vars;
    u8 padB0[0xBC - 0xB0];
    s16 oclass;
} Dome;

typedef struct {
    vu0_q velocity;
    u8 pad10[0x3C - 0x10];
    s16 alpha;
} DomeVars;

typedef struct {
    vu0_q rows[4];
} Matrix;

s32 blast_dome_texture = 0x17;
f32 dome_blast_dome_scale_z = 0, dome_blast_dome_scale_y = 0, dome_blast_dome_scale_x = 0;
extern f32 dome_blast_band_phase;
extern f32 math_atan2(f32, f32);
extern void func_L01_0055D050(Matrix *, s32, u32, s32, s32, f32);

typedef union {
    vu0_q saved[2];
    f32 t[2];
} Scratch;

static __inline__ f32 length_xy(vu0_q v, vu0_q *saved) {
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved);
    return vu0_read_x(root);
}

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void set_rows(Matrix *m, Vec *rot, f32 *t) {
    f32 sa, ca, sb, cb, sc, cc, ss, cs;
    s32 vf15;
    vu0_q q;

    q = vu0_call_c60(rot->x, vf15);
    t[0] = vec_x(q);
    t[1] = vec_x(__builtin_prot3w(q));
    sa = t[0];
    ca = t[1];
    q = vu0_call_c60(rot->y, vf15);
    t[0] = vec_x(q);
    t[1] = vec_x(__builtin_prot3w(q));
    sb = t[0];
    cb = t[1];
    q = vu0_call_c60(rot->z, vf15);
    t[0] = vec_x(q);
    t[1] = vec_x(__builtin_prot3w(q));
    sc = t[0];
    cc = t[1];
    ss = sa * sb;
    cs = ca * sb;
    m->rows[0] = make_row(cb * cc, cb * sc, -sb);
    m->rows[1] = make_row(cc * ss - ca * sc, ca * cc + ss * sc, cb * sa);
    m->rows[2] = make_row(cs * cc + sa * sc, -cc * sa + cs * sc, ca * cb);
    vu0_store_unit(&m->rows[3]);
}

/* Draws the dome effect of the blast, oriented along its velocity and scaled by three globals. */
void dome_blast_draw_dome(Dome *moby) {
    Matrix matrix;
    Vec angles;
    Scratch scratch;
    vu0_q pos;
    DomeVars *vars;
    vu0_q velocity;
    s32 state;

    if (moby != 0 && (state = moby->state) != 0xFE && state != 0xFD && moby->oclass == 0x2457) {
        pos = moby->pos;
        vars = (DomeVars *)moby->vars;
        velocity = vars->velocity;
        angles.x = 0.0f;
        {
            angles.y = -math_atan2(length_xy(velocity, scratch.saved), vec_z(velocity)) + -1.5707964f;
        }
        angles.z = math_atan2(vec_x(velocity), vec_y(velocity));
        angles.w = 1.0f;
        set_rows(&matrix, &angles, scratch.t);
        pos = vu0_add_xyz(pos, vu0_scale_xyz(vars->velocity, vu0_const_x(0x40A00000)));
        matrix.rows[3] = pos;
        matrix.rows[0] = vu0_scale_xyz(matrix.rows[0], vu0_load_x(dome_blast_dome_scale_x));
        matrix.rows[1] = vu0_scale_xyz(matrix.rows[1], vu0_load_x(dome_blast_dome_scale_y));
        matrix.rows[2] = vu0_scale_xyz(matrix.rows[2], vu0_load_x(dome_blast_dome_scale_z));
        dome_blast_band_phase += 0.2f;
        if (dome_blast_band_phase >= 7.0f)
            dome_blast_band_phase -= 7.0f;
        func_L01_0055D050(&matrix, blast_dome_texture, (vars->alpha * 3 << 24) | 0x008080FF, 4, 1, dome_blast_band_phase);
    }
}
