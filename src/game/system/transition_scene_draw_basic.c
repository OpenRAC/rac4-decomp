#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void func_00436C50(void);
extern void transition_scene_draw(s32 a);
extern u8 level_change_state_short[];

/* Sets the 16-bit flag at offset 0xA of `level_change_state_short` around a call to func_00436C50, then calls `transition_scene_draw` with arg0. */
void transition_scene_draw_basic(s32 arg0) {
    s16 *p = (s16 *)level_change_state_short;

    p[5] = 1;
    func_00436C50();
    p[5] = 0;
    transition_scene_draw(arg0);
}
