#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    char pad[0x98];
    s32 flags;
    f32 f9C;
    char tail[0x18];
} Type1;
extern Type1 quick_select[];
extern f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);
extern u8 func_00498100(s32 arg0);
extern s32 gui_context_current(void);

/* Eases a quick select value toward the player's func_00498100 flag and marks the menu for
   redraw while it moves. */
void func_004A9408(void)
{
    s32 player = gui_context_current();
    Type1 *menu = (Type1 *)((u32)player * 0xB8 + (u32)quick_select);
    if (math_approach_fraction(&menu->f9C, (f32)func_00498100(player), 0.0f, 0.2f) != 0.0f) {
        quick_select[player].flags |= 0x100;
    }
}
