#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x6A0];
    char f6A0[0x20];
    char f6C0[0x3A8];
    u8 fA68;
    u8 fA69;
} Screen;
typedef struct {
    s32 offset;
    s32 size;
} Page;
typedef struct {
    u8 pad0[0xC3CC];
    s32 base;
    u8 padC3D0[8];
    Page pages[1];
} Table;
typedef struct {
    u8 pad0[0x1A4];
    s16 f1A4;
} Info;
typedef struct {
    u8 pad0[0x19C];
    char f19C[0x258 - 0x19C];
    s32 f258;
} Setup;

extern Screen loading_screen;
extern Table D_001C2040;
extern s32 D_0023AB00[];
extern Setup online_session_state;
extern u8 D_00220EE8[];
extern s32 is_online_game[2];
extern Info *match_setup;
s32 pending_tip_id = 0;
s32 D_00220F30 = 0;
u8 D_00220F34 = 0;
s32 D_00220F38 = 0;
extern void func_004F2728(s32, s32);
extern void func_001633C0(s32);
extern s32 rand_int(s32, s32);
extern void func_001634A8(s32);
extern u32 func_00163808(s32, u32, u32, u32, u32, s32, s32);
extern void func_00161CF0(void);
extern void func_0015ADA8(void);
extern char *func_0054D5E0(s32);
extern char *libc_strcpy(char *, const char *);
extern char *text_get(s32);
extern void func_0054B5C8(void);
extern void func_0054B938(void);
extern void func_0054D2E0(void);

/* Opens the given screen: loads its picture if it has one and fills in its name strings. */
s32 func_0054B378(s32 mode)
{
    s32 page;
    s32 count;

    pending_tip_id = 0;
    func_004F2728(0, 0);
    count = CpuGetCount();
    CpuSyncP();
    func_001633C0(count);
    loading_screen.fA69 = 1;
    switch (mode) {
    case 1:
        page = 0;
        break;
    case 2:
        page = 1;
        break;
    case 4:
        page = 2;
        break;
    case 5:
        page = 3;
        break;
    case 6:
        page = 4;
        break;
    case 7:
        page = 5;
        break;
    case 8:
        page = 6;
        break;
    case 10:
        page = 7;
        break;
    case 11:
        page = 8;
        break;
    case 13:
        page = 9;
        break;
    case 14:
        page = 10;
        break;
    default:
        page = rand_int(0, 10);
        loading_screen.fA69 = 0;
        break;
    }
    D_00220F30 = 0;
    D_00220F38 = 0;
    D_00220F34 = 0;
    if (page != -1) {
        func_001634A8(1);
        func_00163808(0, D_0023AB00[0xA8 / 4], D_001C2040.pages[page].offset + D_001C2040.base, D_001C2040.pages[page].size, 0, 0, 0);
        D_00220F34 = 1;
        D_00220F38 = D_0023AB00[0xA8 / 4];
    }
    loading_screen.fA68 = 1;
    if (is_online_game[0] == 1) {
        func_00161CF0();
        func_0015ADA8();
    }
    if (loading_screen.fA69) {
        libc_strcpy(loading_screen.f6A0, func_0054D5E0(match_setup->f1A4));
        if (online_session_state.f258 == 0) {
            libc_strcpy(loading_screen.f6C0, online_session_state.f19C);
        }
        if (loading_screen.fA68) {
            func_0054B5C8();
            func_0054B938();
        }
    } else {
        libc_strcpy(loading_screen.f6A0, text_get(0x1A5A));
        loading_screen.f6C0[0] = D_00220EE8[0];
    }
    func_0054D2E0();
    return 1;
}
