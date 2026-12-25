#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct {
    u8 prefix[0x2F10];
    s32 category;
} Player;
extern s32 gui_context_current(void);
extern Player *local_hero_get(s32);
extern void func_00497980(s32);
extern s32 func_004B5A60(s32);
extern s32 control_layout[];
extern s32 D_00171D80[][4], camera_invert_yaw[][10];
/* Flips the on/off option held in `camera_invert_yaw` for the current character's layout, copies it to
   the current player's live setting, plays menu sound 16 and redraws the row. */
s32 func_004B7750(void)
{
    s32 player = gui_context_current();
    s32 character = local_hero_get(player)->category;
    s32 layout = control_layout[character];
    s32 *saved = &camera_invert_yaw[layout][character];
    s32 *live = &D_00171D80[layout][player];
    s32 value = (*saved & 1) ^ 1;
    *saved = value;
    *live = value;
    func_00497980(16);
    return func_004B5A60(player);
}
