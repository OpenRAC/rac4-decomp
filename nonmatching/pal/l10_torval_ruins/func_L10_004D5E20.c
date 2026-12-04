/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * BYTES 15/184. Seven instruction words differ in the table address registers and the call delay slot.
 * Reproduce: python3 tools/check_func.py --version pal func_L10_004D5E20 nonmatching/pal/l10_torval_ruins/func_L10_004D5E20.c --diff
 */

extern void func_L01_005ACDA0(u8 *);
extern void func_L10_004D59E8(void *, u8 *);
extern s32 func_L01_00553130(void *, void *, void *, void *, s32, s32, s32);
extern void func_00474368(u8 *, s32, s32);
extern u8 D_002227A0[];
extern void *D_00294440[];

// Clear the pvar timers, follow the path table, reset the moby and enter state 2.
void func_L10_004D5E20(u8 *moby) {
    u8 *vars;
    s32 i;
    u8 *cursor;
    void *entry;

    vars = *(u8 **)(moby + 0xAC);
    vars[0x425] = 0;
    func_L01_005ACDA0(moby);
    vars[0x450] = 0;
    i = 1;
    vars[0x451] = 0;
    cursor = vars + 0x453;
    do {
        *cursor = 0;
        i -= 1;
        cursor -= 1;
    } while (i >= 0);
    entry = D_00294440[*(s32 *)(vars + 0x3FC)];
    if (entry != 0) {
        func_L10_004D59E8(entry, moby);
    }
    func_L01_00553130(D_002227A0, moby, moby + 0x10, moby + 0xF0, 0, 0, 0);
    func_00474368(moby, 2, 1);
}
