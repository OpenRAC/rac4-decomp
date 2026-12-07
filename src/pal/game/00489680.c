#include "common.h"

typedef struct TableEntry {
    s32 key;
    s32 value;
    u8 *record;
} TableEntry;

extern TableEntry D_003F0E80[];
extern u8 D_003F0E8C[];
extern s32 D_002214F8;
extern s32 D_002214FC;
extern s32 D_002430C0[];
extern s32 D_00246050[];
extern u8 D_00243480[];
extern u8 D_00246250[];

/* Finds the table entry with this key (or the -1 terminator) and stores its value and record index in one of two lists. */
void func_00489680(s32 key, s32 second)
{
    s32 i;

    for (i = 0; D_003F0E80[i].key != -1 && D_003F0E80[i].key != key; i++) {
    }
    if (second) {
        D_00246050[D_002214FC] = D_003F0E80[i].value;
        D_00246250[D_002214FC] = (D_003F0E80[i].record - D_003F0E8C) >> 5;
    } else {
        D_002430C0[D_002214F8] = D_003F0E80[i].value;
        D_00243480[D_002214F8] = (D_003F0E80[i].record - D_003F0E8C) >> 5;
    }
}
