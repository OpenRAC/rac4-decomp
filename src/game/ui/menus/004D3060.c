#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 mode;
    u8 pad[0x4B];
    u8 active;
} State;
extern State pause_menu;
extern s32 D_002214D0;
extern void *D_0021DDCC;
u8 D_0021FB2C = 0;
extern void func_0047EF38(void), func_00489458(s32), voice_streams_pause_all(void *, s32), func_00501498(void *), func_004E21D8(u32, s32, void *), pad_reset_input(void *);
extern s32 func_00158868(s32), func_0049B120(s32), func_00157F98(void), gui_context_current(void), gui_context_select(s32), func_00505C90(void *);
extern void *func_004D36E0(void);
/* Opens the pause menu: suspends HUD, sound and input handling, records the requested page
   unless one is active, and registers its screen under context 4. */
void func_004D3060(s32 page)
{
    s32 old;
    func_0047EF38();
    func_00158868(0xCD);
    if (func_0049B120(0) != 24)
        func_00489458(0);
    voice_streams_pause_all(&D_002214D0, 1);
    func_00157F98();
    if (!pause_menu.active)
        pause_menu.mode = page;
    old = gui_context_current();
    gui_context_select(4);
    func_00501498(func_004D36E0());
    func_00505C90(func_004D36E0());
    gui_context_select(old);
    if (D_0021FB2C) {
        D_0021FB2C = 0;
        func_004E21D8(0xFFFFFFFFU, 0, 0);
    }
    if (D_0021DDCC)
        pad_reset_input(D_0021DDCC);
}
