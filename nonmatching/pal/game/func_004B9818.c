/* PAL SCES_532.85 near miss.
 * SIZE 168/184. Retail recomputes the row address from its base and scaled index, with a larger save frame.
 * Reproduce: python3 tools/check_func.py --version pal func_004B9818 nonmatching/pal/game/func_004B9818.c --diff
 */
extern u8 D_0030A260[];
extern u8 D_003D93E8[];
extern s32 D_00221890;
extern s32 func_00506BB8(void);
extern s32 func_004A2798(s32 *group, s32 index);
extern s32 func_005063C0(s32 handle, u32 color);

/* Paint the selected row's two labels, dimmed when its flag byte is set. */
void func_004B9818(void) {
    u8 *state = D_0030A260;
    u8 *table;
    s32 off;
    u32 color = 0x80404040;

    state += func_00506BB8() << 4;
    table = D_003D93E8;
    off = *(s32 *)(state + 4) * 0x14;
    if (*(u8 *)((u32)off + (u32)table) != 0) {
        color = 0x80808080;
    }
    func_005063C0(func_004A2798(&D_00221890, *(s32 *)(table + off + 8)), color);
    table += off;
    func_005063C0(func_004A2798(&D_00221890, *(s32 *)(table + 0xC)), color);
}
