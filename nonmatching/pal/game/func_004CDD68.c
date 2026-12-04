/* PAL SCES_532.85 near miss.
 * BYTES 32/264. Seventeen words differ. The array initializer keeps the base in a different register and reorders its first stores and the small-data flag.
 * Reproduce: python3 tools/check_func.py --version pal func_004CDD68 nonmatching/pal/game/func_004CDD68.c --diff
 */
extern u8 D_0030EAA0[];
extern s32 D_0030EA70[];
extern s32 func_00506BB8(void);
extern s32 func_004CDD10(s32 value);
extern s32 func_004CDE70(void);
extern s32 func_0047DBB0(s32 arg0);

s32 D_00221A18 = 0;

/* Dispatch rows 8 and 9, and otherwise return the once-built column for arg0. */
s32 func_004CDD68(s32 arg0) {
    u8 *state = D_0030EAA0 + func_00506BB8() * 0x64;
    s32 slot;
    s32 last;
    s32 *table;

    if (arg0 == 8) {
        return func_004CDD10(*(s32 *)(state + 0x38));
    }
    if (arg0 == 9) {
        return func_004CDE70();
    }
    slot = 0xB;
    if (func_0047DBB0(5) != 0) {
        slot = 0xC;
    }
    if (D_00221A18 == 0) {
        last = 0xF;
        table = D_0030EA70;
        table[11] = last;
        D_0030EA70[0] = 0x10;
        table[1] = 0x11;
        table[2] = 0xE;
        table[3] = slot;
        table[5] = 3;
        table[6] = 4;
        table[7] = 2;
        table[8] = 9;
        table[9] = 0x12;
        table[10] = 0xD;
        table[4] = 1;
        D_00221A18 = 1;
    }
    return D_0030EA70[arg0];
}
