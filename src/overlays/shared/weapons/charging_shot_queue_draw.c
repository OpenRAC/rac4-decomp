#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 draw_callbacks;
extern void charging_shot_parts_draw(void);
extern void callback_list_append(void *, void (*)(void), u32);

// Registers `charging_shot_parts_draw` with the subsystem object at `draw_callbacks`, passing ARG0 through.
void charging_shot_queue_draw(u32 arg0) {
    callback_list_append(&draw_callbacks, charging_shot_parts_draw, arg0);
}
