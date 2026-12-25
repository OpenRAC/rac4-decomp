#include "pal/l00_menu_choices.h"
#include "names/pal/levels.h"

typedef struct {
    PalMenuItemMethods base;
    u8 pad24[0x80 - 0x24];
    s32 (*set)(PalMenuItem *, s32, char **);
    u8 pad84[0xA0 - 0x84];
    void (*enable)(PalMenuItem *, s32);
} ModeMethods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 p244[0x1C];
    u8 active;
    s32 index, count;
    u8 single;
    s32 selection;
    u8 p274[0x5c4];
    u8 flag838;
    u8 p839[0x5cb];
    u8 flagE04;
} Menu;
typedef struct {
    u8 pad[0x3c];
    u8 *data;
} State;
extern State *D_L00_002234A4;
extern void popup_menu_layout(Menu *);
extern s32 func_00506000(s32, s32);
extern s32 func_L00_007697C0(s32);
extern char *func_0045E850(int);
extern s32 func_L00_0076CA60(u8 *, s32);
void func_L00_0073DCE8(Menu *m) {
    func_L00_0071BAF8((u8 *)&m->menu);
    func_L00_0071BB90(&m->menu, 22, 0xffffffffu);
    if (m->single)
        m->count = 1;
    else
        m->count = 4;
    popup_menu_layout(m);
    func_00506000(m->menu.f240 | 0x23, 0);
    func_00506000(m->menu.f240 | 0x21, 0);
    func_00506000(m->menu.f240 | 0x19, 0);
    func_00506000(m->menu.f240 | 0x18, 0);
    func_L00_0071F230(&m->menu);
    func_L00_007697C0(186);
    ((ModeMethods *)m->menu.fB0[1]->f58)->enable(m->menu.fB0[1], 1);
    if (m->single) {
        char *one[] = {func_0045E850(0xfcd)};
        ((ModeMethods *)m->menu.fB0[1]->f58)->set(m->menu.fB0[1], 1, one);
    } else {
        char *four[] = {func_0045E850(0xfc1), func_0045E850(0xfcd), func_0045E850(0x10ed),
                        func_0045E850(0xfd0)};
        PalMenuItem *item = m->menu.fB0[1];
        ((ModeMethods *)item->f58)->set(item, 4, four);
    }
    func_L00_0076CA60(D_L00_002234A4->data, 0);
    m->flag838 = 1;
    m->flagE04 = 1;
    m->selection = -1;
    m->index = -1;
    m->active = 1;
}
