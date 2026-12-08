/* NTSC-U: BYTES 96/356 (39 words differ).
 * The typed packet recovers the retail extent. Initial GP loads, the ready-pointer
 * branch, and packet setup and send scheduling still differ.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_00730780 nonmatching/l00_multiplayer_menu/func_L00_00730780.c --diff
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

extern s32 D_0021DBE0;
extern void func_01E9E270(s32, s32, s32, s32, s32, void *);

/* Initializes the menu and sends the current selection when no request is pending. */
void func_L00_00730780(u8 *context) {
    struct {
        s32 f0, f4, f8, fC;
        u8 pad10[0x18];
        u16 f28, f2A, f2C, f2E;
        u8 f30[0x20];
        u8 f50, pad51[3], f54, pad55[3];
    } packet;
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
    }
    ready = D_0021DDA4;
    *ready = 1;
    *(s32 *)(menu + 0x24) = 10;
    *(s32 *)(menu + 0x258) = 0;
    *(s32 *)(menu + 0x198) = D_0021DE10;
    *(s32 *)(menu + 0x25C) = 0;
    *(s32 *)(menu + 0x228) = 0;
    menu[0x6C9] = 0;
    func_0015A538(*(s32 *)(context + 0x278));
    func_0015A8B0();
    packet.f0 = *(s32 *)(menu + 0x14);
    packet.f4 = 0;
    packet.f28 = 0;
    packet.f2A = 0;
    packet.f2C = func_00472560(0x16);
    packet.f2E = func_00472560(0x16);
    func_0011A9EC(packet.f30, menu + 0x149);
    packet.f50 = D_00220F70;
    packet.f8 = -1;
    D_0021DDD8 = D_1EE600;
    menu[0x634] = 1;
    packet.f54 = 0;
    packet.fC = 0;
    if (*(s32 *)(menu + 0x258) == 0) {
        func_01E9E270(menu[0x7F8] | 0x50, *(s32 *)(menu + 8), -1, D_0021DBE0, 0x58, &packet);
    }
}
