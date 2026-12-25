#include "common.h"
#include "names/level_00.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x24];
    u8 f2C;
    u8 pad2D[0x7];
    s32 f34;
    u8 pad38[0xC];
    s32 f44;
    s32 f48;
    s32 f4C;
    u8 f50;
    u8 f51;
    u8 pad52[0x2];
} Type1;

extern void func_L00_006AAD78(void *);
extern void func_L00_006F6550(void *, s32, u8, u8);
extern s32 D_00220708;
extern u8 *hero_by_player[];
extern u8 D_0035D0E8[];
extern s32 D_172160[];

// Find a fallback owner and update all active records referencing arg1.
void func_L00_006F5E28(s32 arg0, s32 arg1) {
    s32 best = -1;
    s32 i;

    D_00220708 = D_172160[0x86];
    for (i = arg0 + 1; i < 10; i++) {
        if (hero_by_player[i] != 0) {
            s32 val = **(s32 **)(hero_by_player[i] + 0x2F28);
            if (val != arg1) {
                best = val;
            }
        }
    }
    if (best == -1) {
        for (i = 0; i < arg0; i++) {
            if (hero_by_player[i] != 0) {
                s32 val = **(s32 **)(hero_by_player[i] + 0x2F28);
                if (val != arg1) {
                    best = val;
                }
            }
        }
    }

    for (i = 0; i < 0x200; i++) {
        Type1 *rec = &((Type1 *)D_0035D0E8)[i];
        if (rec->f2C != 0) {
            if (rec->f44 == arg1) {
                if (rec->f34 == D_172160[4]) {
                    func_L00_006AAD78(rec);
                }
                rec->f4 = -1;
                rec->f34 = -1;
                rec->f48 = -1;
                rec->f4C = -1;
                rec->f50 = 0;
                rec->f51 = 1;
                rec->f44 = best;
            } else if (rec->f44 == D_172160[4]) {
                if (rec->f4C == arg1) {
                    func_L00_006F6550(rec, rec->f48, rec->f51, D_172160[4]);
                    rec->f4C = -1;
                    rec->f51++;
                } else if (rec->f48 == arg1) {
                    rec->f4 = -1;
                    rec->f34 = -1;
                    rec->f48 = -1;
                    rec->f4C = -1;
                }
            }
        }
    }
}
