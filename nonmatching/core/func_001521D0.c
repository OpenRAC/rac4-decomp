/* Not matching yet: BYTES 25/372 (tools/try_func.py func_001521D0 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
extern s32 func_0011D5D8(const char *fmt, ...);
extern void func_00126BE0(s32);
extern s32 func_0012A718(s32 *, s32, s32, s32 *, s32, s32 *, s32, void *, s32 *);
extern s32 func_0012A918(s32 *);
extern void func_00152E58();

extern s32 D_0016F8D4[];
extern s32 *D_0016F8DC[];
extern s32 D_0016F8E4[];
extern char D_001A4200[];
extern char D_001A4228[];
extern char D_001A4258[];
extern char D_001A4298[];
extern s32 D_1B9300[];
extern s32 D_1B94B0[];

s32 func_001521D0(s32 arg0, s32 arg1, s32 arg2, s32 *arg3) {
    s32 r;
    s32 *p;
    s32 t;
    s32 sz;

    if (D_0016F8E4[0] == -1) {
        return 0x8000000A;
    }
    if (arg2 == 0) {
        func_0011D5D8(D_001A4200);
        return 0x80000004;
    }
    if (arg3 == 0 || D_0016F8D4[0] < arg3[0]) {
        func_0011D5D8(D_001A4228);
        return 0x80000004;
    }
    if (func_0012A918(D_1B9300) != 0) {
        func_0011D5D8(D_001A4258);
        return 0x80000008;
    }
    func_00126BE0(D_0016F8E4[0]);
    p = D_0016F8DC[0];
    p[3] = arg0;
    t = arg3[0];
    ((unsigned char *)p)[0x12] = arg1;
    p[8] = t;
    sz = ((arg3[0] + 0x3F) >> 4) << 4;
    D_1B94B0[0] = arg2;
    D_1B94B0[1] = (s32)arg3;
    r = func_0012A718(D_1B9300, 8, 1, D_0016F8DC[0], 0x30,
                      D_0016F8DC[0], sz,
                      func_00152E58, D_1B94B0);
    if (r == 0) {
        return 0;
    }
    arg3[0] = 0;
    func_0011D5D8(D_001A4298);
    return 0x80000000;
}
