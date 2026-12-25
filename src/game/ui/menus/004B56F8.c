#include "common.h"
#include "names/game.h"

extern s32 D_00221768;
extern s32 ui_id_offset(s32 *, s32), func_00504338(s32, f32);
extern f32 func_005044A8(s32);
/* Slides the two halves of the banner toward the center by 0.02 per frame. */
void func_004B56F8(void)
{
    s32 element = ui_id_offset(&D_00221768, 1);
    if (func_005044A8(element) < 0.5f)
        func_00504338(element, func_005044A8(element) + 0.02f);
    element = ui_id_offset(&D_00221768, 11);
    if (func_005044A8(element) > 0.5f)
        func_00504338(element, func_005044A8(element) - 0.02f);
}
