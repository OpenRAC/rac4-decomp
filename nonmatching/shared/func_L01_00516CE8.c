/* Not matching yet: BYTES 14/320 (tools/try_func.py func_L01_00516CE8 --diff). Not part of the build. */
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern s32 D_0021E824;
extern s32 D_0021E828;
extern s16 D_003BAB60[];
extern u32 D_171C08[];
extern s32 D_0021DE10;
extern u8 D_001F8DF4[];

u8 *D_002227C8 = 0;

/* Resets the object's fields, then puts it in state 1 or 4 depending on its flags and a progress bit. */
s32 func_L01_00516CE8(u8 *a0) {
    u8 *a2;
    u32 v;
    s32 flag;
    s32 none;

    if (a0[0x20] != 0) {
        return 0;
    }
    a2 = *(u8 **)(a0 + 0xAC);
    D_002227C8 = a0;
    none = -1;
    a0[0x30] = 0xFF;
    *(s16 *)(a0 + 0x32) = 1000;
    a0[0x31] = 1;
    *(f32 *)(a2 + 0x20) = *(f32 *)(a0 + 0x18);
    *(s8 *)(a2 + 0x28) = none;
    if (a2[8] != 0
        && (a2[0xB] == 0
            || (v = D_003BAB60[(D_0021E824 == 0 && D_0021E828 == 1) ? D_0021DE10 - 20 : D_0021DE10] + *(s32 *)a2,
                (D_171C08[v >> 5] & (1 << (v & 0x1F))) != 0)
            || ((D_0021DE10 == 1 || D_0021DE10 == 21) && (flag = D_001F8DF4[0], (flag >> 2) & 1)))) {
        func_L01_00591BD8(a0, 1, -1);
    } else {
        func_L01_00591BD8(a0, 4, -1);
    }
    return 1;
}
