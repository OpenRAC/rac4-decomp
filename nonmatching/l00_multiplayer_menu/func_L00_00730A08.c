/* NTSC-U: BYTES 139/340 (54 words differ).
 * The explicit null check and CRC loops improve the aligned control flow. The
 * transition still uses different address loads, and the CRC store and loop
 * instructions remain scheduled differently.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_00730A08 nonmatching/l00_multiplayer_menu/func_L00_00730A08.c --diff
 */
#include "common.h"

extern u8 D_172160[], D_1EE600[];
extern u8 *D_0021DFE8, *D_0021DDD8;
extern s32 D_001DFBE0, D_0021DB4C, D_0021DD30;
extern void func_L00_00707A98(u8 *);
extern void func_0015F0D0(s32);
extern void func_00161AE8(void);
extern void func_00161A98(s32);
extern void func_00162760(s32);
extern void func_0045CA60(s32, s32, s32);

/* Enters the menu, copies the active selection, and updates its checksum state. */
void func_L00_00730A08(u8 *menu) {
    u8 *state;
    s32 selection;
    int i, bit;
    menu[0x274] = 1;
    func_L00_00707A98(menu);
    if (D_172160[0x250] != 0) {
        s32 slot = *(s32 *)(D_172160 + 0x218);
        D_0021DFE8[0x10E] = 7;
        *(s32 *)(D_0021DFE8 + 0x1A0) = slot;
        func_0015F0D0(slot);
    }
    D_001DFBE0 = 0;
    (*(void (**)(u8 *))(*(u8 **)(menu + 0x58) + 0x140))(menu);
    D_0021DDD8 = D_1EE600;
    state = D_0021DFE8;
    state[0x1A8] = state[0x1A6];
    selection = D_0021DD30;
    func_00161AE8();
    func_00161A98(0);
    if ((u32)(D_0021DFE8[0x1A9] - 2) >= 3) {
        func_00162760(0);
    }
    func_0045CA60(selection, 0, -1);
    state = D_0021DFE8;
    i = 0;
    if (state == NULL)
        return;
    do {
        D_0021DB4C ^= state[i];
        bit = 7;
        do {
            s32 crc = D_0021DB4C;
            if (crc & 1)
                D_0021DB4C = (crc >> 1) ^ 0xEDB88320;
            else
                D_0021DB4C = crc >> 1;
        } while (--bit >= 0);
    } while (++i < 16 && state != NULL);
}
