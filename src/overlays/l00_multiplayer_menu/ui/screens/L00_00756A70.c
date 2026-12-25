/* PAL donor: src/pal/overlays/l00_multiplayer_menu/ui/screens/L00_0075B8E8.c at 644415c01fe78ac8dadef4f519cb3e5bfe433537. */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct MenuItem {
    u8 pad00[0x58];
    void *f58;
} MenuItem;

typedef struct {
    u8 pad00[0xB0];
    MenuItem *fB0[(0x240 - 0xB0) / 4];
    s32 f240;
} MultiplayerMenu;

typedef struct {
    u8 pad00[0x20];
    s32 (*setState)(MenuItem *, s32, s32);
    u8 pad24[0x80 - 0x24];
    s32 (*setItems)(MenuItem *, s32, const char **);
    u8 pad84[0x1C];
    void (*enable)(MenuItem *, s32);
    u8 padA4[0x40];
    void (*clear)(MenuItem *);
    u8 padE8[0x120 - 0xE8];
    f32 (*width)(MenuItem *);
} Methods;

typedef struct {
    MultiplayerMenu menu;
    u8 pad244[0x1C];
    s32 count, index, selected;
} Screen;

extern u8 D_00220A20, D_00220A21;
typedef struct {
    s32 id;
    u8 pad04[4];
    char name[16];
} Entry;

extern Entry mp_listed_players[];
extern char D_L00_004EC590[][64], D_L00_004ED590[][64];
extern void text_from_utf8_n_mp(s32, s32, s32);
extern f32 func_L00_0069C148(s32);
extern s32 gui_element_set_visible(s32, s32);
extern void text_copy_truncated(char *, const char *, s32, f32, f32, f32);
extern void func_L00_0071BE28(s32, s32, u32);
extern void func_L00_0071BEB8(MultiplayerMenu *, s32, s32, s32, s32);
extern void func_L00_0071B3C8(MultiplayerMenu *);
extern void *func_L00_0070A0C8(void *);
extern void *func_L00_0070A138(void *);

/* Populate the list from the eleven stored profiles and fit each displayed name. */
void func_L00_00756A70(Screen *p) {
    MultiplayerMenu *menu = &p->menu;
    s32 i;

    func_L00_0071BE28((s32)menu, 0x36, 0xFFFFFFFF);
    func_L00_0071BEB8(menu, 2, 1, 0x32, 0x33);
    func_L00_0071BEB8(menu, 3, 2, 3, 4);
    gui_element_set_visible(menu->f240 | 0x23, 0);
    gui_element_set_visible(menu->f240 | 0x24, 0);
    gui_element_set_visible(menu->f240 | 0x22, 0);
    gui_element_set_visible(menu->f240 | 0x51, 0);
    ((Methods *)menu->fB0[2]->f58)->setState(menu->fB0[2], 1, 0);
    func_L00_0071B3C8(menu);
    for (i = 0; i < 11; i++) {
        ((Methods *)menu->fB0[8 + i]->f58)->clear(menu->fB0[8 + i]);
    }
    ((Methods *)menu->fB0[20]->f58)->setState(menu->fB0[20], 1, 0);
    p->index = -1;
    p->selected = -1;
    p->count = 0;
    {
        s32 capacity = 11;
        const char *names[capacity];
        Entry *entry;
        s32 k;
        for (k = capacity - 1; k >= 0; k--) {
            names[k] = D_L00_004EC590[k];
        }
        for (k = 0; k < 11; k++) {
            entry = &mp_listed_players[k];
            if (entry->id >= 0) {
                f32 f;
                char *src, *dst;
                text_from_utf8_n_mp((s32)D_L00_004ED590[p->count], (s32)entry->name, 16);
                dst = D_L00_004EC590[p->count];
                src = D_L00_004ED590[p->count];
                f = ((Methods *)menu->fB0[4]->f58)->width(menu->fB0[4]);
                text_copy_truncated(dst, src, 0, f, func_L00_0069C148(menu->f240 | 0x2F), 0.95f);
                p->count++;
            }
        }
        ((Methods *)menu->fB0[4]->f58)->setItems(menu->fB0[4], p->count, names);
        {
            s32 state = p->count > 0 ? 4 : 2;
            ((Methods *)menu->fB0[4]->f58)->setState(menu->fB0[4], state, 0);
        }
        ((Methods *)menu->fB0[4]->f58)->enable(menu->fB0[4], 1);
        ((Methods *)menu->fB0[1]->f58)->setState(menu->fB0[1], 1, 0);
        ((Methods *)menu->fB0[0]->f58)->setState(menu->fB0[0], 1, 0);
        D_00220A20 = 1;
        D_00220A21 = 1;
        func_L00_0070A0C8(menu->fB0[0]);
        func_L00_0070A138(menu->fB0[1]);
    }
}
