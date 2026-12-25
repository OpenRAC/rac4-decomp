#include "common.h"
#include "names/core.h"
#include "names/level_00.h"

typedef struct Item Item;

typedef struct {
    u8 pad00[0x20];
    void (*f20)(Item *, s32, s32);
    u8 pad24[0x4];
    void (*f28)(Item *, s8 *);
    u8 pad2C[0x28];
    void (*f54)(Item *, s32);
    u8 pad58[0x8C];
    void (*fE4)(Item *);
} Methods;

struct Item {
    u8 pad00[0x58];
    Methods *f58;
};

typedef struct {
    u8 pad00[0xB0];
    Item *fB0;
    Item *fB4;
    Item *fB8;
    Item *fBC;
    Item *fC0[7];
    Item *fDC;
    Item *fE0;
    Item *fE4;
    u8 padE8[0xC];
    Item *fF4;
    Item *fF8;
    Item *fFC;
    Item *f100;
    Item *f104;
    Item *f108;
    Item *f10C;
    Item *f110;
    Item *f114;
    u8 pad118[0x26D - 0x118];
    u8 f26D;
    u8 f26E;
    u8 pad26F[0x27E - 0x26F];
    u8 f27E;
    u8 pad27F;
    s32 f280;
    u8 pad284[0x4];
    s32 f288;
    u8 f28C;
    u8 f28D;
    u8 f28E;
    u8 f28F;
} Menu;

typedef struct PalMultiplayerMenu PalMultiplayerMenu;

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 func_L00_005C9F50(s32 arg0);
extern void *func_L00_0070A0C8(void *arg0);
extern void *func_L00_0070A138(void *arg0);
extern void func_L00_0071B3C8(PalMultiplayerMenu *menu);
extern void func_L00_0071BE28(s32 arg0, s32 arg1, u32 arg2);
extern void func_L00_0071BEB8(void *, s32, s32, s32, u32);
extern s32 func_L00_00767A50(u8 *, s32);
extern u8 D_00220A20;
extern s8 D_00220A21;
extern s32 D_00221370[];
extern u8 *D_00221378[];
extern s32 mp_session;

/* Set up the multiplayer menu widgets and their captions. */
void func_L00_0074FF78(Menu *menu)
{
    s8 text[0x50];
    Item *item;
    s32 i;
    s32 on;

    func_L00_0071BE28((s32)menu, 0x18, 0xFFFFFFFF);
    for (i = 0; i < 13; i++) {
        item = menu->fC0[i];
        item->f58->f54(item, 0);
        item->f58->f20(item, 2, 0);
        item->f58->fE4(item);
    }
    menu->fF4->f58->f20(menu->fF4, 3, 0);
    menu->fF8->f58->f20(menu->fF8, 3, 0);
    menu->fFC->f58->f20(menu->fFC, 3, 0);
    menu->f100->f58->f20(menu->f100, 0, 0);
    menu->f104->f58->f20(menu->f104, 3, 0);
    menu->f108->f58->f20(menu->f108, 0, 0);
    menu->f10C->f58->f20(menu->f10C, 0, 0);
    menu->f110->f58->f20(menu->f110, 0, 0);
    menu->f114->f58->f20(menu->f114, 0, 0);
    menu->fBC->f58->f20(menu->fBC, 1, 0);
    func_L00_0071BEB8(menu, 0x43, 1, 0x15, 0x14);
    func_L00_0071BEB8(menu, 0x44, 2, 3, 0xFFFFFFFF);
    menu->fB4->f58->f20(menu->fB4, 1, 0);
    menu->fB8->f58->f20(menu->fB8, 1, 0);
    libc_sprintf(text, (s8 *)D_00221370, func_L00_005C9F50(0x1334), func_L00_005C9F50(0x1335));
    menu->fDC->f58->f28(menu->fDC, text);
    libc_sprintf(text, (s8 *)D_00221370, func_L00_005C9F50(0x1336), func_L00_005C9F50(0x1337));
    menu->fE0->f58->f28(menu->fE0, text);
    libc_sprintf(text, (s8 *)D_00221370, func_L00_005C9F50(0x3646), D_00221378);
    menu->fE4->f58->f28(menu->fE4, text);
    func_L00_0071B3C8((PalMultiplayerMenu *)menu);
    menu->f28E = 0;
    menu->f27E = 1;
    menu->f28F = 0;
    menu->f28D = 0;
    func_L00_00767A50(*(u8 **)(mp_session + 0x3C), 0);
    menu->f280 = -1;
    menu->f288 = -1;
    on = 1;
    D_00220A20 = on;
    D_00220A21 = on;
    func_L00_0070A0C8(menu->fB8);
    func_L00_0070A138(menu->fB4);
    menu->f28C = on;
    menu->f26E = on;
    menu->f26D = on;
}
