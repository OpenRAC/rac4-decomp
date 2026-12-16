#include "common.h"

typedef struct TableEntry {
    s32 key;
    s32 value;
    u8 *record;
} TableEntry;

extern TableEntry D_003F0E80[];
extern u8 D_003F0E8C[];
extern s32 D_002213F8;
extern s32 D_002213FC;
extern s32 D_00242FC0[];
extern s32 D_00245F50[];
extern u8 D_00243380[];
extern u8 D_00246150[];

/* Finds the table entry with this key (or the -1 terminator) and stores its value and record index in one of two lists. */
void func_00488BC8(s32 key, s32 second)
{
    s32 i;

    for (i = 0; D_003F0E80[i].key != -1 && D_003F0E80[i].key != key; i++) {
    }
    if (second) {
        D_00245F50[D_002213FC] = D_003F0E80[i].value;
        D_00246150[D_002213FC] = (D_003F0E80[i].record - D_003F0E8C) >> 5;
    } else {
        D_00242FC0[D_002213F8] = D_003F0E80[i].value;
        D_00243380[D_002213F8] = (D_003F0E80[i].record - D_003F0E8C) >> 5;
    }
}
