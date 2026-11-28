/* Not matching yet: BYTES 1/208 (tools/try_func.py func_01EA70F8 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    char _p8[4];
    s32 unkC;
} Obj;

extern s32 func_01EA6D50(void *object);
extern s32 func_01EA6EC0(Obj *, s32, s32);
extern s32 func_01EA6FD0(s32, Obj *, s32);
extern s32 func_01EA71C8(void *object, s32 *out);

s32 func_01EA70F8(Obj *arg0, s32 arg1, s32 arg2) {
    s32 sp0 = 0;
    s32 r;

    if (arg0 == 0) {
        return 2;
    }
    if (arg1 != 0 && arg2 == 0) {
        return 2;
    }
    if (arg0->unk0 == 0) {
        goto zero;
    }
    r = func_01EA71C8(arg0, &sp0);
    if (r != 0) {
        return r;
    }
    if (sp0 == 0) {
        arg0->unk0 = 0;
        arg0->unk4 = 0;
        goto zero;
    }
    if (arg1 != 1) {
        goto zero;
    }
    r = func_01EA6FD0(arg2, arg0, sp0);
    if (r != 0) {
        return r;
    }
    r = func_01EA6D50(arg0);
    if (r != 0) {
        return r;
    }
    r = func_01EA6EC0(arg0, arg2, sp0);
    if (r != 0) {
        return r;
    }
zero:
    return 0;
}
