/* cflags: -mvu0-use-vf0-vf9 */
#include "common.h"

typedef struct {
    u8 flag;
    u8 pad1[3];
    s32 f4;
    s32 f8;
    s32 fC;
    f32 phase;
    u8 active;
    u8 pad15[3];
} Slot18;

extern Slot18 D_L41_00375B50[][4];
extern s32 D_L41_00381550[];
extern f32 D_L41_00381568[];
s32 D_L41_00221360[4] __attribute__((weak, section(".sdata"))) = {6, 9, 8, 7};
extern s32 func_00506BB8(void);
extern s32 func_00506B70__pal(s32);
extern s32 func_L00_005C9620(s32);
extern s32 func_L41_0040F008(s32, s32);
extern f32 func_00475FB0(f32, f32, f32);
extern s32 func_L00_006A0070(s32, f32, f32);

/* Pulses the four icons of a slot that are still running, drawing each at the size for its phase. */
void func_L41_0040F6E8(s32 index) {
    s32 saved, which, i;
    f32 step = 0.18f;
    f32 from = 0.15f;

    saved = func_00506BB8();
    func_00506B70__pal(index);
    which = func_L00_005C9620(index);
    for (i = 0; i < 4; i++) {
        if (func_L41_0040F008(index, i) == 0 && D_L41_00375B50[index][i].active != 0) {
            f32 v;
            f32 size;
            D_L41_00375B50[index][i].phase += step;
            if (D_L41_00375B50[index][i].phase >= 2.0f) {
                D_L41_00375B50[index][i].phase = 0.0f;
                D_L41_00375B50[index][i].active = 0;
            }
            if (D_L41_00375B50[index][i].phase < 1.0f) {
                v = D_L41_00375B50[index][i].phase;
            } else {
                v = 2.0f - D_L41_00375B50[index][i].phase;
            }
            size = func_00475FB0(D_L41_00381568[which], from, v);
            func_L00_006A0070(D_L41_00381550[which] + D_L41_00221360[i], size, size * 1.33333f);
        }
    }
    func_00506B70__pal(saved);
}
