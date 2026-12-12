/* Not matching yet: BYTES 10/244 (tools/try_func.py func_0013B368 --diff). Not part of the build. */
/* cflags: @ee29 -O2 -G0 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
} Type1;

typedef struct {
    Type1 s[4];
} Type2;

extern void func_00129918();
extern s32 func_0012A718();
extern s32 func_0012D420();
extern s32 func_0012D470();
extern void func_0013B320();

extern s32 D_00167C20[];
extern s32 D_00167C24[];
extern u8 D_1AEFC0[];
extern Type2 D_1AF010[];
extern s32 D_1AF200[];

// Clear the per-slot words of both channels, send request 1 and run the follow-up; return the reply's word 3, or 0 on failure.
s32 func_0013B368(void) {
    s32 i;
    s32 r;

    for (i = 0; i < 4; i++) {
        D_1AF010[0].s[i].f10 = 0;
        D_1AF010[0].s[i].f18 = 0;
        D_1AF010[0].s[i].f14 = 0;
        D_1AF010[1].s[i].f10 = 0;
        D_1AF010[1].s[i].f18 = 0;
        D_1AF010[1].s[i].f14 = 0;
    }
    D_1AF200[4] = 0;
    D_1AF200[0] = 0x10;
    D_1AF200[5] = D_00167C24[0];
    if (func_0012A718(D_1AEFC0, 1, 0, D_1AF200, 0x80, D_1AF200, 0x80, 0, 0) < 0) {
        return 0;
    }
    D_00167C20[0] = 0;
    r = func_0012D420();
    func_00129918(0x80000019, func_0013B320, 0);
    if (r == 1) {
        func_0012D470();
    }
    return D_1AF200[3];
}
