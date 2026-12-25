#include "common.h"
#include "names/game.h"

// Register the second menu callback for the current owner and resource id.
extern s32 text_get(s32);
extern void func_00497980(s32);
extern void func_0049E790(s32, s32, void (*)(void *), s32, f32, s32, s32, s32);
extern s32 gui_context_current(void);
extern void func_004B7A68(void *);
/* Plays menu sound 11 and opens a three-button message box with text 0x2F28 for the current
   player, with func_004B7A68 as its callback. */
void func_004B7B58(void) {
    s32 player;
    func_00497980(0xB);
    player = gui_context_current();
    func_0049E790(player, text_get(0x2F28), func_004B7A68, 3, -1.0f, 0, 0, 0);
}
