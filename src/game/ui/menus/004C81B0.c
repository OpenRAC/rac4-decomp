#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern s32 gui_context_select(s32);
extern void *func_004C5670(s32);
extern void func_00501498(void *);
extern s32 func_00505C90(void *);
extern void func_00497980(s32);
extern u8 D_0021F8E8;
typedef struct Type1 {
    char pad[0x10];
    s32 f10;
    char pad14[0xB1C];
} Type1;
extern Type1 challenge_menus[];

/* Reset the selected descriptor, restore the slot and mark its state pending. */
void func_004C81B0(s32 index)
{
    s32 saved = gui_context_current();
    gui_context_select(index);
    func_00501498(func_004C5670(index));
    func_00505C90(func_004C5670(index));
    gui_context_select(saved);
    if (!D_0021F8E8)
        func_00497980(5);
    else
        D_0021F8E8 = 0;
    challenge_menus[index].f10 |= 4;
}
