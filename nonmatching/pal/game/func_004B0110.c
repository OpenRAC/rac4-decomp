/* Not matching yet. BYTES 6/184 (2 words differ).
 * The two argument loads are reversed. The draft retains the callee's established C prototype.
 * Reproduce with
 * python tools/check_func.py --version pal func_004B0110 nonmatching/pal/game/func_004B0110.c --diff
 */
#include "common.h"

typedef struct {
    u8 unknown00[0x58];
    s32 word_58;
    f32 value_5C;
    u8 unknown60[4];
} PalRecord003093A0;

extern PalRecord003093A0 D_003093A0[];

extern s32 func_00506BB8(void);
extern u8 *func_00511CC0(s32);
extern u8 *D_003367B8[10];
extern s32 D_002217B0;
extern s32 func_004A2798(s32 *, s32);
extern void func_00498818(u32, u32, u32, f32, f32);

/* Refresh items 5 and 6 when the selected entry's value differs from the player record. */
void func_004B0110(void) {
    s32 player;
    PalRecord003093A0 *rec;
    u8 *ent;
    f32 next;
    u32 first;
    u32 second;
    f32 value;
    u32 word;

    player = func_00506BB8();
    rec = &D_003093A0[player];
    ent = func_00511CC0(player);
    next = *(f32 *)(D_003367B8[*(u8 *)(ent + 0x2FEA)] + 0x2FBC);
    if (next == rec->value_5C) {
        return;
    }
    rec->value_5C = next;
    first = func_004A2798(&D_002217B0, 5);
    second = func_004A2798(&D_002217B0, 6);
    word = rec->word_58;
    value = rec->value_5C;
    func_00498818(first, second, word, value, 0.0f);
}
