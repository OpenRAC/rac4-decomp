/* cflags: -G16 */
#include "common.h"

f32 D_L41_002212D8[4] = {0};

extern f32 D_L41_00381580[];
extern f32 D_L41_00381598[];
extern s32 func_L00_0061E468(s32);
extern s32 func_00505AD8(s32);
extern s32 func_00505B20(void);
extern void func_00504F68(s32, s32);
extern void func_L00_0069D408(s32, s32);
extern void func_L00_0069C7A8(s32, s32);
extern void func_L00_0069C340(s32, f32 *, f32 *);
extern f32 func_004756D0(f32, f32, f32);
extern void func_L00_0069BED8(s32, f32, f32);

/* Decays one slot float and, while it is in (0, 1), drives the tint calls. */
void func_L41_0040EDE0(s32 index) {
    s32 saved;
    s32 which;
    f32 value;
    f32 bumped;
    f32 outs[2];

    saved = func_00505B20();
    func_00505AD8(index);
    which = func_L00_0061E468(index);
    value = D_L41_002212D8[index] - 0.05f;
    D_L41_002212D8[index] = value;
    if (value <= 0.0f) {
        func_00504F68(0xA0001, 0);
    } else if (value < 1.0f) {
        func_L00_0069D408(0xA0001, ((s32)(value * 128.0f) << 24) | 0x00D0D0D0);
        func_L00_0069C7A8(0xA0001, (s32)(D_L41_002212D8[index] * 64.0f) << 24);
        func_L00_0069C340(0xA0001, &outs[0], &outs[1]);
        bumped = func_004756D0(D_L41_00381580[which], D_L41_00381598[which], D_L41_002212D8[index]) + 0.055f;
        outs[1] = bumped;
        func_L00_0069BED8(0xA0001, outs[0], bumped);
    }
    func_00505AD8(saved);
}
