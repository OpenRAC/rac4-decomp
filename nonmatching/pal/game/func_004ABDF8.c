/* PAL SCES_532.85 near miss.
 * BYTES 21/164. Eleven words differ. Retail also copies the row address to two argument registers and rebuilds the first argument.
 * Reproduce: python3 tools/check_func.py --version pal func_004ABDF8 nonmatching/pal/game/func_004ABDF8.c --diff
 */
extern u8 D_00308C80[];
extern s32 func_004ABF78(s32 index);
extern void func_00497780(u8 *row, s32 mode, u8 *same, u8 *again);

/* Record five values on the indexed row when func_004ABF78 accepts it. */
void func_004ABDF8(s32 index, s32 a, s32 b, s32 c, s32 d, s32 e) {
    u8 *row;

    if (func_004ABF78(index) != 0) {
        return;
    }
    row = D_00308C80 + index * 0x170;
    *(s32 *)(row + 0x158) = a;
    *(s32 *)(row + 0x15C) = b;
    *(s32 *)(row + 0x160) = c;
    *(s32 *)(row + 0x164) = d;
    *(s32 *)(row + 0x168) = e;
    func_00497780(row, 3, row, row);
}
