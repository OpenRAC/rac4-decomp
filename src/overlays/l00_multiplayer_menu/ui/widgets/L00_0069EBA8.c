#include "common.h"
#include "names/level_00.h"

typedef struct {
    u8 pad[0x14];
    s32 current_page;
} GuiPageStack;
typedef struct {
    s32 f0;
    GuiPageStack *page_stack;
} GuiManager;
extern GuiManager gui_manager_level[];
extern s32 func_00697568(s32);
extern s32 func_00697588(s32);
extern s32 func_0069DF18(s32);
extern GuiManager *func_L00_00698D80();
extern s32 func_L00_0069A5E0(s32, s32, s32, s32, s32, s32);

/* Takes an object from the current GUI table, attaches it through two further calls that each
   re-read the table, and returns whether both steps succeeded; returns 0 when there is no
   object. */
s32 func_L00_0069EBA8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    GuiManager *r;
    GuiPageStack *n;
    s32 obj;
    s32 ok = 0;
    s32 one;
    s32 t0;
    s32 t1;

    if (gui_manager_level[0].page_stack) r = gui_manager_level; else r = func_L00_00698D80();
    n = r->page_stack;
    obj = func_00697568(n ? *(s32 *)((u32)n + ((u32)n->current_page << 2)) : 0);
    one = ok + 1;
    if (obj != 0) {
        ok |= one;
        if (gui_manager_level[0].page_stack) r = gui_manager_level; else r = func_L00_00698D80();
        n = r->page_stack;
        t0 = func_0069DF18(func_00697588(n ? *(s32 *)((u32)n + ((u32)n->current_page << 2)) : 0)) != 0;
        ok = ok & t0;
        if (gui_manager_level[0].page_stack) r = gui_manager_level; else r = func_L00_00698D80();
        n = r->page_stack;
        t1 = func_L00_0069A5E0(obj, func_00697588(n ? *(s32 *)((u32)n + ((u32)n->current_page << 2)) : 0),
                                arg0, arg1, arg2, arg3) != 0;
        ok = ok & t1;
    }
    return ok;
}
