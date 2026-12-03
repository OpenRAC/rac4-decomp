/* Not matching yet: BYTES 73/248 (tools/try_func.py func_L00_0051C548 --diff). Not part of the build. */
/* cflags: @ee29 -O2 -G0 -fno-gcse */
extern s32 func_L00_004F9080(s32);

s32 func_L00_0051C548(s32 *arg0) {
    s32 *p;
    u8 *bytes;
    s32 tag;
    s32 r;
    s32 n;
    s32 i;
    s32 sh;

    tag = arg0[0];
    p = (s32 *)arg0[1];
    r = 0;
    switch (tag) {
    case 0:
        n = p[3];
        i = 0;
        bytes = (u8 *)p[4];
        r = n << 20;
        if (tag < n) {
            sh = 0;
            for (; i < n; i++) {
                r ^= bytes[i] << (sh % 24);
                sh += 3;
            }
        }
        break;
    case 1:
        r = func_L00_004F9080(p[0]);
        break;
    case 2:
        r = func_L00_004F9080(p[1]);
        break;
    case 3:
        r = p[2];
        break;
    }
    return (arg0[0] << 30) | (r & 0x3FFFFFFF);
}
