#include "common.h"
#include "names/pal/game.h"

extern s32 D_00307354[];
extern s32 func_00506BB8(void);
extern s32 func_004A0F40(s32);
extern s32 func_004A0728(s32);
extern void func_004A08B0(s32);
extern void func_004A0660(s32);
extern f32 ui_value_approach(void *, s32);
extern void func_004A0928(s32);
extern void func_0049AA18(s32);
extern void func_00506590(s32, s32);

/* Updates the current context's list: runs func_004A0660 once it is fully open and unchanged,
   otherwise eases its fade values, and releases its image after it fades out. */
void func_004A0230(void) {
    s32 context = func_00506BB8();
    s32 *list = D_00307354 + context * 0x80;
    f32 value;
    f32 zero;
    s32 first;
    s32 second;

    if (((u8 *)list)[0x24] != 0) {
        if (*(f32 *)(list + 0xA) == 1.0f && list[0xC] == list[0xD]) {
            if (func_004A0728(func_004A0F40(context)) == 0) {
                func_004A08B0(1);
            }
            func_004A0660(context);
            return;
        }
    }
    value = *(f32 *)(list + 0xA);

fallback:
    zero = 0.0f;
    if (value != zero || ((u8 *)list)[0x24] != 0) {
        first = ui_value_approach(list + 0xA, ((u8 *)list)[0x24]) != zero;
        second = ui_value_approach(list + 0xE, 0) != zero;
        if ((second | first) != 0) {
            func_004A0928(context);
        }
        return;
    }

    if (list[0x14] == 0) {
        return;
    }
    func_0049AA18(list[0x14]);
    list[0x14] = 0;
    func_00506590(context * 0x40 + 0x140004, 0);
}
