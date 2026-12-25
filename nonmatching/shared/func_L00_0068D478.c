/* Not matching yet: SIZE ours 1300 / disc 1316 (tools/try_func.py func_L00_0068D478 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf7 -fno-strict-aliasing */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x, y;
} Vec2;

typedef struct {
    f32 v[3];
} Row;

/* The settings of the listeners' waves; two of each. */
typedef struct {
    u8 pad00[0x68];
    u16 f68;
    u8 pad6A[2];
    f32 f6C[2][3];
    f32 f84[2];
    u8 pad8C[0xC];
    f32 f98[2][3];
    f32 fB0[2][3];
    f32 fC8[2][2];
} Settings;

extern s32 D_0021DDB8;
/* The settings in use; each level that shares this code keeps its own pointer here. */
Settings *D_002202F8[1] = { 0 };
extern s32 D_00223060[2];
extern f32 D_002230A8[2];
extern f32 D_002230B0[2];
extern Vec2 D_002230BC;
extern s32 D_002230C4;
extern f32 D_002230CC;
extern vu0_q D_0022C9E0[];
extern vu0_q D_00336050[];
extern Vec2 D_00336500[][2];
extern Row D_00336540[];
extern Row D_00336558[];
extern Row D_00336570[];
extern Row D_00336588[];
extern Row D_003365A0[];
extern f32 func_004756D0(f32, f32, f32);

#define P D_002202F8[0]
/* The dot product of two vectors. */
static __inline__ vu0_q dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return saved[0];
}

/* Sets one of three numbers. */
static __inline__ void put(Row *row, s32 j, f32 value) {
    row->v[j] = value;
}

static __inline__ f32 get(const Row *row, s32 j) {
    return row->v[j];
}
static __inline__ f32 *at(Row *row, s32 j) {
    return &row->v[j];
}

/* Adds a scaled vector to a sum. */
static __inline__ void add_to(vu0_q *sum, const vu0_q *v, f32 scale) {
    *sum = vu0_add_xyz(*sum, vu0_scale_xyz(*v, vu0_float_x(scale)));
}
static __inline__ vu0_q scaled(const vu0_q *v, f32 scale) {
    return vu0_scale_xyz(*v, vu0_load_x(scale));
}

static __inline__ void gather(vu0_q *sum, const vu0_q *axes, s32 i) {
 s32 j;
    qzero(sum);
        for (j = 0; j < 3; j++) {
            add_to(sum, &axes[j], vu0_read_x(dot(*(vu0_q *)D_00223060, vu0_scale_xyz(axes[j], vu0_load_x(D_002230CC)))) * P->f98[i][j]);
        }
}
static __inline__ void gather2(vu0_q *sum, const vu0_q *axes, s32 i) {
 s32 j;
        for (j = 0; j < 3; j++) {
            add_to(sum, &axes[j], vu0_read_x(dot(*(vu0_q *)D_00223060, vu0_scale_xyz(axes[j], vu0_load_x(D_002230CC)))) * P->f98[i][j]);
        }
}
static __inline__ void gather3(vu0_q *sum, const vu0_q *axes, const f32 *w) {
 s32 j;
    qzero(sum);
        for (j = 0; j < 3; j++) {
            add_to(sum, &axes[j], vu0_read_x(dot(*(vu0_q *)D_00223060, vu0_scale_xyz(axes[j], vu0_load_x(D_002230CC)))) * w[j]);
        }
}
/* Moves the waves of both speakers. */
void func_L00_0068D478(void) {
    s32 i, j;

    if (P->f68 == 0) {
        if (D_0021DDB8 > D_002230C4) {
            D_002230C4 = D_0021DDB8;
        }
        return;
    }
    for (i = 0; i < 2; i++) {
        gather3(&D_00336050[i], D_0022C9E0, P->f98[i]);
        for (j = 0; j < 3; j++) {
            vu0_store_x(at(&D_00336558[i], j), dot(D_0022C9E0[j], D_00336050[i]));
            if (j == 0) {
                put(&D_003365A0[i], 0, get(&D_00336540[i], 0) * P->f98[i][0]);
            } else {
                put(&D_00336570[i], j, P->fB0[i][j] * (fabs_asm(get(&D_00336558[i], j)) / P->f98[i][j]));
                D_00336588[i].v[j] = P->f6C[i][j] - D_00336570[i].v[j];
                D_00336588[i].v[j] = fmax_asm(D_00336588[i].v[j], P->f84[i]);
                put(&D_003365A0[i], j, get(&D_00336540[i], j) * P->f98[i][j] * D_00336588[i].v[j]);
            }
        }
    }
    if (D_002230C4 < D_0021DDB8) {
        for (i = 0; i < 2; i++) {
            f32 scale[2];

            D_002230B0[i] = D_002230A8[i];
            D_002230A8[i] += 10.0f - get(&D_00336558[i], 0) + get(&D_003365A0[i], 0);
            D_002230A8[i] -= (s32)D_002230A8[i];
            scale[0] = func_004756D0(1.0f, P->f6C[i][2] / P->f6C[i][1], D_002230BC.y);
            scale[1] = func_004756D0(1.0f, P->f6C[i][2] / P->f6C[i][1], D_002230BC.x);
            for (j = 0; j < 2; j++) {
                Vec2 step;
                f32 rate;
                f32 x, y;

                rate = (get(&D_00336558[i], 1) - get(&D_003365A0[i], 1)) * P->fC8[i][j];
                step.x = rate * D_002230BC.x;
                step.y = rate * D_002230BC.y;
                D_00336500[i][j].x += step.x * scale[0];
                D_00336500[i][j].y += step.y * scale[0];
                rate = (get(&D_00336558[i], 2) - get(&D_003365A0[i], 2)) * P->fC8[i][j];
                step.x = rate * D_002230BC.y;
                step.y = rate * D_002230BC.x;
                x = D_00336500[i][j].x - step.x * scale[1] + 10.0f;
                y = D_00336500[i][j].y + step.y * scale[1] + 10.0f;
                x -= (s32)x;
                y -= (s32)y;
                D_00336500[i][j].x = x + 2.0f;
                D_00336500[i][j].y = y + 2.0f;
            }
        }
        D_002230C4 = D_0021DDB8;
    }
}
