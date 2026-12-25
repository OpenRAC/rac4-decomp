/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q f0[4];
} Matrix;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x38];
    Matrix *f58;
    u8 pad5C[0x64];
    vu0_q fC0[3];
} Type1;

/* A matrix from its axes and its place. */
static __inline__ void set_rows(Matrix *m, const vu0_q *axes, vu0_q place) {
    m->f0[0] = axes[0];
    m->f0[1] = axes[1];
    m->f0[2] = axes[2];
    m->f0[3] = place;
}

/* The product of two matrices. */
static __inline__ void multiply(Matrix *out, const Matrix *a, const Matrix *m) {
    vu0_q x = a->f0[0];
    vu0_q y = a->f0[1];
    vu0_q z = a->f0[2];
    vu0_q w = a->f0[3];
    s32 acc;

    x = vu0_turn4_row(x, m->f0[0], m->f0[1], m->f0[2], m->f0[3], acc);
    y = vu0_turn4_row(y, m->f0[0], m->f0[1], m->f0[2], m->f0[3], acc);
    z = vu0_turn4_row(z, m->f0[0], m->f0[1], m->f0[2], m->f0[3], acc);
    w = vu0_turn4_row(w, m->f0[0], m->f0[1], m->f0[2], m->f0[3], acc);
    out->f0[0] = x;
    out->f0[1] = y;
    out->f0[2] = z;
    out->f0[3] = w;
}

/* The place and axes of one joint of an object in the world. */
Matrix func_L00_005E0FE0(Type1 *self, s32 joint) {
    Matrix m;
    Matrix r;

    set_rows(&m, self->fC0, self->f10);
    multiply(&r, &self->f58[joint], &m);
    return r;
}
