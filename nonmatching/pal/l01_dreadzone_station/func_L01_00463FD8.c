/* PAL SCES_532.85 near miss.
 * BYTES 5/168. Five instruction words differ, including the branch-likely bit on the return path.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_00463FD8 nonmatching/pal/l01_dreadzone_station/func_L01_00463FD8.c --diff
 */
typedef int u128 __attribute__((mode(TI)));

extern f32 func_00472EB8(f32, f32);
extern void func_00474368(u8 *object, s32 state, s32 param);

/* Wait until private state exists, then seed it once the byte at +0x20 is clear. */
s32 func_L01_00463FD8(u8 *object) {
    u8 *state = *(u8 **)(object + 0xAC);

    if (state == NULL) {
        if (object[0x20] != 0) {
            return 1;
        }
        object[0x20] += 1;
    } else if (object[0x20] != 0) {
        return 0;
    } else {
        object[0x30] = 0xFF;
        *(u16 *)(object + 0x32) = 0x200;
        *(f32 *)(state + 0xC) = func_00472EB8(0.01f, 0.12f);
        *(s32 *)(state + 4) = -1;
        *(u128 *)(state + 0x30) = *(u128 *)(object + 0x10);
        func_00474368(object, 1, -1);
    }
    return 1;
}
