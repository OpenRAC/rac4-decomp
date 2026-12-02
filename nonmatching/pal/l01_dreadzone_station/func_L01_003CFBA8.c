/* PAL SCES_532.85 near miss.
 * BYTES 21/172. Seven instruction words differ, including the branch-likely return gate and scheduling in the initialization path.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_003CFBA8 nonmatching/pal/l01_dreadzone_station/func_L01_003CFBA8.c --diff
 */
extern f32 func_00472EB8(f32, f32);
extern void func_0046D258(u8 *object, s32 bone, u8 *out);
extern void func_00474368(u8 *object, s32 state, s32 param);

/* Wait until private state exists, then seed its aim and pose once +0x20 is clear. */
s32 func_L01_003CFBA8(u8 *object) {
    u8 *state = *(u8 **)(object + 0xAC);

    if (state == NULL) {
        if (object[0x20] != 0) {
            return 1;
        }
        object[0x20] += 1;
    } else if (object[0x20] != 0) {
        return 0;
    } else {
        *(f32 *)(state + 0xC) = func_00472EB8(0.01f, 0.14f);
        *(s32 *)(state + 0x18) = 0x7C;
        *(s32 *)(state + 4) = -1;
        func_0046D258(object, 0, state + 0x30);
        func_00474368(object, 1, -1);
    }
    return 1;
}
