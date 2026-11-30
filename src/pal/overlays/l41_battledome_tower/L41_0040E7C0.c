#include "common.h"

typedef union {
    f32 value;
    s32 bits;
} SlotWord;

typedef struct {
    u8 flag;
    u8 pad1[3];
    SlotWord at4;
    SlotWord at8;
} EffectSlot;

extern EffectSlot D_00375CD0[];
extern s32 D_00381550[];
extern s32 func_L00_006215A0(s32);
extern s32 func_00505AD8(s32);
extern s32 func_00505B20(void);
extern void func_L00_006A0CD0(s32, f32);

extern f32 D_L41_00381580[];
extern s32 func_00453DB8(void *);
extern f32 func_00454158(f32);
extern f32 func_00454328(f32, f32);
extern s32 func_L00_0069FB20(s32, f32 *, f32 *);
extern s32 func_L00_0069F6B8(s32, f32, f32);

/* Writes one stride-12 row and, when the flag is clear, resets that slot's effect. */
void func_L41_0040E7C0(s32 index, s32 flag)
{
    u8 *flagp = &D_00375CD0[index].flag;
    SlotWord *scale = &D_00375CD0[index].at4;
    s32 saved;
    s32 which;

    *flagp = (u8)flag;
    if (flag != 0)
        scale->value = 0.8333333f;
    else
        scale->bits = 0;
    D_00375CD0[index].at8.bits = 0;
    if (flag != 0)
        return;
    saved = func_00505B20();
    func_00505AD8(index);
    which = func_L00_006215A0(index);
    func_L00_006A0CD0(D_00381550[which], 1.0f);
    func_00505AD8(saved);
}

/* While a slot flag is set, pulses its effect scale or clears the slot. */
void func_L41_0040E888(s32 index) {
    s32 saved;
    s32 which;
    f32 scale;

    if (D_00375CD0[index].flag == 0) {
        return;
    }
    saved = func_00505B20();
    scale = 1.0f;
    func_00505AD8(index);
    which = func_L00_006215A0(index);
    if (func_00453DB8(&D_00375CD0[index].at4) != 0) {
        D_00375CD0[index].flag = 0;
    } else {
        scale = __builtin_fabsf(func_00454158(D_00375CD0[index].at8.value) * 0.5f + 0.5f) * 0.9f + 0.1f;
        D_00375CD0[index].at8.value = func_00454328(D_00375CD0[index].at8.value, 0.5235988f);
    }
    func_L00_006A0CD0(D_00381550[which], scale);
    func_00505AD8(saved);
}

/* Reads a slot position and shifts it, unless the slot index is 2. */
void func_L41_0040EC70(s32 arg0) {
    s32 index = func_L00_006215A0(arg0);
    s32 saved;
    f32 pos[2];

    if (index == 2) {
        return;
    }
    saved = func_00505B20();
    func_00505AD8(arg0);
    func_L00_0069FB20(D_00381550[index], &pos[0], &pos[1]);
    func_L00_0069F6B8(D_00381550[index], pos[0], 0.0f);
    func_L00_0069F6B8(0xA0001, 0.15f, D_L41_00381580[index] + 0.055f);
    func_00505AD8(saved);
}
