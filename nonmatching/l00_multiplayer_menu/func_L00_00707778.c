/* cflags: -mno-split-addresses */
/*
 * SIZE ours 688 / disc 732. Asset table setup schedules the stores and reuses address bases differently.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_00707778 nonmatching/l00_multiplayer_menu/func_L00_00707778.c --diff
 */
#include "common.h"

typedef struct {
    u32 offset, size;
} Entry;

typedef struct {
    u32 offset, size;
    u8 pad8[0xC];
} Type1;

typedef struct {
    u8 pad0[0x83CC];
    u32 f83CC, f83D0, f83D4;
} Type2;

extern Type2 D_001C2040;
extern u32 D_0023FFAC, D_0021DD10, D_0021DD0C, D_0021DD2C;
extern u32 D_003B16D0[], D_00172160[];
extern u32 D_004D6DE8[];
extern Type1 *D_004D6F68[], *D_004D6F10[];
extern u8 D_0036DED0[], D_003846D0[], D_0039AED0[];
extern u8 *D_00220D14;
u8 D_002209BC = 0;
u32 D_002209C0 = 0, D_0021DD8C = 0, D_002209B8 = 0;

extern void func_00453630(void *, s32);
extern void func_001634A8(s32);
extern u32 func_00163808(s32, u32, u32, u32, u32, s32, s32);
extern u32 func_L00_0061DCD8(void);
extern void func_L00_0061DE00(u32);
extern void func_L00_007731A0(u32, s32);
extern void func_L00_00712398(void);
extern void func_L00_007182D0(u32, s32);

/* Load the menu archive and build its asset pointer tables once. */
void func_L00_00707778(void) {
    u32 base;
    u32 *state = D_003B16D0;
    Entry *entries;
    Type1 *records;
    s32 i;

    if (D_002209BC) return;
    D_0021DD10 = D_0023FFAC;
    D_0021DD8C = D_0023FFAC - 0xB00000;
    func_00453630((void *)D_0021DD8C, 0xB00000);
    state[0] = D_0021DD0C;
    state[0x48 / 4] = D_0021DD10;
    func_001634A8(1);
    base = D_0021DD10 - 0x7D0000;
    func_001634A8(1);
    func_00163808(0, base, D_001C2040.f83D0 + D_001C2040.f83CC,
                  D_001C2040.f83D4, 0, 0, 0);
    D_002209C0 = base;
    entries = (Entry *)(base + 8);
    state[0x24 / 4] = base + ((u32 *)base)[0];
    state[0x28 / 4] = state[0x24 / 4] + ((u32 *)base)[1];
    state[0x2C / 4] = base + entries[0].offset;
    for (i = 0; i < 73; ++i) {
        D_004D6DE8[i] = base + entries[i].offset;
        state[0x30 / 4] = base + entries[i].offset + entries[i].size;
    }
    D_002209B8 = func_L00_0061DCD8();
    func_L00_0061DE00(state[0x24 / 4]);
    records = (Type1 *)(base + 0x250);
    state[0x3C / 4] = base + *(u32 *)(base + 0x254);
    for (i = 0; i < 44; ++i) {
        if (i & 1) {
            D_004D6F68[i / 2] = &records[i];
        } else {
            D_004D6F10[i / 2] = &records[i];
        }
        state[0x40 / 4] = base + ((u32 *)&records[i])[1] + ((u32 *)&records[i])[2];
    }
    func_L00_007731A0(D_0021DD0C, 0xC8000);
    func_L00_00712398();
    func_00453630(D_0036DED0, 0x16800);
    func_00453630(D_003846D0, 0x16800);
    func_00453630(D_0039AED0, 0x16800);
    func_L00_007182D0(D_0021DD0C + 0xC8000, 0x268000);
    *(u32 *)(D_00220D14 + 0x60) = D_0021DD2C;
    D_00172160[5] = D_0021DD2C;
    state[0x4C / 4] = state[0x48 / 4] - state[0];
    state[0xC / 4] = state[0x10 / 4] - state[0x8 / 4];
    state[0x1C / 4] = state[0x20 / 4] - state[0x18 / 4];
    state[0x44 / 4] = state[0x48 / 4] - state[0x40 / 4];
    D_002209BC = 1;
}

