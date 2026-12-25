/* cflags: @divpad -mvu0-use-vf0-vf12 -fno-strict-aliasing -fno-cse-follow-jumps -fno-cse-skip-blocks */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/resident_data.h"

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

extern s32 game_frame_count;
extern Settings D_004CD450;
/* The settings in use; each level that shares this code keeps its own pointer here. */
Settings *D_002202F8[1] = { &D_004CD450 };
extern f32 D_00223060[2];
extern f32 D_002230A8[2];
extern f32 D_002230B0[2];
extern Vec2 D_002230BC;
extern s32 D_002230C4;
extern f32 D_002230CC;
extern vu0_q camera_basis[];
extern vu0_q D_00336050[];
extern Vec2 D_00336500[][2];
extern Row D_00336540[];
extern Row D_00336558[];
extern Row D_00336570[];
extern Row D_00336588[];
extern Row D_003365A0[];
extern f32 lerp_float(f32, f32, f32);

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

/* Reads one of three numbers. */
static __inline__ f32 get(const Row *row, s32 j) {
    return row->v[j];
}

/* The place of one of three numbers. */
static __inline__ f32 *at(Row *row, s32 j) {
    return &row->v[j];
}

/* Adds a scaled vector to a sum. */
static __inline__ void add_to(vu0_q *sum, const vu0_q *v, f32 scale) {
    *sum = vu0_add_xyz(*sum, vu0_scale_xyz(*v, vu0_float_x(scale)));
}

/* The place of number j of row i. */
static __inline__ f32 *at3(Row *rows, s32 i, s32 j) {
    return &rows[i].v[j];
}

/* Works out the axes, speeds and slip of both waves and, once a frame, moves their phases and texture offsets on. */
void func_L00_0068D478(void) {
    s32 i, j, k, m;
    f32 spent;

    if (D_002202F8[0]->f68 == 0) {
        if (game_frame_count > D_002230C4) {
            D_002230C4 = game_frame_count;
        }
        return;
    }
    for (i = 0; i < 2; i++) {
        qzero_r(&D_00336050[i]);
        for (j = 0; j < 3; j++) {
            add_to(&D_00336050[i], &camera_basis[j], vu0_read_x(dot(*(vu0_q *)D_00223060, vu0_scale_here(camera_basis[j], vu0_load_x(D_002230CC)))) * D_002202F8[0]->f98[i][j]);
        }
        for (m = 0; m < 3; m++) {
            vu0_store_x(at(&D_00336558[i], m), dot(camera_basis[m], D_00336050[i]));
            if (m == 0) {
                *at(&D_003365A0[i], 0) = *at(&D_00336540[i], m) * D_002202F8[0]->f98[i][0];
            } else {
                *at(&D_00336570[i], m) = D_002202F8[0]->fB0[i][m] * (fabs_asm(get(&D_00336558[i], m)) / D_002202F8[0]->f98[i][m]);
                spent = get(&D_00336570[i], m);
                put(&D_00336588[i], m, D_002202F8[0]->f6C[i][m] - spent);
                put(&D_00336588[i], m, fmax_asm(get(&D_00336588[i], m), D_002202F8[0]->f84[i]));
                *at(&D_003365A0[i], m) = get(&D_00336540[i], m) * D_002202F8[0]->f98[i][m] * *at3(D_00336588, i, m);
            }
        }
    }
    if (game_frame_count > D_002230C4) {
        for (k = 0; k < 2; k++) {
            f32 scale[2];

            D_002230B0[k] = D_002230A8[k];
            D_002230A8[k] += 10.0f - get(&D_00336558[k], 0) + get(&D_003365A0[k], 0);
            D_002230A8[k] -= (s32)D_002230A8[k];
            scale[0] = lerp_float(1.0f, D_002202F8[0]->f6C[k][2] / D_002202F8[0]->f6C[k][1], D_002230BC.y);
            scale[1] = lerp_float(1.0f, D_002202F8[0]->f6C[k][2] / D_002202F8[0]->f6C[k][1], D_002230BC.x);
            for (j = 0; j < 2; j++) {
                Vec2 step;
                f32 rate;
                f32 x, y;

                rate = (get(&D_00336558[k], 1) - get(&D_003365A0[k], 1)) * D_002202F8[0]->fC8[k][j];
                step.x = rate * D_002230BC.x;
                step.y = rate * D_002230BC.y;
                D_00336500[k][j].x += step.x * scale[0];
                D_00336500[k][j].y += step.y * scale[0];
                rate = (get(&D_00336558[k], 2) - get(&D_003365A0[k], 2)) * D_002202F8[0]->fC8[k][j];
                step.x = rate * D_002230BC.y;
                step.y = rate * D_002230BC.x;
                x = D_00336500[k][j].x - step.x * scale[1] + 10.0f;
                y = D_00336500[k][j].y + step.y * scale[1] + 10.0f;
                x -= (s32)x;
                y -= (s32)y;
                D_00336500[k][j].x = x + 2.0f;
                D_00336500[k][j].y = y + 2.0f;
            }
        }
        D_002230C4 = game_frame_count;
    }
}
