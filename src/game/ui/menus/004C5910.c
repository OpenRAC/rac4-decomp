#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { char _p[0xC]; u8 fC; char _pd[3]; s32 f10; char _p14[0xB1C]; } St;
extern St challenge_menus[];
extern s32 D_002218C8;
s32 gui_context_current(void);
void func_0049C4B0(s32, s32, s32, s32);
void func_004C8118(void);
void func_00497EB8(s32, s32);
void func_0049B0D8(s32);
/* Clears the current menu record's flags, detaches its binding and closes the screen, by
   func_00497EB8 when byte 0xC is set and func_0049B0D8 otherwise. */
void func_004C5910(void) {
    s32 context = gui_context_current();
    St *menu;
    challenge_menus[context].f10 = 0;
    menu = &challenge_menus[context];
    func_0049C4B0(context, 0, D_002218C8, 0);
    func_004C8118();
    if (menu->fC != 0) {
        func_00497EB8(context, 0);
    } else {
        func_0049B0D8(context);
    }
}
