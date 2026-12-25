#include "common.h"
#include "names/game.h"

// Call different function based on argument, then modify structure
extern void func_00497980(s32);
extern s32 gui_context_current(void);
extern void func_004A1310(void *);
extern void func_004A1358(void *);
extern s32 D_30B358[];

/* Steps the current context's menu list one way when backward is set and the other way when not,
   plays sound 9 if the list has entries and sets flag bits 0 and 2. */
void destination_menu_move_cursor(s32 backward) {
    s32 *menu;
    void *list;
    s32 context;
    
    context = gui_context_current();
    menu = (s32 *)((context * 0x258) + (s32)&D_30B358[0]);
    
    if (backward != 0) {
        list = (u8 *)menu + 0x1EC;
        func_004A1310(list);
    } else {
        list = (u8 *)menu + 0x1EC;
        func_004A1358(list);
    }
    
    if (*(s32 *)((u8 *)list + 0x50) > 0) {
        func_00497980(9);
    }
    
    *((s32 *)menu + 1) = *((s32 *)menu + 1) | 5;
}
