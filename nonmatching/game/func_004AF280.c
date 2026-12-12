/* Not matching yet: BYTES 6/184 (tools/try_func.py func_004AF280 --diff). Not part of the build. */
extern void func_00497AE0(u32 arg0, u32 arg1, u32 arg2, f32 t, f32 m);
extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern s32 func_00505B20(void);
extern void *func_00510BE8(s32 arg0);
extern s32 D_2216B0;
extern u8 D_3092A0[];
extern u8 *D_3367B8[];

/* Copies the current player's setting into its slot and reapplies it when it changed. */
void func_004AF280(void) {
    s32 i = func_00505B20();
    u8 *e = D_3092A0 + i * 100;
    u8 *p = func_00510BE8(i);
    f32 v = *(f32 *)(D_3367B8[*(p + 0x2FEA)] + 0x2FBC);
    if (v != *(f32 *)(e + 0x5C)) {
        s32 a;
        s32 b;
        *(f32 *)(e + 0x5C) = v;
        a = func_004A1A60(&D_2216B0, 5);
        b = func_004A1A60(&D_2216B0, 6);
        func_00497AE0(a, b, *(u32 *)(e + 0x58), *(f32 *)(e + 0x5C), 0.0f);
    }
}
