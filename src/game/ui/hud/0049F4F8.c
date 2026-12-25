#include "common.h"
#include "names/game.h"

extern s32 D_00307254[];
extern s32 gui_context_current(void);
extern s32 func_004A0208(s32);
extern s32 func_0049F9F0(s32);
extern void func_0049FB78(s32);
extern void func_0049F928(s32);
extern f32 ui_value_approach(void *, s32);
extern void func_0049FBF0(s32);
extern void func_00499CE0(s32);
extern void gui_element_set_image_index(s32, s32);

/* Updates the current context's list: runs func_0049F928 once it is fully open and unchanged,
   otherwise eases its fade values, and releases its image after it fades out. */
void func_0049F4F8(void) {
    s32 context = gui_context_current();
    s32 *list = D_00307254 + context * 0x80;
    f32 value;
    f32 zero;
    s32 first;
    s32 second;

    if (((u8 *)list)[0x24] != 0) {
        if (*(f32 *)(list + 0xA) == 1.0f && list[0xC] == list[0xD]) {
            if (func_0049F9F0(func_004A0208(context)) == 0) {
                func_0049FB78(1);
            }
            func_0049F928(context);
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
            func_0049FBF0(context);
        }
        return;
    }

    if (list[0x14] == 0) {
        return;
    }
    func_00499CE0(list[0x14]);
    list[0x14] = 0;
    gui_element_set_image_index(context * 0x40 + 0x140004, 0);
}
