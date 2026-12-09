/*
 * SIZE ours 488 / disc 516. Packet construction and the polling loop use a different schedule.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_0076E838 nonmatching/l00_multiplayer_menu/func_L00_0076E838.c --diff
 */
#include "common.h"

extern void func_0011A9EC(void *, void *);
extern u32 func_0011AB04(const char *);
extern s32 func_0011D920(s8 *, s8 *, ...);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern s32 func_0015B558(void);
extern void func_01E9E270(s32, s32, s32, s32, s32, void *);
extern s32 func_L00_00774650(u8 *, s32);
extern u8 *D_002233A4;
extern u8 D_172160[];
extern s8 D_00221810[], D_00221818[];
extern s32 D_0021DBE0;

typedef struct { u32 words[6]; } PacketBlock;

/* Sends the active menu details and polls while the transfer is pending. */
s32 func_L00_0076E838(void *unused, s32 value, s32 option) {
    u32 packet[24];
    u8 *menu = D_172160;
    u8 *session = D_002233A4;
    char *name = (char *)menu + 0xFE;
    u16 first = *(u16 *)(menu + 0x2C);
    u16 second = *(u16 *)(menu + 0x30);
    s32 ok = 1;
    s32 busy = 1;

    packet[1] = **(s32 **)(session + 0x34);
    packet[0] = *(s32 *)(menu + 0x14);
    ((u16 *)packet)[0x15] = first;
    ((u16 *)packet)[0x17] = second;
    packet[3] = value;
    packet[2] = option;
    ((u16 *)packet)[0x14] = first;
    ((u16 *)packet)[0x16] = second;
    func_0011A9EC(packet + 12, name);
    func_0011A9EC(packet + 20, menu + 0x144);
    ((u8 *)packet)[0x54] = 0;
    if (func_0011AB04(name) < 10) {
        func_0011D920((s8 *)(packet + 16), D_00221810, name, 2);
    } else {
        func_0011D920((s8 *)(packet + 16), D_00221818, name, 2);
    }
    *(PacketBlock *)(packet + 4) = *(PacketBlock *)(menu + 0x164);
    menu[0x634] = 1;
    if (*(s32 *)(menu + 0x258) == 0) {
        func_01E9E270(menu[0x7F8] | 0x50, *(s32 *)(menu + 8), -1, D_0021DBE0, 0x58, packet);
    }
    session[0] = 1;
    *(s32 *)(session + 8) = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    while (menu[0x634] != 0) {
        if (func_0015B558() != 0 || *(s32 *)(menu + 0x2C4) != 0) {
            *(s32 *)(session + 0x10) = 0x30;
            if (*(s32 *)(session + 0x14) == 0) {
                *(s32 *)(session + 0x14) = 0x30;
            }
            ok = 0;
            break;
        }
        session[0x1C] = busy;
        func_0015A050();
        session[0x1C] = 0;
        if (func_L00_00774650(session, 1) == 0) {
            ok = 0;
            break;
        }
    }
    session[0] = 0;
    menu[0x634] = 0;
    return ok;
}
