/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    vu0_q rows[4];
} Matrix;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x38];
    Matrix *joint_matrices;
    u8 pad5C[0x64];
    vu0_q axes[3];
} Type1;

/* A matrix from its axes and its place. */
static __inline__ void set_rows(Matrix *m, const vu0_q *axes, vu0_q place) {
    m->rows[0] = axes[0];
    m->rows[1] = axes[1];
    m->rows[2] = axes[2];
    m->rows[3] = place;
}

/* The product of two matrices. */
static __inline__ void multiply(Matrix *out, const Matrix *a, const Matrix *m) {
    vu0_q x = a->rows[0];
    vu0_q y = a->rows[1];
    vu0_q z = a->rows[2];
    vu0_q w = a->rows[3];
    s32 acc;

    x = vu0_turn4_row(x, m->rows[0], m->rows[1], m->rows[2], m->rows[3], acc);
    y = vu0_turn4_row(y, m->rows[0], m->rows[1], m->rows[2], m->rows[3], acc);
    z = vu0_turn4_row(z, m->rows[0], m->rows[1], m->rows[2], m->rows[3], acc);
    w = vu0_turn4_row(w, m->rows[0], m->rows[1], m->rows[2], m->rows[3], acc);
    out->rows[0] = x;
    out->rows[1] = y;
    out->rows[2] = z;
    out->rows[3] = w;
}

/* The place and axes of one joint of an object in the world. */
Matrix scene_screen_get_joint_matrix(Type1 *self, s32 joint) {
    Matrix m;
    Matrix r;

    set_rows(&m, self->axes, self->position);
    multiply(&r, &self->joint_matrices[joint], &m);
    return r;
}
