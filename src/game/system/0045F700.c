#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    char _p24[0x84];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    s32 fB8;
    s32 fBC;
    s32 fC0;
    s32 fC4;
    s32 fC8;
    s32 fCC;
    s32 fD0;
    s32 fD4;
    s32 fD8;
    s32 fDC;
    s32 fE0;
} Heaps;

extern Heaps D_0023AB00;
extern s32 D_001723B8[];
extern u8 D_00555700[];
extern u8 D_0054D6D8[];
extern u8 D_01FFC000[];
extern u8 D_01F38000[];
extern u8 D_01E9A000[];
extern s32 D_00221E28;
extern s32 D_0021EF14;
extern s32 current_level;
extern s32 D_0021DD70;
extern s32 D_0021DD74;
extern void *libc_memset(void *, s32, u32);

/* Whether a level number is the menu's or one of the two multiplayer ranges. */
static inline s32 is_online(s32 level) {
    return (level >= 0x29 && level < 0x38) || (level >= 0x3D && level < 0x4C) || level == 0;
}

/* Whether a level number belongs to the single-player game. */
static inline s32 is_offline(s32 level) {
    s32 offline = 1;

    if ((level >= 0x29 && level < 0x38) || (level >= 0x3D && level < 0x4C) || level == 0) {
        offline = 0;
    }
    return offline;
}

/* Lays out the main memory for a level: the buffers that grow up from the end of the program and those that grow down from the top. */
void func_0045F700(void) {
    libc_memset(&D_0023AB00, 0, sizeof(D_0023AB00));
    D_0023AB00.f0 = 0;
    D_0023AB00.f4 = 0x100000;
    if (D_001723B8[0] == 0) {
        D_0023AB00.f8 = ((u32)D_00555700 + 0xFFF) & 0xFFFFF000;
    } else {
        D_0023AB00.f8 = ((u32)D_0054D6D8 + 0xFFF) & 0xFFFFF000;
    }
    D_0023AB00.fC = D_0023AB00.f8;
    D_0023AB00.f10 = D_0023AB00.fC + D_00221E28;
    D_0023AB00.f14 = D_0023AB00.f10 + D_00221E28;
    if (D_0021EF14 != 0) {
        D_0023AB00.f18 = D_0021EF14;
        D_0023AB00.f1C = D_0023AB00.f14 + 0x100000;
    } else {
        D_0023AB00.f18 = D_0023AB00.f14 + 0x100000;
        D_0023AB00.f1C = D_0023AB00.f18 + 0xC2500;
    }
    D_0023AB00.fA8 = D_0023AB00.f20 = D_0023AB00.f1C + 0x2000;
    D_0023AB00.fD0 = (s32)D_01FFC000;
    D_0023AB00.fCC = (s32)D_01F38000;
    if (current_level > 0 && !(current_level >= 0x29 && current_level < 0x51) && current_level != 0x1A0A && current_level != 0x25EC) {
        D_0023AB00.fC8 = D_0023AB00.fCC;
    } else {
        D_0023AB00.fC8 = (s32)D_01E9A000;
    }
    D_0023AB00.fC4 = D_0023AB00.fC8 - 0x40000;
    D_0023AB00.fAC = D_0023AB00.fC0 = D_0023AB00.fC4 - 0x4B000;
    if ((current_level >= 0x29 && current_level < 0x38) || (current_level >= 0x3D && current_level < 0x4C) || current_level == 0 || current_level < 0) {
        D_0023AB00.fAC = D_0023AB00.fBC = (D_0023AB00.fAC - 0x10000) & ~0x3F;
        if (current_level < 0) {
            *(s32 *)D_0023AB00.fBC = 0;
        }
    } else {
        D_0023AB00.fBC = 0;
    }
    D_0021DD70 = D_0023AB00.fBC;
    D_0021DD74 = D_0023AB00.fBC + 8;
    if (is_online(current_level)) {
        D_0023AB00.fAC = D_0023AB00.fB8 = (D_0023AB00.fAC - 0x200000) & ~0x3F;
    } else {
        D_0023AB00.fB8 = 0;
    }
    if (is_offline(current_level)) {
        D_0023AB00.fB0 = (D_0023AB00.fAC - 0x32000) & ~0x3F;
        D_0023AB00.fAC = D_0023AB00.fB4 = (D_0023AB00.fB0 - 0x32000) & ~0x3F;
    } else {
        D_0023AB00.fB0 = 0;
        D_0023AB00.fB4 = 0;
    }
    D_0023AB00.fD4 = 0x7000000;
    D_0023AB00.fD8 = 0x7100000;
    D_0023AB00.fDC = 0x7180000;
    D_0023AB00.fE0 = 0x7200000;
}
