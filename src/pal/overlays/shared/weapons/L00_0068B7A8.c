#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
extern s32 early_draw_callbacks;
extern void func_L00_0068B7D8();
extern void callback_list_append_pal(void *, void (*)(), s32);
void func_L00_0068B7A8(s32 arg0) {
    callback_list_append_pal(&early_draw_callbacks, func_L00_0068B7D8, arg0);
}
