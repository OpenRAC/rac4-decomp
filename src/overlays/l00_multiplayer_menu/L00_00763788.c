/* PAL donor: src/pal/overlays/l00_multiplayer_menu/L00_00768798.c at 4e2a09e9a934ff532f731abd12de293f5320433d. */
#include "common.h"
typedef struct MenuItem {
    u8 pad00[0x58];
    void *f58;
} MenuItem;
typedef struct {
    u8 pad00[0xB0];
    MenuItem *fB0[(0x240 - 0xB0) / 4];
    s32 f240;
} MultiplayerMenu;
#include "vu0.h"

typedef struct {
    MultiplayerMenu menu;
    u8 pad244[0x1C];
    s32 *first, *second;
    s32 f268;
    u32 count;
    u8 enabled[7], pending;
} Screen;

typedef struct {
    u8 pad00[0x20];
    s32 (*setState)(MenuItem *, s32, s32);
    u8 pad24[0x5C];
    s32 (*setItems)(MenuItem *, s32, void *);
    u8 pad84[0x20];
    void (*setValue)(MenuItem *, s32);
    u8 padA8[4];
    u8 padAC[0x20];
    s32 (*disable)(MenuItem *, s32);
} ListMethods;

typedef struct {
    s32 id;
    const char *text;
} Label;

extern s32 D_002213C8, D_002213CC;
extern void func_L00_0071B3C8(MultiplayerMenu *);
extern void func_L00_0071B8E8(MultiplayerMenu *, s32, s32);
extern void func_L00_0071BEB8(MultiplayerMenu *, s32, s32, s32, u32);
extern vu0_q D_L00_00221700;
vu0_q *D_L00_00221710 __attribute__((weak)) = &D_L00_00221700;
extern s32 func_L00_007647B0(s32);
extern void func_L00_0071BAF8(u8 *);
extern void func_L00_0071BB90(void *, s32, u32);
extern s32 func_L00_0069BED8(s32, f32, f32);
extern void *func_0011A518(void *, s32, u32);
extern const char *func_0045E038(s32);
extern s32 func_L00_0069D318(s32, u32);
extern const char *func_L00_006F5728(s32);
extern s32 func_L00_00764660(void);
extern s32 *func_L00_00764668(void);
extern void func_L00_00717B50(s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_L00_00753158(vu0_q);

typedef struct { Label entries[3]; } Labels;

/* Populate both option lists, disable unavailable entries and restore the selections. */
void func_L00_00763788(Screen *p) {
    MultiplayerMenu *menu = &p->menu;
    u32 i;

    func_L00_007647B0(7);
    p->pending = 0;
    func_L00_0071BAF8((u8 *)menu);
    func_L00_0071BB90(menu, 0x14, 0xFFFFFFFF);
    func_L00_0069BED8(menu->f240, 0.0f, 0.0f);
    {
        Labels labels, initial;
        func_0011A518(&initial.entries[0], 0, sizeof(Label));
        initial.entries[0].id = 0x1B;
        initial.entries[0].text = func_0045E038(0x3443);
        func_0011A518(&initial.entries[1], 0, sizeof(Label));
        initial.entries[1].id = 0x15;
        initial.entries[1].text = func_0045E038(0x177);
        func_0011A518(&initial.entries[2], 0, sizeof(Label));
        initial.entries[2].id = 0x16;
        initial.entries[2].text = func_0045E038(0x32CC);
        labels = initial;
        for (i = 0; i < 3; i++)
            func_L00_0069D318(menu->f240 | labels.entries[i].id, (u32)labels.entries[i].text);
        {
            const char *opts[10] = {
                func_L00_006F5728(0), func_L00_006F5728(1), func_L00_006F5728(2),
                func_L00_006F5728(3), func_L00_006F5728(4), func_L00_006F5728(5),
                func_L00_006F5728(6), func_L00_006F5728(7), func_L00_006F5728(8),
                func_L00_006F5728(9)
            };
            func_L00_0071B3C8(menu);
            ((ListMethods *)menu->fB0[0]->f58)->setItems(menu->fB0[0], p->count > 10 ? 10 : p->count, opts);
            {
                s32 state = p->enabled[0] ? 4 : 3;
                ((ListMethods *)menu->fB0[0]->f58)->setState(menu->fB0[0], state, 0);
            }
            D_002213CC = 0;
            if ((*(s32 **)((u8 *)p + 0x260))) {
                D_002213CC = *(*(s32 **)((u8 *)p + 0x260));
                ((ListMethods *)(*(MenuItem **)((u8 *)menu + 0xB0))->f58)->setValue((*(MenuItem **)((u8 *)menu + 0xB0)), *(*(s32 **)((u8 *)p + 0x260)));
            }
            {
                s32 state = p->enabled[1] ? 4 : 3;
                ((ListMethods *)menu->fB0[1]->f58)->setState(menu->fB0[1], state, 0);
            }
            ((ListMethods *)menu->fB0[1]->f58)->setItems(menu->fB0[1], func_L00_00764660(), func_L00_00764668());
            if (!p->enabled[2]) ((ListMethods *)menu->fB0[1]->f58)->disable(menu->fB0[1], 7);
            if (!p->enabled[4]) ((ListMethods *)menu->fB0[1]->f58)->disable(menu->fB0[1], 19);
            if (!p->enabled[3]) ((ListMethods *)menu->fB0[1]->f58)->disable(menu->fB0[1], 18);
            if (!p->enabled[6]) ((ListMethods *)menu->fB0[1]->f58)->disable(menu->fB0[1], 20);
            if (!p->enabled[5]) ((ListMethods *)menu->fB0[1]->f58)->disable(menu->fB0[1], 21);
            D_002213C8 = 0;
            if ((*(s32 **)((u8 *)p + 0x264))) {
                ((ListMethods *)menu->fB0[1]->f58)->setValue(menu->fB0[1], *(*(s32 **)((u8 *)p + 0x264)));
                D_002213C8 = *(*(s32 **)((u8 *)p + 0x264));
            }
        }
    }
    if (p->enabled[0]) func_L00_0071B8E8(menu, 0, 0);
    else if (p->enabled[1]) func_L00_0071B8E8(menu, 1, 0);
    else func_L00_0071B8E8(menu, -1, 0);
    func_L00_0071BEB8(menu, 0x48, 3, 0x11, 0xFFFFFFFF);
    func_L00_00717B50(D_002213C8, D_002213CC, 150, 362, 80, 260, 0.05f, -0.715f, -3.5f);
    func_L00_00753158(*D_L00_00221710);
}
