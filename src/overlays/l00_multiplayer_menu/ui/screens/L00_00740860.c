#include "common.h"

typedef struct MenuItem MenuItem;

typedef struct {
    u8 pad0[0x48];
    void (*setScale)(MenuItem *, f32, f32);      /* 0x48 */
    u8 pad4C[0x8];
    void (*setMode)(MenuItem *, s32);            /* 0x54 */
    void (*setAlpha)(MenuItem *, f32, f32, s32); /* 0x58 */
} MenuItemVtbl;

struct MenuItem {
    u8 pad0[0x58];
    MenuItemVtbl *vtbl; /* 0x58 */
};

typedef struct {
    u8 pad0[0xB0];
    MenuItem *keys[0x35]; /* 0xB0 */
    u8 pad184[0xDC];
    s32 unk260;            /* 0x260 */
    u8 unk264;
    u8 unk265;
    s8 unk266;
    u8 unk267;
    u8 basic_layout;
    u8 pad269[3];
    u32 unk26C;
    s32 layout_group;
    s16 unk274;
    u8 pad276[0xE2];
    s32 unk358;
    u8 unk35C;
} Menu;

typedef struct {
    f32 v[6];
} Floats6;

extern Floats6 D_004BD660;
extern u8 D_00171DF5[];
extern u8 D_004EBA30[];
extern u8 D_004EBC50[];
extern u8 D_004EBE68[];
extern u8 D_004EC080[];
extern u8 D_004EC298[];

void func_L00_007647B0(s32);
void func_L00_0071BAF8(Menu *);
void func_L00_0071BB90(Menu *, s32, u32);
void func_L00_0073FAC8(void);
void func_L00_0073FB40(u8 *, s32);
void func_L00_0071B3C8(Menu *);
void func_L00_007410B8(Menu *);

/* Opens the keyboard screen: picks a key layout from the language byte (or the basic one when
   the screen's flag asks for it), sets up the keys and their entry animation, and resets the
   typing state. */
void func_L00_00740860(Menu *menu) {
    Floats6 tail_delays;
    MenuItem **key;
    s32 i;

    if (menu->unk264 != 0) {
        func_L00_007647B0(0xA);
    }
    func_L00_0071BAF8(menu);
    func_L00_0071BB90(menu, 0xA3, 0xFFFFFFFF);
    func_L00_0073FAC8();
    if (menu->basic_layout != 0) {
        menu->layout_group = 2;
        func_L00_0073FB40(D_004EBA30, 2);
    } else {
        switch (D_00171DF5[0]) {
        case 2:
            menu->layout_group = 3;
            func_L00_0073FB40(D_004EBC50, 3);
            menu->keys[0x34]->vtbl->setScale(menu->keys[0x34], 0.9f, 0.9f);
            break;
        case 3:
            menu->layout_group = 3;
            func_L00_0073FB40(D_004EBE68, 3);
            break;
        case 4:
            menu->layout_group = 3;
            func_L00_0073FB40(D_004EC080, 3);
            break;
        case 5:
            menu->layout_group = 4;
            func_L00_0073FB40(D_004EC298, 4);
            break;
        case 0:
        case 1:
        default:
            menu->layout_group = 2;
            func_L00_0073FB40(D_004EBA30, 2);
            break;
        }
    }
    func_L00_0071B3C8(menu);
    tail_delays = D_004BD660;
    for (i = 0, key = menu->keys; i < 0x35; key++, i++) {
        if (i < 0x2F) {
            (*key)->vtbl->setMode(*key, 0);
            (*key)->vtbl->setAlpha(*key, 1.0f, 0.0f, 0);
        } else {
            f32 v = tail_delays.v[i - 0x2F];
            (*key)->vtbl->setMode(*key, 0);
            (*key)->vtbl->setAlpha(*key, v, 0.0f, 1);
        }
    }
    menu->unk265 = 0;
    menu->unk267 = 0;
    menu->unk274 = 0;
    menu->unk358 = 0;
    {
        s32 one = 1;
        menu->unk266 = one;
        menu->unk26C = one;
    }
    func_L00_007410B8(menu);
    menu->unk35C = 0;
    menu->unk260 = -1;
}
