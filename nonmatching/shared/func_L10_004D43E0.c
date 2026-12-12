/* Not matching yet: BYTES 8/184 (tools/try_func.py func_L10_004D43E0 --diff). Not part of the build. */
extern s32 func_L01_00550790(s32 unused0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern void func_L01_005A8A28(u8 *obj);
extern void func_L10_004D3FA8(s32 handle);

extern s32 D_222720;
extern s32 D_2943C0[2];

// Reset the linked state's flags, release its handle, restart the effect and enter state 2.
void func_L10_004D43E0(u8 *arg0) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);
    s32 i;
    s32 handle;
    u8 *p;

    vars[0x425] = 0;
    func_L01_005A8A28(arg0);
    vars[0x450] = 0;
    vars[0x451] = 0;
    for (i = 1, p = vars + 0x453; i >= 0; i--) {
        *p-- = 0;
    }
    handle = D_2943C0[*(s32 *)(vars + 0x3FC)];
    if (handle != 0) {
        func_L10_004D3FA8(handle);
    }
    func_L01_00550790((s32)&D_222720, (s32)arg0, (s32)(arg0 + 0x10), (s32)(arg0 + 0xF0), 0, 0, 0);
    func_L01_00591BD8(arg0, 2, 1);
}
