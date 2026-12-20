#include "common.h"

/* PAL donor: src/pal/overlays/l00_multiplayer_menu/L00_00728D00.c (4400fd65). */
typedef struct {
    u8 pad00[4];
    s32 f4;
    u8 pad08[0x50];
    void *f58;
} MenuItem;

typedef struct {
    u8 pad00[0xB0];
    MenuItem *fB0[(0x230 - 0xB0) / 4];
    s32 f230;
    u8 pad234[0x10];
} Menu;
extern s32 func_L00_0071B8E8(Menu *, s32, s32);


typedef struct {
    u8 pad00[0x20];
    s32 (*setState)(MenuItem *, s32, s32);
} Methods;

typedef struct {
    Menu menu;
    u8 pad244[0x24];
    s32 f268;
} ButtonMenu;

extern s32 func_L00_007647B0(s32);

s32 func_L00_00724B90(ButtonMenu *p, s32 button) {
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
                func_L00_0071B8E8(&p->menu, 15, 0);
            } else {
                func_L00_0071B8E8(&p->menu, 14, 0);
            }
            func_L00_007647B0(0xA1);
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
                func_L00_0071B8E8(&p->menu, 12, 0);
            } else {
                func_L00_0071B8E8(&p->menu, 13, 0);
            }
            func_L00_007647B0(0xA1);
            return 1;
        }
    }
    return 0;
}
