#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
extern s32 early_draw_callbacks;
extern void func_L00_0068B7D8();
extern void callback_list_append_pal(void *, void (*)(), s32);
void point_streaks_queue_early_draw(s32 arg0) {
    callback_list_append_pal(&early_draw_callbacks, func_L00_0068B7D8, arg0);
}
