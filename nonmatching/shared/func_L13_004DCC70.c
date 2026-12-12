/* Not matching yet: BYTES 13/168 (tools/try_func.py func_L13_004DCC70 --diff). Not part of the build. */
typedef int u128 __attribute__((mode(TI)));

extern u8 *D_2229A0;
extern void func_L00_005E4118(void *);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);

// Enter state 1; when both table indices are set, copy the first entry's
// position and store the height difference between the two entries.
s32 func_L13_004DCC70(u8 *arg0) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);
    u8 *entry;
    f32 base;

    func_L01_00591BD8(arg0, 1, -1);
    *(s16 *)(arg0 + 0x6E) = -1;
    if (*(s32 *)(vars + 0xC) != 0 && *(s32 *)(vars + 0x10) != 0) {
        entry = D_2229A0 + (*(s32 *)(vars + 0xC) << 7);
        base = *(f32 *)(entry + 0x38);
        *(u128 *)(arg0 + 0x10) = *(u128 *)(entry + 0x30);
        *(f32 *)(vars + 0x24) = *(f32 *)(D_2229A0 + (*(s32 *)(vars + 0x10) << 7) + 0x38) - base;
        func_L00_005E4118(arg0);
        arg0[0x31] = 0;
        *(u16 *)(arg0 + 0x34) |= 0x105;
    }
    return 1;
}
