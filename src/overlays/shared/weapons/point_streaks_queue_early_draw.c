#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 early_draw_callbacks;
extern void func_L00_00688010(void);
extern void callback_list_append(void *, void (*)(void), u32);

// Registers func_L00_00688010 with the subsystem object at `early_draw_callbacks`, passing ARG0 through.
void point_streaks_queue_early_draw(u32 arg0) {
    callback_list_append(&early_draw_callbacks, func_L00_00688010, arg0);
}
