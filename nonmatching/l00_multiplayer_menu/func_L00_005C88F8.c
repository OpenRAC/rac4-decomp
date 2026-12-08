/* cflags: -mno-split-addresses */
/*
 * SIZE ours 172 / disc 184. Profile and slot base calculations and the loop scheduling differ.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_005C88F8 nonmatching/l00_multiplayer_menu/func_L00_005C88F8.c --diff
 */
#include "common.h"

typedef struct {
    u8 f0, f1;
    u16 pad2;
    s32 f4;
} Entry;

typedef struct {
    s32 f0;
    Entry entries[3];
    u8 pad1C[0x3F - 0x1C];
    u8 f3F;
    u8 pad40[0x162 - 0x40];
    s16 f162;
    u8 pad164[0x1E0 - 0x164];
} Type1;

extern Type1 D_001EFD70[];
extern s32 D_0021DA48[];
extern s32 D_00172190[];
extern s32 D_0021DE84[];
extern u8 D_00171D38[];

/* Copy one profile's settings into the selected slot. */
void func_L00_005C88F8(s32 profile, s32 slot) {
    Type1 *selected = &D_001EFD70[profile];
    s32 *out = (s32 *)(D_00171D38 + 0x78) + slot;
    Entry *entry = selected->entries;
    s32 i;
    D_0021DA48[slot] = profile;
    D_00172190[0] = selected->f0;
    D_0021DE84[0] = profile;
    for (i = 0; i < 3; ++i, ++entry, out += 4) {
        s32 first = i == 0 ? selected->entries[0].f0 : (entry->f0 ^ 1);
        out[-12] = first;
        out[-24] = entry->f1 ^ 1;
        out[0] = entry->f4;
    }
    *(s32 *)(D_00171D38 + 0xC) = selected->f162;
    D_00171D38[4] = selected->f3F == 0;
    D_00171D38[5] = D_00171D38[4];
}
