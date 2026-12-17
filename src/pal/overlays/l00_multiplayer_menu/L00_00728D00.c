#include "pal/multiplayer_menu_items.h"

typedef struct {
    u8 pad00[0x20];
    s32 (*setState)(PalMenuItem *, s32, s32);
} Methods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 pad244[0x24];
    s32 f268;
} ButtonMenu;

extern s32 func_L00_007697C0(s32);

s32 func_L00_00728D00(ButtonMenu *p, s32 button)
{
    if (button == 3 || button == 4) {
        switch (p->menu.f230) {
        case 3:
        case 10:
        case 11:
        case 12:
        case 13:
            ((Methods *)p->menu.fB0[3]->f58)->setState(p->menu.fB0[3], p->f268 > 0 ? 2 : 3, 0);
            ((Methods *)p->menu.fB0[10]->f58)->setState(p->menu.fB0[10], 2, 0);
            if (p->menu.fB0[11]->f4 != 3) {
                ((Methods *)p->menu.fB0[11]->f58)->setState(p->menu.fB0[11], 2, 0);
            }
            ((Methods *)p->menu.fB0[12]->f58)->setState(p->menu.fB0[12], 2, 0);
            ((Methods *)p->menu.fB0[13]->f58)->setState(p->menu.fB0[13], 2, 0);
            ((Methods *)p->menu.fB0[14]->f58)->setState(p->menu.fB0[14], 4, 0);
            ((Methods *)p->menu.fB0[15]->f58)->setState(p->menu.fB0[15], 4, 0);
            if (p->menu.f230 == 13) {
                func_L00_0071F750(&p->menu, 15, 0);
            } else {
                func_L00_0071F750(&p->menu, 14, 0);
            }
            func_L00_007697C0(0xA1);
            return 1;
        case 14:
        case 15:
            ((Methods *)p->menu.fB0[3]->f58)->setState(p->menu.fB0[3], p->f268 > 0 ? 4 : 3, 0);
            ((Methods *)p->menu.fB0[10]->f58)->setState(p->menu.fB0[10], 4, 0);
            if (p->menu.fB0[11]->f4 != 3) {
                ((Methods *)p->menu.fB0[11]->f58)->setState(p->menu.fB0[11], 4, 0);
            }
            ((Methods *)p->menu.fB0[12]->f58)->setState(p->menu.fB0[12], 4, 0);
            ((Methods *)p->menu.fB0[13]->f58)->setState(p->menu.fB0[13], 4, 0);
            ((Methods *)p->menu.fB0[14]->f58)->setState(p->menu.fB0[14], 2, 0);
            ((Methods *)p->menu.fB0[15]->f58)->setState(p->menu.fB0[15], 2, 0);
            if (p->menu.f230 == 14) {
                func_L00_0071F750(&p->menu, 12, 0);
            } else {
                func_L00_0071F750(&p->menu, 13, 0);
            }
            func_L00_007697C0(0xA1);
            return 1;
        }
    }
    return 0;
}
