#include "common.h"
#include "pal/multiplayer_menu_items.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x20];
    s32 (*setState)(PalMenuItem *, s32, s32);
    u8 pad24[0x24];
    void (*scale)(PalMenuItem *, f32, f32);
    u8 pad4C[8];
    void (*select)(PalMenuItem *, s32);
    u8 pad58[0x28];
    s32 (*setItems)(PalMenuItem *, s32, const char **);
    u8 pad84[0x1C];
    void (*enable)(PalMenuItem *, s32);
    u8 padA4[0x40];
    void (*clear)(PalMenuItem *);
    void (*label)(PalMenuItem *, const char *);
    u8 padEC[0x34];
    f32 (*width)(PalMenuItem *);
} Methods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 pad244[0x1C];
    s32 count, index, selected;
} Screen;

typedef struct {
    u8 pad00[0xBD];
    u8 xBD;
} State;

extern State D_00171DB8;
extern u8 D_00220AD0, D_00220AD1;
typedef struct {
    s32 id;
    u8 pad04[4];
    char name[16];
} Entry;

extern Entry D_001E0CF0[];
extern char D_L00_004ECAA0[][64], D_L00_004EDAA0[][64];
extern void func_L00_005C2988(s32, s32, s32);
extern f32 func_L00_0069C148(s32);
extern s32 gui_element_set_visible(s32, s32);
extern void text_copy_truncated(char *, const char *, s32, f32, f32, f32);
extern void func_L00_0071BE28(s32, s32, u32);
extern void func_L00_0071FFC0(s32, f32, f32);
extern const char *func_0045E850(s32);
extern void *func_L00_0070A0C8(void *);
extern void *func_L00_0070A138(void *);

static inline void scale(PalMenuItem *item, f32 factor)
{
    ((Methods *)item->f58)->scale(item, factor, factor);
}

/* Populate the list from the eleven stored profiles and fit each displayed name. */
void func_L00_0075B8E8(Screen *p)
{
    PalMultiplayerMenu *menu = &p->menu;
    s32 i;

    func_L00_0071BE28((s32)menu, 0x36, 0xFFFFFFFF);
    func_L00_0071FD20(menu, 2, 1, 0x32, 0x33);
    func_L00_0071FD20(menu, 3, 2, 3, 4);
    gui_element_set_visible(menu->f240 | 0x23, 0);
    gui_element_set_visible(menu->f240 | 0x24, 0);
    gui_element_set_visible(menu->f240 | 0x22, 0);
    gui_element_set_visible(menu->f240 | 0x51, 0);
    ((Methods *)menu->fB0[2]->f58)->setState(menu->fB0[2], 1, 0);
    func_L00_0071F230(menu);
    if (D_00171DB8.xBD == 3) {
        f32 factor = 0.9f;
        scale(menu->fB0[22], factor);
        scale(menu->fB0[23], factor);
    } else if (D_00171DB8.xBD == 5) {
        ((Methods *)menu->fB0[23]->f58)->label(menu->fB0[23], func_0045E850(0x23C1));
    }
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
            names[k] = D_L00_004ECAA0[k];
        }
        for (k = 0; k < 11; k++) {
            entry = &D_001E0CF0[k];
            if (entry->id >= 0) {
                f32 f;
                char *src, *dst;
                func_L00_005C2988((s32)D_L00_004EDAA0[p->count], (s32)entry->name, 16);
                dst = D_L00_004ECAA0[p->count];
                src = D_L00_004EDAA0[p->count];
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
        D_00220AD0 = 1;
        D_00220AD1 = 1;
        func_L00_0070A0C8(menu->fB0[0]);
        func_L00_0070A138(menu->fB0[1]);
    }
}
