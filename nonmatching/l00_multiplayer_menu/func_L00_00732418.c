/*
 * SIZE ours 1088 / disc 1100. The menu-record frame, stack spills and construction order differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_00732418 nonmatching/l00_multiplayer_menu/func_L00_00732418.c --diff
 */
#include "common.h"

extern void *func_L00_0071AEF0(void *);
extern void func_L00_0071ADF0(void *, u32, s32, char *);
extern void func_L00_0071AE38(void *, u32, s32, s32, s32, s32);
extern void func_L00_0071AFE8(void *, void *);
extern s32 func_0045E038(s32);
extern u8 D_004BC558[], D_00220FF8[];

/* Builds the ten records for this menu and initializes its selection state. */
void *func_L00_00732418(u8 *menu) {
    struct { u32 items[7]; } choices, entries;
    s32 list[24], choice[16], l0[16], l1[16], l2[16];
    s32 records[5][0x44];
    struct {
        s32 header[17];
        s32 count;
        s32 *items[10];
        u8 padding[0x1D0 - 0x70];
    } registration;
    s32 mode;
    s32 text;

    func_L00_0071AEF0(menu);
    entries.items[0] = 0x5900002D;
    entries.items[1] = 0x5900002C;
    entries.items[2] = 0x5900002B;
    entries.items[3] = 0x5900002A;
    entries.items[4] = 0x59000028;
    entries.items[5] = 0x59000027;
    entries.items[6] = 0x59000026;
    choices = entries;
    *(u8 **)(menu + 0x58) = D_004BC558;
    *(s32 *)(menu + 0x238) = -1;
    *(u8 **)(menu + 0x24C) = menu + 0x13B0;
    *(s32 *)(menu + 0x23C) = 17;
    *(s32 *)(menu + 0x240) = 0x59000000;
    list[0] = -1;
    func_L00_0071ADF0(list, -1, 0, NULL);
    list[0] = 12;
    list[1] = 7;
    list[16] = 0x59000010;
    list[18] = (s32)choices.items;
    list[19] = 0;
    list[20] = 0;
    choice[0] = -1;
    func_L00_0071ADF0(choice, 13, *(s32 *)(menu + 0x240) | 0x22, NULL);
    choice[0] = 0;
    l0[0] = -1;
    func_L00_0071ADF0(l0, 12, *(s32 *)(menu + 0x240) | 0x21, NULL);
    l0[0] = 0;
    l1[0] = -1;
    func_L00_0071ADF0(l1, 11, *(s32 *)(menu + 0x240) | 0x20, NULL);
    l1[0] = 0;
    l2[0] = -1;
    func_L00_0071ADF0(l2, 10, *(s32 *)(menu + 0x240) | 0x1F, NULL);
    l2[0] = 0;
    mode = *(s32 *)(menu + 0x240) | 0x1D;
    records[0][0] = -1;
    func_L00_0071ADF0(records[0], -1, 0, NULL);
    func_L00_0071AE38(records[0], -1, 0, 0, mode, (s32)D_00220FF8);
    mode = *(s32 *)(menu + 0x240) | 0x1C;
    text = func_0045E038(0x2EAD);
    records[1][0] = -1;
    func_L00_0071ADF0(records[1], -1, 0, NULL);
    func_L00_0071AE38(records[1], -1, 0, 0, mode, text);
    mode = *(s32 *)(menu + 0x240) | 0x1B;
    text = func_0045E038(0x12C1);
    records[2][0] = -1;
    func_L00_0071ADF0(records[2], -1, 0, NULL);
    func_L00_0071AE38(records[2], -1, 0, 0, mode, text);
    mode = *(s32 *)(menu + 0x240) | 0x1A;
    text = func_0045E038(0x23C6);
    records[3][0] = -1;
    func_L00_0071ADF0(records[3], -1, 0, NULL);
    func_L00_0071AE38(records[3], -1, 0, 0, mode, text);
    mode = *(s32 *)(menu + 0x240) | 0x19;
    text = func_0045E038(0x23C1);
    records[4][0] = -1;
    func_L00_0071ADF0(records[4], -1, 0, NULL);
    func_L00_0071AE38(records[4], -1, 0, 0, mode, text);
    registration.header[0] = -1;
    func_L00_0071ADF0(&registration, -1, 0, NULL);
    registration.header[16] = -1;
    registration.count = 10;
    registration.items[0] = list;
    registration.items[1] = choice;
    registration.items[2] = l0;
    registration.items[3] = l1;
    registration.items[4] = l2;
    registration.items[5] = records[0];
    registration.items[6] = records[1];
    registration.items[7] = records[2];
    registration.items[8] = records[3];
    registration.items[9] = records[4];
    func_L00_0071AFE8(menu, &registration);
    *(s32 *)(menu + 0x13A4) = -1;
    *(s32 *)(menu + 0x260) = 1;
    *(s32 *)(menu + 0x139C) = -1;
    *(s32 *)(menu + 0x13A0) = -1;
    *(s32 *)(menu + 0x264) = 0;
    *(s32 *)(menu + 0x268) = 0;
    *(s32 *)(menu + 0x26C) = 0;
    menu[0x13A8] = 0;
    return menu;
}
