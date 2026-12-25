#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x8];
    s32 f8;
    char _pC[0x5C];
    s32 f68;
    s32 f6C;
    s32 f70;
};

extern s32 func_0045DE00(void);
extern void func_00499CE0(s32 arg0);
extern void func_0049B0D8(s32 arg0);
extern void func_0049C4B0(s32, s32, s32, s32);
extern void func_004C5570(void);
extern s32 gui_context_current(void);
extern s32 D_00221880;
extern s32 D_00221888;
extern Type1 weapon_mod_menus[];

/* Resets the current context's weapon mod screen: detaches its four bindings, frees its three
   images and closes the screen. */
void func_004C1E98(void) {
    s32 context;
    Type1 *menu;

    func_0045DE00();
    context = gui_context_current();
    menu = &weapon_mod_menus[context];
    menu->f8 = 0;
    func_0049C4B0(context, 0, D_00221880, 0);
    func_0049C4B0(context, 1, D_00221880, 0);
    func_0049C4B0(context, 2, D_00221888, 0);
    func_0049C4B0(context, 3, D_00221888, 0);
    func_004C5570();
    if (menu->f70 != 0) {
        func_00499CE0(menu->f70);
        menu->f70 = 0;
    }
    if (menu->f68 != 0) {
        func_00499CE0(menu->f68);
        menu->f68 = 0;
    }
    if (menu->f6C != 0) {
        func_00499CE0(menu->f6C);
        menu->f6C = 0;
    }
    func_0049B0D8(context);
}
