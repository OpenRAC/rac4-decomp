#include "common.h"
#include "names/level_00.h"
#include "names/resident_data.h"

typedef struct {
    s32 a;
    s32 b;
} Entry;

typedef struct {
    s32 f0;
    u8 pad4[4];
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[4];
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[8];
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
} Area;

typedef struct {
    u8 pad0[0xC3CC];
    u32 base;
    u32 offset;
    u32 size;
} Table;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
} Prof;

typedef struct {
    u8 pad0[0x60];
    s32 f60;
} Ctx;

extern s32 D_0023FFAC[];
extern s32 D_0021DD8C;
extern s32 D_0021DD90;
extern s32 D_0021DDAC;
u8 D_002209BC = 0;
extern s32 D_002209B8;
s32 D_002209C0 = 0;
extern Area D_003B16D0;
extern Table D_001C2040;
extern s32 D_004D6DE8[];
extern u8 *D_004D6F10[];
extern u8 *D_004D6F68[];
extern Prof online_session_state;
extern Ctx *mp_menu_manager;
extern u8 D_0036DED0[];
extern u8 D_003846D0[];
extern u8 D_0039AED0[];
extern void func_00453630(void *, s32);
extern void func_001634A8(s32);
extern u32 func_00163808(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern s32 func_L00_0061DCD8(void);
extern void func_L00_0061DE00(s32);
extern void func_L00_007731A0(s32, s32);
extern void func_L00_00712398(void);
extern void func_L00_007182D0(s32, s32);

/* Loads the multiplayer menu data once: sets up its memory areas, reads the file into them,
   resolves its offset tables and records the free space. */
void func_L00_00707778(void) {
    u8 *data;
    Entry *entry;
    s32 i;
    s32 top;
    s32 *first;
    s32 *second;

    if (D_002209BC != 0) {
        return;
    }
    top = D_0023FFAC[0];
    D_0021DD90 = top;
    D_0021DD8C = top - 0xB00000;
    func_00453630((void *)D_0021DD8C, 0xB00000);
    D_003B16D0.f0 = D_0021DD8C;
    D_003B16D0.f48 = D_0021DD90;
    func_001634A8(1);
    data = (u8 *)(D_0021DD90 - 0x7D0000);
    func_001634A8(1);
    func_00163808(0, (u32)data, D_001C2040.offset + D_001C2040.base, D_001C2040.size, 0, 0, 0);
    D_002209C0 = (s32)data;
    D_003B16D0.f24 = (s32)data + ((s32 *)data)[0];
    D_003B16D0.f28 = D_003B16D0.f24 + ((s32 *)data)[1];
    D_003B16D0.f2C = (s32)data + ((s32 *)data)[2];
    entry = (Entry *)(data + 8);
    for (i = 0; i < 0x49; i++) {
        D_004D6DE8[i] = (s32)data + entry->a;
        D_003B16D0.f30 = (s32)data + entry->a + entry->b;
        entry++;
    }
    D_002209B8 = func_L00_0061DCD8();
    func_L00_0061DE00(D_003B16D0.f24);
    D_003B16D0.f3C = (s32)data + ((s32 *)data)[0x95];
    i = 0;
    second = (s32 *)(data + 0x258);
    first = (s32 *)(data + 0x254);
    for (; i < 0x2C; i++) {
        if (i & 1) {
            D_004D6F68[i / 2] = data + 0x250 + i * 0x14;
        } else {
            D_004D6F10[i / 2] = data + 0x250 + i * 0x14;
        }
        D_003B16D0.f40 = (s32)data + *first + *second;
        first += 5;
        second += 5;
    }
    func_L00_007731A0(D_0021DD8C, 0xC8000);
    func_L00_00712398();
    func_00453630(D_0036DED0, 0x16800);
    func_00453630(D_003846D0, 0x16800);
    func_00453630(D_0039AED0, 0x16800);
    func_L00_007182D0(D_0021DD8C + 0xC8000, 0x268000);
    mp_menu_manager->f60 = D_0021DDAC;
    online_session_state.f14 = D_0021DDAC;
    D_003B16D0.fC = D_003B16D0.f10 - D_003B16D0.f8;
    D_003B16D0.f1C = D_003B16D0.f20 - D_003B16D0.f18;
    D_003B16D0.f44 = D_003B16D0.f48 - D_003B16D0.f40;
    D_003B16D0.f4C = D_003B16D0.f48 - D_003B16D0.f0;
    D_002209BC = 1;
}
