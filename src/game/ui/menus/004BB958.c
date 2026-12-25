#include "common.h"
#include "names/game.h"

typedef struct State {
    u8 prefix[8];
    s32 delay;
    u8 active;
    u8 rest[0x527];
} State;

extern State D_0030A6F0[];
extern u8 D_0021F93A;
extern u8 D_0021F938;
extern u8 D_0021F939;
extern s32 gui_context_current(void);
extern void func_00498CF8(void);
extern void func_0049D280(s32 context, s32 count);
extern void func_0049C290(s32 context, s32 count);
extern void func_0049B148(s32 context, s32 mode);

/* Clears the three pending flags, removes the current player's selector and buttons, sets a
   30-unit delay and the closing state. */
void func_004BB958(void)
{
    s32 player = gui_context_current();
    State *menu = (State *)((u32)D_0030A6F0 + (u32)player * sizeof(State));
    func_00498CF8();
    D_0021F93A = 0;
    D_0021F938 = 0;
    D_0021F939 = 0;
    func_0049D280(player, 0);
    func_0049C290(player, 0);
    menu->delay = 30;
    menu->active = 1;
    func_0049B148(player, 0);
}
