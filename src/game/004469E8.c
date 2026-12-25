#include "common.h"
#include "names/game_data.h"

typedef struct S4469E8_A {
    u8 pad0[0x22];
    s16 unk22;
    s16 unk24;
} S4469E8_A;

typedef struct S4469E8_Item {
    u8 pad0[4];
    s32 unk4;
    s32 unk8;
    u8 padC[0x40];
} S4469E8_Item;

typedef struct S4469E8_B {
    S4469E8_Item items[0x40];
    s32 count;
} S4469E8_B;

extern S4469E8_A D_00235940;
extern S4469E8_B timed_entries;

/* Writes the selected entry index and the position advance past the current offset to the two
   outputs, and returns whether the entry word at +4 plus that position is at most its word at
   +8. Returns 0 for an index outside the table. */
s32 func_004469E8(s32 advance, s32 *index_out, s32 *position_out) {
    s32 idx;
    s32 val;

    *index_out = D_00235940.unk22;
    val = D_00235940.unk24 + advance;
    *position_out = val;
    idx = *index_out;
    if (idx >= 0 && idx < timed_entries.count) {
        return timed_entries.items[idx].unk4 + val <= timed_entries.items[idx].unk8;
    }
    return 0;
}
