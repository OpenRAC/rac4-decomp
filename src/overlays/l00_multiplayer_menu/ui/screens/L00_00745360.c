#include "common.h"
#include "names/core.h"

extern s32 libc_strlen(u8 *);

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    u8 pad20[0x4E0];
    s32 f500[10];
    u8 pad528[0x190];
    s16 f6B8[10];
    u8 pad6CC[0xF4];
    s32 f7C0[10];
} Type1;

typedef struct {
    u8 pad0[0x260];
    u8 names[10][16];
} MpResultsNames;

extern Type1 D_1E0D78[];

/* Returns 1 when the second scoreboard slot should rank above the first: empty names go last,
   then the winning team's players, then the higher score, then fewer of the second count. */
s32 func_L00_00745360(MpResultsNames *menu, s32 first, s32 second) {
    s32 first_score;
    s32 second_score;
    if (libc_strlen(menu->names[first]) == 0 && libc_strlen(menu->names[second]) == 0) {
        return 0;
    }
    if (libc_strlen(menu->names[first]) == 0) {
        return 1;
    }
    if (libc_strlen(menu->names[second]) != 0) {
        if (D_1E0D78->f18 != 0 && D_1E0D78->f1C != -1) {
            if (D_1E0D78->f500[first] != D_1E0D78->f1C) {
                if (D_1E0D78->f500[second] == D_1E0D78->f1C) {
                    return 1;
                }
            } else {
                if (D_1E0D78->f500[second] != D_1E0D78->f500[first]) {
                    return 0;
                }
            }
        }
        first_score = D_1E0D78->f7C0[first];
        second_score = D_1E0D78->f7C0[second];
        if (first_score < second_score) {
            return 1;
        }
        if (first_score != second_score) {
            return 0;
        }
        if (D_1E0D78->f6B8[first] > D_1E0D78->f6B8[second]) {
            return 1;
        }
    }
    return 0;
}
