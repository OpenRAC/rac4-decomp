/* Not matching yet: BYTES 10/356 (tools/try_func.py func_01ECF3E0 --diff). Not part of the build. */
/* cflags: @ee296 -O3 -G8 */
#include "common.h"

typedef struct {
    char _p0[0x124];
    s32 f124;
    char _p128[0x14];
    s32 f13C;
    void (*f140)(void *, s32);
    s32 f144;
} Ctx;

typedef struct { char _p0[0x10]; s32 f10; } Ctx2;
typedef struct { char _p0[0xC]; s32 fC; } Obj400;
typedef struct { char _p0[0x400]; Obj400 *f400; u32 f404; } Obj;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } Grp;

extern Ctx *D_00167F38[];
extern Ctx2 *D_00167EFC[];

extern void func_01EA0368(Obj *, s32);
extern void func_01EA3B10(Obj *, s32);
extern Grp *func_01EC8EA8(Obj *, u32);
extern s32 func_01ECC958(void *, u32);
extern void func_01ECCB50(Obj *);
extern void func_01ECCCD8(Obj *, u32);

s32 func_01ECF3E0(Obj *arg0, s32 arg1, u32 arg2, u16 *arg3) {
    void (*cb)(void *);
    Obj400 *o400;
    Grp *r;
    u32 s2;

    if (arg0 == NULL) {
        return -1;
    }
    if (arg2 >= 0x100U) {
        return -1;
    }
    if (D_00167F38[0]->f124 != 0) {
        return 4;
    }
    s2 = arg0->f404;
    if (s2 == 0x100) {
        return -1;
    }
    r = func_01EC8EA8(arg0, s2);
    if (r == NULL) {
        return -1;
    }
    if (D_00167F38[0]->f13C == 1) {
        func_01ECCB50(arg0);
        cb = D_00167F38[0]->f140;
        if (cb != NULL) {
            s32 buf[2];
            s32 v = D_00167F38[0]->f144;
            buf[0] = 7;
            buf[1] = v;
            cb(buf);
            D_00167F38[0]->f140 = NULL;
            D_00167F38[0]->f144 = 0;
        }
        return 4;
    }
    o400 = arg0->f400;
    if (o400 == NULL) {
        return -1;
    }
    o400->fC = 4;
    func_01EA0368(arg0, -1);
    func_01ECC958(arg0, arg2);
    D_00167F38[0]->f124 = 1;
    {
        u16 b = arg3[1];
        u16 a = arg3[0];
        r->f0 = D_00167EFC[0]->f10;
        r->f8 = a;
        r->f10 = b;
    }
    func_01EA3B10(arg0, 1);
    func_01ECCCD8(arg0, s2);
    return 4;
}
