#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 gui_clip_depth = 0;

extern void func_00501D70(f32, f32, f32, f32);

/* Pushes a clip rectangle: moves one level down the stack and sets it, limited to the level
   above. */
void gui_clip_push(f32 left, f32 top, f32 right, f32 bottom) {
    gui_clip_depth = gui_clip_depth + 1;
    func_00501D70(left, top, right, bottom);
}
