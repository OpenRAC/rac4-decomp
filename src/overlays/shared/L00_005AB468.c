#include "common.h"

typedef struct {
    u8 pad0[0x22];
    s16 f22;
    s16 f24;
} State;

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    u8 pad20[0x2C];
} Entry;

typedef struct {
    Entry entries[64];
    s32 count;
} Table;

extern s32 func_L00_005AB2E8(s32 arg0, s32 *arg1, s32 *arg2);

extern State D_0023A740[];
extern Table D_0023AAD8[];

// Advances the cursor in D_0023A740 across D_0023AAD8 entries using func_L00_005AB2E8.
s32 func_L00_005AB468(void) {
    s32 a;
    s32 b;

    if (D_0023A740[0].f22 == -1) {
        D_0023A740[0].f22 = 0;
        D_0023A740[0].f24 = 0;
        return 1;
    }
    if (func_L00_005AB2E8(D_0023AAD8[0].entries[D_0023A740[0].f22].f1C, &a, &b) != 0 &&
        D_0023AAD8[0].entries[D_0023A740[0].f22].f1C != 0) {
        D_0023A740[0].f22 = a;
        D_0023A740[0].f24 = b;
        return 1;
    }
    D_0023A740[0].f22++;
    D_0023A740[0].f24 = 0;
    return D_0023A740[0].f22 < D_0023AAD8[0].count;
}
