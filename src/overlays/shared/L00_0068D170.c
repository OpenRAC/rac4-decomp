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

extern Volumes D_004CD450;
Volumes *D_002202F8 = &D_004CD450;
extern s32 D_0021DDB8;
extern f32 D_00223060[2];
extern f32 D_00223070[2];
extern s32 D_002230C8;
extern f32 D_002230D0;
extern s32 D_002230D4;
extern s32 D_002230D8;
extern f32 D_00336520[][2];
extern const f32 D_004CE7B8[][2];
extern s32 func_004534D0(s32 *);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472630(f32, f32);
extern void func_00476158(f32, f32, f32, f32, f32 *);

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
void func_L00_0068D170(void) {
    vu0_q ones, way, move, speed;
    f32 far;
    s32 i, j;

    if (D_002202F8->hold_high == 0) {
        return;
    }
    if (D_002230C8 >= D_0021DDB8 && D_002230C8 - 15 < D_0021DDB8) {
        return;
    }
    D_002230C8 = D_0021DDB8;
    if (D_002230D4 < D_0021DDB8) {
        for (j = 0; j < 3; j++) {
            if (D_002202F8->either[j] != 0) {
                D_00223070[j] = func_00472630(D_002202F8->low[j], D_002202F8->high[j]);
            } else {
                D_00223070[j] = func_004725D8(D_002202F8->low[j], D_002202F8->high[j]);
            }
        }
        if (D_002230D4 == 0) {
            *(vu0_q *)D_00223060 = *(vu0_q *)D_00223070;
        }
        D_002230D4 = D_0021DDB8 + func_00472590(D_002202F8->hold_low, D_002202F8->hold_high);
    }
    ones = vu0_ones();
    way = vu0_sub_xyz(*(vu0_q *)D_00223070, *(vu0_q *)D_00223060);
    far = length(way, ones);
    if (fabs_asm(far) < 0.0001f) {
        *(vu0_q *)D_00223060 = *(vu0_q *)D_00223070;
        D_002230D0 = 0.0f;
    }
    func_00476158(far, D_002202F8->step, D_002202F8->accel, D_002202F8->limit, &D_002230D0);
    speed = vu0_load_x(D_002230D0);
    move = divided(way, far);
    way = vu0_scale_xyz(move, speed);
    *(vu0_q *)D_00223060 = vu0_add_xyz(*(vu0_q *)D_00223060, way);
    if (D_002202F8->f58 > 0.0f) {
        for (i = 0; i < 4; i++) {
            D_00336520[i][0] += func_004725D8(0.0f, D_002202F8->f58 * D_004CE7B8[i][0]);
            D_00336520[i][1] += func_004725D8(0.0f, D_002202F8->f58 * D_004CE7B8[i][1]);
        }
        if (func_004534D0(&D_002230D8) != 0) {
            D_002230D8 = D_002202F8->f60;
            for (i = 0; i < 4; i++) {
                D_00336520[i][0] *= D_002202F8->f5C;
                D_00336520[i][1] *= D_002202F8->f5C;
            }
        }
    }
}
