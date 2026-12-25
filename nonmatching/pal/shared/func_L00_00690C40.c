/* cflags: @divpad -mvu0-use-vf0-vf7 -fno-rerun-cse-after-loop */
/* PAL near miss. BYTES 833/1316 (302 words differ).
 * Check: python3 tools/check_func.py --version pal func_L00_00690C40 nonmatching/pal/shared/func_L00_00690C40.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x68];
    u16 mode;
    u8 pad6A[2];
    f32 most[2][3];
    f32 least[2];
    u8 pad8C[0x98 - 0x8C];
    f32 scale[2][3];
    f32 spread[2][3];
    f32 speed[2][2];
} Volumes;

extern Volumes D_L00_004CD750;
/* Initial value from level 00; each level sharing this code holds its own pointer here. */
Volumes *D_002203B4 = &D_L00_004CD750;
extern s32 D_0021DE40;
extern vu0_q D_00229CE0[4];
extern f32 D_L00_00223160[2];
extern f32 D_L00_002231A8[2];
extern f32 D_L00_002231B0[2];
extern f32 D_L00_002231BC;
extern f32 D_L00_002231C0;
extern s32 D_L00_002231C4;
extern f32 D_L00_002231CC;
extern vu0_q D_L00_00336050[2];
extern f32 D_L00_00336500[2][2][2];
extern f32 D_L00_00336540[2][3];
extern f32 D_L00_00336558[2][3];
extern f32 D_L00_00336570[2][3];
extern f32 D_L00_00336588[2][3];
extern f32 D_L00_003365A0[2][3];

extern f32 func_00475FB0(f32, f32, f32);

static __inline__ vu0_q dot(vu0_q a, vu0_q b, vu0_q ones) {
    vu0_q saved[1];
    vu0_q sum = vu0_reduce_scheduled_xyz(vu0_mul(a, b), ones);

    saved[0] = sum;
    return sum;
}

static __inline__ void add_to(vu0_q *v, vu0_q by) {
    *v = vu0_add_xyz(*v, by);
}

void func_L00_00690C40(void) {
    vu0_q ones;
    s32 i, j;

    if (D_002203B4->mode == 0) {
        if (D_0021DE40 > D_L00_002231C4) {
            D_L00_002231C4 = D_0021DE40;
        }
        return;
    }
    ones = vu0_ones();
    for (i = 0; i < 2; i++) {
        D_L00_00336050[i] = 0;
        for (j = 0; j < 3; j++) {
            f32 along = vec_x(dot(*(vu0_q *)D_L00_00223160, vu0_scale_xyz(D_00229CE0[j], vu0_load_x(D_L00_002231CC)), ones));

            along *= D_002203B4->scale[i][j];
            add_to(&D_L00_00336050[i], vu0_scale_xyz(D_00229CE0[j], vu0_float_x(along)));
        }
        for (j = 0; j < 3; j++) {
            vu0_store_x(&D_L00_00336558[i][j], dot(D_00229CE0[j], D_L00_00336050[i], ones));
            if (j == 0) {
                D_L00_003365A0[i][0] = D_L00_00336540[i][0] * D_002203B4->scale[i][0];
            } else {
                f32 share = fabs_asm(D_L00_00336558[i][j]) / D_002203B4->scale[i][j];

                D_L00_00336570[i][j] = D_002203B4->spread[i][j] * share;
                D_L00_00336588[i][j] = D_002203B4->most[i][j] - D_L00_00336570[i][j];
                D_L00_00336588[i][j] = fmax_asm(D_L00_00336588[i][j], D_002203B4->least[i]);
                D_L00_003365A0[i][j] = D_L00_00336540[i][j] * D_002203B4->scale[i][j] * D_L00_00336588[i][j];
            }
        }
    }
    if (D_0021DE40 > D_L00_002231C4) {
        for (i = 0; i < 2; i++) {
            f32 ratio[2];
            f32 step[2];
            f32 *uv;

            D_L00_002231B0[i] = D_L00_002231A8[i];
            D_L00_002231A8[i] += 10.0f - D_L00_00336558[i][0] + D_L00_003365A0[i][0];
            D_L00_002231A8[i] -= (f32)(s32)D_L00_002231A8[i];
            ratio[0] = func_00475FB0(1.0f, D_002203B4->most[i][2] / D_002203B4->most[i][1], D_L00_002231C0);
            ratio[1] = func_00475FB0(1.0f, D_002203B4->most[i][2] / D_002203B4->most[i][1], D_L00_002231BC);
            uv = D_L00_00336500[i][0];
            for (j = 0; j < 2; j++, uv += 2) {
                f32 way;

                way = (D_L00_00336558[i][1] - D_L00_003365A0[i][1]) * D_002203B4->speed[i][j];
                step[1] = way * D_L00_002231C0;
                step[0] = way * D_L00_002231BC;
                uv[1] += step[1] * ratio[0];
                uv[0] += step[0] * ratio[0];
                way = (D_L00_00336558[i][2] - D_L00_003365A0[i][2]) * D_002203B4->speed[i][j];
                step[1] = way * D_L00_002231BC;
                step[0] = way * D_L00_002231C0;
                uv[1] += step[1] * ratio[1];
                uv[0] -= step[0] * ratio[1];
                uv[1] += 10.0f;
                uv[0] += 10.0f;
                uv[1] -= (f32)(s32)uv[1];
                uv[0] -= (f32)(s32)uv[0];
                uv[1] += 2.0f;
                uv[0] += 2.0f;
            }
        }
        D_L00_002231C4 = D_0021DE40;
    }
}
