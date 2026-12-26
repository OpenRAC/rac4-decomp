#include "common.h"
#include "pal/l01_callback_head.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
extern void charging_shot_parts_draw();
extern void callback_list_append_pal(void *, void (*)(), s32);
void charging_shot_queue_draw(s32 arg0) {
    callback_list_append_pal(&draw_callbacks, charging_shot_parts_draw, arg0);
}
