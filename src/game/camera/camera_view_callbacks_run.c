#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 camera_view_callback_counts[2];
extern void (*camera_view_callbacks[][16])(s32);

/* from rac3-decomp's func_00382F00 */
void camera_view_callbacks_run(s32 a) {
    s32 i;
    for (i = 0; i < camera_view_callback_counts[a]; i++) camera_view_callbacks[a][i](a);
    camera_view_callback_counts[a] = 0;
}
