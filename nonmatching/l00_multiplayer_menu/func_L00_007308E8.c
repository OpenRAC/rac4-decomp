/*
 * SIZE ours 284 / disc 288. The initial mode load and final table store do not use retail GP-relative addressing.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_007308E8 nonmatching/l00_multiplayer_menu/func_L00_007308E8.c --diff
 */
#include "common.h"

extern s32 D_00220F6C;
extern s32 D_0021DBC0, D_0021DBC4, D_0021DBC8, D_0021DBCC;
extern s32 D_0021DE10;
extern s32 *D_0021DDA4;
extern u8 D_001737E8[], D_172160[], D_00220F70, D_1EE600[];
extern u8 *D_0021DFE8, *D_0021DDD8;
extern void func_001608D0(s32);
extern void func_0015A538(s32);
extern void func_0015A8B0(void);
extern s32 func_00472560(s32);
extern void func_0011A9EC(void *, void *);
extern void func_00161A98(s32);
extern void func_00162760(s32);

/* Resets menu state and enters the next screen. */
void func_L00_007308E8(void) {
    u8 *menu = D_172160;
    s32 *ready;
    D_0021DBC0 = D_00220F6C;
    D_0021DBC4 = 0;
    D_0021DBC8 = 0;
    D_0021DBCC = 1;
    func_001608D0(D_0021DBC0);
    if (D_0021DBC0 == 2) {
        D_001737E8[0x21] = 1;
        D_001737E8[0x2F] = 1;
        D_001737E8[0x1F] = 1;
        ready = D_0021DDA4;
    } else {
        ready = D_0021DDA4;
    }
    *ready = 1;
    *(s32 *)(menu + 0x24) = 10;
    *(s32 *)(menu + 0x258) = 0;
    *(s32 *)(menu + 0x198) = D_0021DE10;
    *(s32 *)(menu + 0x25C) = 0;
    *(s32 *)(menu + 0x228) = 0;
    menu[0x6C9] = 0;
    func_0015A538(0);
    func_0015A8B0();
    D_0021DFE8[0xFA] = 0;
    D_0021DFE8[0xF0] = func_00472560(0x16);
    func_0011A9EC(D_0021DFE8, menu + 0x149);
    D_0021DFE8[0xA0] = D_00220F70;
    D_0021DDD8 = D_1EE600;
    func_00161A98(6);
    func_00162760(1);
}
