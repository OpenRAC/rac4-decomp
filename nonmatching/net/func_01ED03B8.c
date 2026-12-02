/* Not matching yet: BYTES 2/208 (tools/try_func.py func_01ED03B8 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { char _p0[0x18]; u32 f18; char _p18[0x5C]; u8 f78; char _p79[3]; u32 f7C; u8 f80[8]; } Chan;
typedef struct { char _p0[0x474]; s32 f474; } Sess;
extern void func_01EAB2A0(void *, void *);
extern void func_01ED0018(Sess *, s32);
extern s32 func_01ED0488(Sess *);
extern s32 func_01ED0C50(Sess *);
extern s32 func_01ED0EA0(Sess *);
extern s32 func_01ED1188(Sess *);
extern Chan *func_01ED2458(Sess *, s32);

s32 func_01ED03B8(Sess *s, s32 v) {
    Chan *c = func_01ED2458(s, v);
    u32 x;
    s32 r;
    if (c == 0) {
        return 0x17;
    }
    if (v != 0) {
        if (c->f78 == 0xFF) {
            return 0;
        }
        r = func_01ED0488(s);
        if (r != 0) return r;
        r = func_01ED0C50(s);
        if (r != 0) return r;
        r = func_01ED0EA0(s);
        if (r != 0) return r;
        r = func_01ED1188(s);
        if (r != 0) return r;
    }
    if (c->f7C != 0) {
        func_01EAB2A0(&c->f80, &x);
        if (!(c->f18 < x)) {
            return 0;
        }
        func_01ED0018(s, 0);
    }
    return 0;
}
