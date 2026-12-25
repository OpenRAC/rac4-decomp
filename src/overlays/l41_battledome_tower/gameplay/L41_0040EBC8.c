/* cflags: -mvu0-use-vf0-vf9 */
#include "common.h"
#include "names/game.h"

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
s32 D_002212B0[4] __attribute__((section(".sdata"))) = {6, 9, 8, 7};
extern s32 gui_context_current(void);
extern s32 gui_context_select(s32);
extern s32 func_L00_005C8380(s32);
extern s32 func_L41_0040E4E8(s32, s32);
extern f32 lerp_float(f32, f32, f32);
extern s32 func_L00_0069C890(s32, f32, f32);

/* Pulses the four icons of a slot that are still running, drawing each at the size for its phase. */
void func_L41_0040EBC8(s32 index) {
    s32 saved, which, i;
    f32 step = 0.15f;

    saved = gui_context_current();
    gui_context_select(index);
    which = func_L00_005C8380(index);
    for (i = 0; i < 4; i++) {
        if (func_L41_0040E4E8(index, i) == 0 && D_L41_00375B50[index][i].active != 0) {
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
            size = lerp_float(D_L41_00381568[which], step, v);
            func_L00_0069C890(D_L41_00381550[which] + D_002212B0[i], size, size * 1.33333f);
        }
    }
    gui_context_select(saved);
}
