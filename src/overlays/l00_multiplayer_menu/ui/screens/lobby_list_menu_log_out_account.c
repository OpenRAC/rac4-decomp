#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_00765A40(s32);
extern s32 func_L00_005C9F50(s32);
extern s32 func_L00_0077C668(s32);
extern u8 *mp_session;

typedef struct WidgetMethods { u8 pad[0xE8]; void (*set_text)(void *, s32); } WidgetMethods;
typedef struct Widget { u8 pad[0x58]; WidgetMethods *vtable; } Widget;
typedef struct LobbyListMenu { u8 pad[0x100]; Widget *f100; } LobbyListMenu;

// Show menu text 0xF79, then 0xF7A or 0xF7B depending on func_00765A40's result.
s32 lobby_list_menu_log_out_account(LobbyListMenu *menu) {
    WidgetMethods *t;
    s32 succeeded;
    func_L00_0077C668(*(s32 *)(mp_session + 0x68));
    t = menu->f100->vtable;
    t->set_text(menu->f100, func_L00_005C9F50(0xF79));
    succeeded = func_00765A40(*(s32 *)(mp_session + 0x34));
    if (succeeded != 0) {
        t = menu->f100->vtable;
        t->set_text(menu->f100, func_L00_005C9F50(0xF7A));
    } else {
        t = menu->f100->vtable;
        t->set_text(menu->f100, func_L00_005C9F50(0xF7B));
    }
    return succeeded;
}
