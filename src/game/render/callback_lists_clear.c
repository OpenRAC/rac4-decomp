#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 callback_count;
extern s32 scene_draw_callback_list;
extern s32 D_00221214;
extern s32 D_00221218;
extern s32 D_0022121C;
extern s32 D_00221220;

extern s32 D_00221224;

/* Empties the callback record pool and the six list heads. */
void callback_lists_clear(void) {
    callback_count = 0;
    scene_draw_callback_list = 0;
    D_00221214 = 0;
    D_00221218 = 0;
    D_0022121C = 0;
    D_00221220 = 0;
    D_00221224 = 0;
}
