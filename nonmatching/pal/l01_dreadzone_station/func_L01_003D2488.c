/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * BYTES 45/216 (18 words differ) with a defined zero seed.
 * The retail instruction at +0x64 loads a packed value from the stack.
 * The transform consumes its W lane.
 * This candidate uses zero because the original W seed remains unproven.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_003D2488 nonmatching/pal/l01_dreadzone_station/func_L01_003D2488.c --diff
 */
typedef int u128 __attribute__((mode(TI)));

extern f32 D_00222C8C;
extern u8 D_00222C20[];
extern s32 func_00472E40(s32);
extern u128 func_L01_005A32E0(u8 *, u128, f32, f32, f32);
extern f32 func_00472EB8(f32, f32);
extern void func_L01_00555250(u8 *, u128, u128, f32, s32, s32, s32, s32);

/* While D_00222C8C is below 0.9 and the roll is clear, spawn one scaled spark from this moby. */
void func_L01_003D2488(u8 *moby) {
    u128 pos[1];
    f32 scale;

    if (D_00222C8C < 0.9f && func_00472E40(0xF) == 0) {
        scale = *(f32 *)(moby + 0x70);
        pos[0] = func_L01_005A32E0(moby, (u128)0, scale * 0.0f, scale * -5.5f, scale * 6.75f);
        func_L01_00555250(D_00222C20, pos[0], *(u128 *)(moby + 0xE0), func_00472EB8(0.3f, 1.0f), 0x7F808080,
                          0x00808080, 0, 0);
    }
}
