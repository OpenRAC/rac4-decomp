/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct {
    void **f0;
    void *f4[3];
    s32 f10;
    s32 f14;
} Type2;
typedef struct { u8 pad0[0x50]; } Type3;
typedef struct {
    u8 pad0[0x184];
    Type3 *f184;
    Type2 *f188;
    u8 f18C;
    u8 pad18D[0xF];
    u16 f19C;
    u8 pad19E[0x3A];
    u32 f1D8;
} Type1;
extern u16 func_01EB8E98(s32 arg0, s32 arg1);
extern void func_01EB9880(void *, s32 *, u16 *);
extern s32 func_01EBAEE0(void *, s32, s32, u16, IovList *);

/* Makes group arg1 the current one: empties its member lists, puts this machine in and tells the others. */
s32 func_01EB8608__pal(Type1 *arg0, s32 arg1)
{
    struct { u16 f0; u8 f2; } msg;
    IovList l;
    u16 self;
    s32 state;
    u8 idx;
    u32 i;
    Type2 *group;
    s32 ret;

    idx = arg1;
    self = 0xFFFE;
    state = 0;
    if (arg0 == NULL) {
        return 2;
    }
    if (idx >= arg0->f1D8) {
        return 2;
    }
    if (arg0->f188 == NULL) {
        return 3;
    }
    func_01EB9880(arg0, &state, &self);
    if (self < arg0->f19C && (state == 8 || state == 9)) {
        group = &arg0->f188[idx];
        /* Written with goto: the disc's loop has neither a copied first test nor a running pointer. */
        i = 0;
        goto test;
    next:
        group->f0[i] = NULL;
        i++;
    test:
        if (i < arg0->f19C)
            goto next;
        for (i = 0; i < 3; i++) {
            group->f4[i] = NULL;
        }
        group->f10 = 1;
        group->f0[self] = &arg0->f184[self];
        msg.f0 = func_01EB8E98(6, sizeof(msg));
        msg.f2 = idx;
        l.count = 0;
        l.total = 0;
        l.v[l.count].p = &msg;
        l.v[l.count].n = sizeof(msg);
        l.total += sizeof(msg);
        l.count++;
        ret = func_01EBAEE0(arg0, 0, 0, 0xF000, &l);
        if (ret != 0 && ret != 0xD2F3) {
            return ret;
        }
    } else {
        arg0->f18C = idx;
    }
    return 0;
}
