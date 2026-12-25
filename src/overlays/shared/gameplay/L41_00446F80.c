#include "common.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    u8 pad4[0xC];
    s32 f10;
    s32 f14;
    u8 pad18[0x16];
    s16 f2E;
    u8 pad30[0x45];
    u8 f75;
    s16 f76;
    u8 pad78[0x10];
    s32 f88;
    s32 f8C;
} Type1;

typedef struct {
    s32 f0[5];
} Type2;

typedef struct {
    u8 pad0[0x218];
    s32 f218;
} Type3;

extern s32 func_00446418(s32);
extern s32 func_00446C68(u8 *);
extern s32 func_00446D08(u8 *);
extern s32 func_00446DC8(u8 *);
extern void func_00446DF0(u8 *, s32, s32);
extern s32 func_L00_005E60A0(s32);
extern s32 func_L00_006FDE10(s32);
extern void func_L41_00446C90(void *target, int value_a, int value_b);
extern void func_L41_00446D30(void *target, int value_a, int value_b, int value_c);
extern s32 func_L41_00446E70(s32 arg0);
extern s32 D_002204B0;
extern Type2 D_0038E418;
extern Type3 online_session_state;
extern s8 *match_rules;

/* Updates a weapon pad: restores its team after a delay, chooses a random pad type and item when
   not yet set up, and rotates the item of an unavailable or cycling pad. */
s32 func_L41_00446F80(u8 *pad, s32 skip) {
    Type1 *pvars;
    Type2 weights;
    s32 saved_team;
    s32 neutral_team;
    s32 roll;
    s32 i;
    s32 flag;
    s32 v;

    pvars = *(Type1 **)(pad + 0xAC);
    if (skip != 0) {
        return 0;
    }
    saved_team = pvars->f8C;
    neutral_team = D_002204B0;
    if (saved_team != neutral_team) {
        if (func_00446C68(pad) == 0) {
            if (online_session_state.f218 - pvars->f88 >= 0x97) {
                func_L41_00446C90(pad, pvars->f8C, pvars->f2E);
                pvars->f8C = neutral_team;
            }
        }
    }
    if (match_rules[0x30] != 0 && pvars->f75 == 0) {
        weights = D_0038E418;
        flag = 0;
        roll = func_L00_005E60A0(0x64);
        for (i = 0; i < 5 && flag == 0; i++) {
            if (roll < weights.f0[i]) {
                switch (i) {
                case 0:
                    if (func_L00_006FDE10(0x11) != 0) {
                        pvars->f0 = 3;
                        flag = 1;
                        pvars->f10 = 0x10;
                        pvars->f14 = 0;
                    }
                    break;
                case 1:
                case 2:
                    pvars->f0 = 3;
                    pvars->f10 = func_L41_00446E70(-1);
                    if (pvars->f10 != -1) {
                        flag = 1;
                    }
                    pvars->f14 = 0;
                    break;
                case 3:
                    pvars->f0 = 2;
                    flag = 1;
                    break;
                case 4:
                    pvars->f0 = 1;
                    flag = 1;
                    break;
                }
            }
            if (flag == 0) {
                roll -= weights.f0[i];
                if (roll < 0) {
                    roll = 0;
                }
            }
        }
        if (pvars->f0 == 3 && pvars->f10 == -1) {
            pvars->f0 = 2;
        }
        if (func_00446D08(pad) == 0) {
            func_L41_00446D30(pad, pvars->f0, pvars->f10, pvars->f14);
            pvars->f75 = 1;
        }
    }
    if (pvars->f0 == 3) {
        if (func_L00_006FDE10(func_00446418(pvars->f10)) == 0) {
            s32 next = func_L41_00446E70(pvars->f10);
            if (next == pvars->f10) {
                next = 0;
            }
            if (func_00446DC8(pad) == 0) {
                func_00446DF0(pad, next, 0);
            }
        }
    }
    if (pvars->f0 == 4 && pvars->f76 <= 0) {
        v = func_L41_00446E70(pvars->f10);
        if (v > 0 && func_00446DC8(pad) == 0) {
            func_00446DF0(pad, v, 0);
        }
        pvars->f76 = 0x258;
    }
    return 0;
}
