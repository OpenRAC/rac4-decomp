/* Not matching yet: BYTES 1/160 (tools/try_func.py func_01EA46B0 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
extern s32 func_01EA4668();
extern s32 D_1AF918[];

/* Returns in *arg1 the object of slot arg0 (< 4), creating it on first use; 0x17 bad args, 0x16 no memory. */
s32 func_01EA46B0(u32 arg0, s32 *arg1)
{
    s32 v;

    if (arg1 == 0) {
        return 0x17;
    }
    *arg1 = 0;
    if (arg0 >= 4) {
        return 0x17;
    }
    if (D_1AF918[arg0] == 0) {
        v = func_01EA4668();
        D_1AF918[arg0] = v;
        if (v == 0) {
            return 0x16;
        }
        *(u32 *)(v + 0x46C) = arg0;
    }
    *arg1 = D_1AF918[arg0];
    return 0;
}
