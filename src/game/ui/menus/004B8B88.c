#include "common.h"
#include "names/game.h"

extern s32 func_004983E8(s32 mode);
extern s32 gui_context_current(void);
extern void func_0049B208(s32 context);
extern void func_004B8B20(s32 forward);
extern void func_004B8AA8(s32 forward);
extern void func_004B8C20(void);

/* Reads menu input 6 and acts on it: back, tab changes (func_004B8AA8 and func_004B8B20) or
   closing the menus. */
void func_004B8B88(void)
{
    s32 forward = 0;

    switch (func_004983E8(6)) {
    case 2:
        func_0049B208(gui_context_current());
        break;
    case 7:
        forward = 1;
    case 1:
    case 8:
        func_004B8B20(forward);
        break;
    case 5:
        forward = 1;
    case 6:
        func_004B8AA8(forward);
        break;
    case 13:
        func_004B8C20();
        break;
    }
}
