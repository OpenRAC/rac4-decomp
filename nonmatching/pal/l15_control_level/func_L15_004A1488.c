/* PAL SCES_532.85 near miss.
 * SIZE 296/300. The saved object and state registers are exchanged.
 * GCC shares the object-argument move and orders the last two call blocks differently.
 * Reproduce: python3 tools/check_func.py --version pal func_L15_004A1488 nonmatching/pal/l15_control_level/func_L15_004A1488.c --diff
 */
#include "overlay_asset_entry.h"

extern void func_L15_004A15B8(u8 *);
extern void func_L15_004A16D0(u8 *);
extern u32 func_L01_0062CA18(void);
extern s32 func_L01_0062CAF8(u32, s32, s32, s32);
extern s32 func_L01_0062CA38(u32, f32);
extern s32 func_L01_0062CA90(u32, OverlayAssetVector *, OverlayAssetVector *);
typedef struct Obj Obj;
extern void func_00473A88(Obj *, u8, s32);
extern void func_L15_004A18D0(u8 *);

/* Dispatch on the object's state byte: init, arm, or hand off to the sibling update. */
void func_L15_004A1488(u8 *obj) {
    u8 *state;
    u8 kind;
    u8 flag;
    s32 armed;
    s32 mode;
    u32 id;

    if (obj[0x20] == 0) {
        func_L15_004A15B8(obj);
        return;
    }
    func_L15_004A16D0(obj);
    kind = obj[0x20];
    state = *(u8 **)(obj + 0xAC);
    if (kind == 1)
        goto state_one;
    if (kind == 2)
        goto state_two;
    return;

state_one:
    if (state[0x1AC] != kind)
        return;
    mode = 2;
    goto call;

state_two:
    flag = obj[0xBE];
    if (((flag ^ 1) & 1) != 0) {
        obj[0xBE] = (u8)(flag | 1);
        armed = 1;
    } else {
        armed = 0;
    }
    if (armed != 0) {
        *(s32 *)(state + 0x19C) = 0;
        *(f32 *)(state + 0x1A0) = -7.0f;
        *(f32 *)(state + 0x1A4) = -7.0f;
        id = func_L01_0062CA18();
        *(u32 *)(state + 0x1A8) = id;
        func_L01_0062CAF8(id, 1, (s32)(u32)obj, -1);
        func_L01_0062CA38(*(u32 *)(state + 0x1A8), 35.0f);
        func_L01_0062CA90(*(u32 *)(state + 0x1A8), (OverlayAssetVector *)(obj + 0x10),
                         (OverlayAssetVector *)(obj + 0x10));
        *(s32 *)(state + 0x19C) = 0;
    }
    if (state[0x1AC] != 0) {
        func_L15_004A18D0(obj);
        return;
    }
    mode = 1;
call:
    func_00473A88((Obj *)obj, mode, -1);
}
