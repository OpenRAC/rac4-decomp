#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 mode;
    s32 selection;
    s32 displayMode;
    s32 resource;
} MenuContext;

extern s32 controls_page;
extern s32 D_002217B8;
extern s32 gui_context_current(void);

static inline MenuContext *menu_context(s32 slot)
{
    return (MenuContext *)((u32)&D_002217B8 + ((u32)slot << 4));
}

extern void func_0049D398(s32 slot, s32 item, s32 group);
extern void func_004B99A8(void);
extern void func_00499CE0(s32 resource);
extern void func_0049B0D8(s32 slot);
extern void func_005014B0(s32 *object);
extern void func_004B9560(void);

/* Tears down the current player's controls page: releases the slot and the loaded image and pops
   the menu. */
void func_004B9330(void)
{
    s32 player = gui_context_current();
    MenuContext *state = menu_context(player);

    func_0049D398(player, 0, controls_page);
    func_004B99A8();
    if (state->resource != 0) {
        func_00499CE0(state->resource);
        state->resource = 0;
    }
    func_0049B0D8(player);
}

/* Per-frame update of the controls page: state 1 becomes 0, state 2 closes the screen, state 0
   handles input. */
void func_004B93B0(void *screen)
{
    MenuContext *state = menu_context(gui_context_current());

    switch (state->mode) {
    case 1:
        state->mode = 0;
        break;
    case 2:
        func_005014B0((s32 *)screen);
        break;
    case 0:
        func_004B9560();
        break;
    }
}
