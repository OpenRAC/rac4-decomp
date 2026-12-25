/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 low[3];
    f32 high[3];
    u8 either[3];
    u8 pad1B[5];
    f32 step;
    f32 accel;
    f32 limit;
    s16 hold_low;
    s16 hold_high;
    u8 pad30[0x28];
    f32 f58;
    f32 f5C;
    s16 f60;
} Volumes;

extern Volumes D_L00_004CD750;
/* Initial value from level 00; each level sharing this code holds its own pointer here. */
Volumes *D_002203B4 = &D_L00_004CD750;
extern s32 D_0021DE40;
extern f32 D_L00_00223160[2];
extern f32 D_L00_00223170[2];
extern s32 D_L00_002231C8;
extern f32 D_L00_002231D0;
extern s32 D_L00_002231D4;
extern s32 D_L00_002231D8;
extern f32 D_L00_00336520[][2];
extern const f32 D_L00_004CEAB8[][2];
extern s32 func_00453CE8(s32 *);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F10(f32, f32);
extern void func_00476A38(f32, f32, f32, f32, f32 *);

static __inline__ f32 length(vu0_q v, vu0_q ones) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), ones), saved));
}

/* A vector divided by a length. */
static __inline__ vu0_q divided(vu0_q v, f32 length) {
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(vu0_float_x(1.0f / length)));
    return v;
}

/* Lets the place of the background wander: picks a new goal after a random time, moves towards it, and shakes its four corners by random amounts that fade. */
void func_L00_00690938(void) {
    vu0_q ones, way, move, speed;
    f32 far;
    s32 i, j;

    if (D_002203B4->hold_high == 0) {
        return;
    }
    if (D_L00_002231C8 >= D_0021DE40 && D_L00_002231C8 - 12 < D_0021DE40) {
        return;
    }
    D_L00_002231C8 = D_0021DE40;
    if (D_L00_002231D4 < D_0021DE40) {
        for (j = 0; j < 3; j++) {
            if (D_002203B4->either[j] != 0) {
                D_L00_00223170[j] = func_00472F10(D_002203B4->low[j], D_002203B4->high[j]);
            } else {
                D_L00_00223170[j] = func_00472EB8(D_002203B4->low[j], D_002203B4->high[j]);
            }
        }
        if (D_L00_002231D4 == 0) {
            *(vu0_q *)D_L00_00223160 = *(vu0_q *)D_L00_00223170;
        }
        D_L00_002231D4 = D_0021DE40 + func_00472E70(D_002203B4->hold_low, D_002203B4->hold_high);
    }
    ones = vu0_ones();
    way = vu0_sub_xyz(*(vu0_q *)D_L00_00223170, *(vu0_q *)D_L00_00223160);
    far = length(way, ones);
    if (fabs_asm(far) < 0.0001f) {
        *(vu0_q *)D_L00_00223160 = *(vu0_q *)D_L00_00223170;
        D_L00_002231D0 = 0.0f;
    }
    func_00476A38(far, D_002203B4->step, D_002203B4->accel, D_002203B4->limit, &D_L00_002231D0);
    speed = vu0_load_x(D_L00_002231D0);
    move = divided(way, far);
    way = vu0_scale_xyz(move, speed);
    *(vu0_q *)D_L00_00223160 = vu0_add_xyz(*(vu0_q *)D_L00_00223160, way);
    if (D_002203B4->f58 > 0.0f) {
        for (i = 0; i < 4; i++) {
            D_L00_00336520[i][0] += func_00472EB8(0.0f, D_002203B4->f58 * D_L00_004CEAB8[i][0]);
            D_L00_00336520[i][1] += func_00472EB8(0.0f, D_002203B4->f58 * D_L00_004CEAB8[i][1]);
        }
        if (func_00453CE8(&D_L00_002231D8) != 0) {
            D_L00_002231D8 = D_002203B4->f60;
            for (i = 0; i < 4; i++) {
                D_L00_00336520[i][0] *= D_002203B4->f5C;
                D_L00_00336520[i][1] *= D_002203B4->f5C;
            }
        }
    }
}
