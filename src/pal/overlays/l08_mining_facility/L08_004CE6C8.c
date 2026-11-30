/* cflags: -mno-split-addresses */
#include "pal/effect_0041B550.h"

extern PalEffectQuad D_L08_00222550;
extern s32 func_00453CE8(void *counter);
extern void func_004E3078(s32 a0, s32 a1, void *obj, void *vec, s32 kind);
extern s32 func_L08_004A1670(void *target, void *vec);
extern s32 func_L08_0058C2E0(void *obj, s32 index, void *vec, s32 prev, f32 scale, s32 flag);

/* Fire the mining effect once its counter elapses, then sample the next one. */
s32 func_L08_004CE6C8(u8 *obj) {
    u8 *state;
    s32 result;

    state = *(u8 **)(obj + 0xAC);
    if (func_00453CE8(state + 0x28) != 0) {
        func_0041B550(*(PalEffectQuad *)(obj + 0x10), PAL_COLORED_EFFECT_ARGS(1.0f), D_L08_00222550);
        func_004E3078(1, 0, obj, obj + 0x10, 0x20DA);
        *(s32 *)(state + 0x1C) = func_L08_004A1670(*(void **)(state + 0x1C), obj + 0x10);
        *(s32 *)(state + 0x28) = 0xC;
    }
    result = func_L08_0058C2E0(obj, *(s32 *)(state + 0x14), obj + 0x10, *(s32 *)(state + 0x20), 0.50000006f, 1);
    *(s32 *)(state + 0x20) = result;
    return func_00453CE8(state + 0x24) != 0;
}
