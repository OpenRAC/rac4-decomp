/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * SIZE 288/284. The failure store and the return are reordered, and a null path needs one extra instruction.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00725588 nonmatching/pal/l00_multiplayer_menu/func_L00_00725588.c --diff
 */
extern void *D_002234A4;
extern void *D_00220DD4;
extern char D_00220F08[];
extern const char *func_0045E850(s32);
extern s32 func_L00_0071D890(f32, void *, s32, s32, s32, s32, s32, s32);

/* Gate the menu object: clear a pending prompt, or open the 0x1732 dialog. */
s32 func_L00_00725588(u8 *obj) {
    void *menu = D_002234A4;
    void *ctx = D_00220DD4;
    u8 *row = *(u8 **)((u8 *)menu + 0x3C);
    void *slot;
    s32 kept;

    if (obj[0x390] != 0) {
        slot = *(void **)((u8 *)ctx + 0x108);
        kept = 0;
        if (slot != NULL) {
            if (((u8 *)slot)[0xA8] != 1) {
                slot = NULL;
            }
            kept = (s32)slot;
        }
        if (kept == 0) {
            obj[0x390] = 0;
            *(s32 *)((u8 *)ctx + 0x118) = 0x1B;
            return 1;
        }
    }
    if (row[0x30] != 0) {
        slot = *(void **)((u8 *)ctx + 0x108);
        kept = 0;
        if (slot != NULL) {
            if (((u8 *)slot)[0xA8] != 1) {
                slot = NULL;
            }
            kept = (s32)slot;
        }
        if (kept == 0) {
            *(s32 *)((u8 *)ctx + 0x11C) = 8;
        }
        return 1;
    }
    if (*(s32 *)row >= 0) {
        return 0;
    }
    slot = *(void **)((u8 *)ctx + 0x108);
    kept = 0;
    if (slot != NULL) {
        if (((u8 *)slot)[0xA8] != 1) {
            slot = NULL;
        }
        kept = (s32)slot;
    } else {
        kept = 1;
    }
    if (kept != 0) {
        return 1;
    }
    func_L00_0071D890(0.6f, ctx, (s32)func_0045E850(0x1732), (s32)D_00220F08, 4, 0, 0, 0);
    *(s32 *)((u8 *)ctx + 0x118) = 0x2A;
    return 1;
}
