/* Not matching yet: BYTES 9/184 (tools/try_func.py func_01EC77C0 --diff). Not part of the build. */
/* cflags: @ee32-040921 -O2 -G0 */
typedef struct { s32 f0; s32 f4; } Type2;
typedef struct { s32 f0; char _p4[0xC]; Type2 f10; s32 f18; u8 *f1C; } Type1;

extern s32 func_01EA7740(u8 *arg0, s32 arg1, s32 arg2, s32 *arg3);
extern s32 func_01EA7830(u8 *arg0, Type2 arg1, s32 arg2, s32 arg3, s32 arg4, s32 *arg5);
extern u32 func_01EC76F8(u8 *arg0, u32 arg1, u32 arg2);

/* Mode 0: reads up to 0x1000 bytes directly; mode 1: sizes the records that fit in 0x248 bytes and reads them; returns the result or 0, 4 for other modes. */
s32 func_01EC77C0(Type1 *arg0, u8 *arg1, u32 arg2, s32 *arg3) {
    s32 r;
    u32 n;

    *arg3 = 0;
    if (arg0->f0 == 0) {
        r = arg2;
        if (arg2 > 0x1000) {
            r = 0x1000;
        }
        r = func_01EA7740(arg0->f1C, (s32)arg1, r, arg3);
    } else if (arg0->f0 == 1) {
        n = func_01EC76F8(arg1, arg2, 0x248);
        if (n == 0) {
            goto fail;
        }
        r = func_01EA7830(arg0->f1C, arg0->f10, arg0->f18, (s32)arg1, n, arg3);
    } else {
        return 4;
    }
    if (r != 0) {
        return r;
    }
fail:
    return 0;
}
