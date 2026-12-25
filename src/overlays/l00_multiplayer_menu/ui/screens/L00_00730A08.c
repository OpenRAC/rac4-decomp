#include "common.h"
#include "names/resident_data.h"

typedef struct MenuScreen MenuScreen;

typedef struct {
    u8 pad0[0x140];
    void (*f140)(MenuScreen *);
} VTable;

struct MenuScreen {
    u8 pad0[0x58];
    VTable *f58;
    u8 pad5C[0x218];
    u8 quitting;
};

typedef struct {
    u8 pad0[0x218];
    s32 f218;
    u8 pad21C[0x34];
    u8 f250;
} Game;

extern void func_L00_00707A98(void);
extern void func_0015F0D0(void);
extern void func_00161AE8(void);
extern void func_00161A98(s32);
extern void func_00162760(s32);
extern void func_0045CA60(s32, s32, s32);
extern Game online_session_state;
extern u8 *match_setup;
extern s32 D_001DFBE0[];
extern void *D_0021DDD8;
extern u8 main_pad[];
s32 D_0021DD30 = 0;
extern s32 D_0021DB4C;

/* Leaves online play from a menu: marks the menu as quitting, closes the online screens,
   requests the level change and then mixes the first 16 bytes of the level change record into a
   CRC-32 checksum. */
void func_L00_00730A08(MenuScreen *menu) {
    s32 level;
    s32 i;
    s32 j;
    s32 c;

    menu->quitting = 1;
    func_L00_00707A98();
    if (online_session_state.f250 != 0) {
        match_setup[0x10E] = 7;
        *(s32 *)(match_setup + 0x1A0) = online_session_state.f218;
        func_0015F0D0();
    }
    D_001DFBE0[0] = 0;
    menu->f58->f140(menu);
    D_0021DDD8 = main_pad;
    match_setup[0x1A8] = match_setup[0x1A6];
    level = D_0021DD30;
    func_00161AE8();
    func_00161A98(0);
    if ((u32)(match_setup[0x1A9] - 2) >= 3) {
        func_00162760(0);
    }
    func_0045CA60(level, 0, -1);
    for (i = 0; i < 16 && match_setup != 0; i++) {
        D_0021DB4C ^= match_setup[i];
        for (j = 7; j >= 0; j--) {
            D_0021DB4C = (D_0021DB4C & 1) ? (D_0021DB4C >> 1) ^ 0xEDB88320 : D_0021DB4C >> 1;
        }
    }
}
