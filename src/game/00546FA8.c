/* cflags: -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"

typedef struct {
    char _p0[0x64];
    s32 f64;
    char _p68[0x4CC - 0x68];
    f32 f4CC[10];
    f32 f4F4[10];
} Unk354630;

typedef struct {
    s32 f0;
    s32 f4;
    s32 pad8[2];
} Unk355180;

typedef struct {
    char _p0[0x218];
    s32 f218;
} Unk172160;

typedef struct {
    char _p0[0x1D];
    u8 f1D;
} Unk21DFF0;

extern Unk354630 D_00354630;
extern s32 D_00355180[][4];
extern s32 *D_003367B8[];
extern Unk172160 D_00172160;
extern Unk21DFF0 *D_0021DFF0;

extern s32 func_00526470(void *);
extern void func_00546D90(s32);
extern f32 func_004757A0(f32 *value, f32 target, f32 step);

/* Keeps the ten eased values: builds them up while their object is active, eases or snaps the shown value, and clamps both. */
void func_00546FA8(void) {
    s32 i;
    f32 zero = 0.0f;
    f32 scale = 1000.0f;

    for (i = 0; i < 10; i++) {
        if (D_00354630.f64 == 0) {
            if (D_003367B8[i] == 0) {
                continue;
            }
            if (func_00526470(D_003367B8[i]) != 0 && D_00355180[i][0] > 0) {
                D_00354630.f4F4[i] += (f32)(D_00172160.f218 - D_00355180[i][1]) / scale;
                func_00546D90(i);
                D_00355180[i][1] = D_00172160.f218;
            }
        }
        if (D_003367B8[i] != 0) {
            if (D_00354630.f64 != 0) {
                D_00354630.f4F4[i] = D_00354630.f4CC[i];
                D_00355180[i][0] = 0;
            } else {
                func_004757A0(&D_00354630.f4CC[i], D_00354630.f4F4[i], 1.0f / 60.0f);
            }
            if (D_0021DFF0->f1D != 0) {
                f32 limit = (f32)D_0021DFF0->f1D * 30.0f;

                D_00354630.f4F4[i] = fmax_asm(fmin_asm(D_00354630.f4F4[i], limit), zero);
                D_00354630.f4CC[i] = fmax_asm(fmin_asm(D_00354630.f4CC[i], limit), zero);
            }
        }
    }
}
