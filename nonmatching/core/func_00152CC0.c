/* Not matching yet: BYTES 8/244 (tools/try_func.py func_00152CC0 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
extern s32 func_0011D5D8(const char *fmt,...);
extern void func_00126BC0(s32);
extern s32 func_00126BE0(s32);
extern s32 func_0012A718();

extern s32 *D_0016F8DC[];
extern s32 D_0016F8E4[];
extern char D_001A4148[];
extern char D_1B9300[];

/* Sends request 14 with arg0, arg1, and arg2 through the shared buffer and returns its result word. */
s32 func_00152CC0(s32 arg0, u8 arg1, u8 arg2) {
    s32 r;
    if (D_0016F8E4[0] == -1) {
        return 0x8000000A;
    }
    func_00126BE0(D_0016F8E4[0]);
    *(s32 *)((u8 *)D_0016F8DC[0] + 0xC) = arg0;
    *((u8 *)D_0016F8DC[0] + 0x10) = arg1;
    *((u8 *)D_0016F8DC[0] + 0x11) = arg2;
    if (func_0012A718(D_1B9300, 0xE, 0, D_0016F8DC[0], 0x20, D_0016F8DC[0], 0x20, 0, 0) == 0) {
        r = *D_0016F8DC[0];
        func_00126BC0(D_0016F8E4[0]);
        return r;
    }
    func_0011D5D8(D_001A4148);
    func_00126BC0(D_0016F8E4[0]);
    return 0x80000000;
}
