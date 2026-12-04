/* PAL SCES_532.85 near miss.
 * BYTES 2/168. One addition swaps the two source registers. The remaining words match.
 * Reproduce: python3 tools/check_func.py --version pal func_004C3FD0 nonmatching/pal/game/func_004C3FD0.c --diff
 */
extern u8 D_0030B7F8[];
extern s32 D_00221980;
extern s32 func_00506BB8(void);
extern s32 func_004A2798(s32 *group, s32 index);
extern s32 func_005063C0(s32 handle, u32 color);
extern void func_0049CE90(s32 owner, s32 mode, s32 handle, s32 extra);

typedef struct Item {
    s32 first;
    s32 second;
} Item;

extern Item D_003D23B0[];

/* Highlight the chosen option and attach its second resource to the owner. */
void func_004C3FD0(void) {
    u8 *state = D_0030B7F8;
    s32 sel;
    s32 id1;
    s32 owner;

    state += func_00506BB8() * 0x74;
    sel = *(s32 *)(state + 0x10);
    id1 = D_003D23B0[sel].first;
    func_005063C0(func_004A2798(&D_00221980, id1), 0x80D0D0D0u);
    owner = func_00506BB8();
    func_0049CE90(owner, 1, func_004A2798(&D_00221980, D_003D23B0[sel].second), 0);
}
