/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    u8 b[8];
} P8;

typedef struct Type2 {
    s32 f0;
    void *f4;
    void *f8;
    u8 padC[0x1C];
    P8 f28;
    s32 f30;
    u8 pad34[0x50 - 0x34];
} Type2;

typedef struct Type1 {
    void *f0;
    u8 pad4[0x180];
    Type2 *f184;
    u8 pad188[0x14];
    u16 f19C;
} Type1;

extern s32 func_01EBE1B8(void *a, void *r, void *out, s32 *out2);

/* Looks up entry arg1 of the table at arg0 and either asks func_01EBE1B8 for its record (f4 or f8 by arg2) or copies the entry's default value; 2 for NULL or a bad arg2, 0xD4E6 past the end. */
s32 func_01EB7160(Type1 *arg0, s32 arg1, s32 arg2, P8 *arg3, s32 *arg4) {
    Type2 *e;
    void *r;
    u32 idx;
    s32 ret;

    idx = arg1 & 0xFFFF;
    if (arg0 == NULL) {
        return 2;
    }
    if (idx >= arg0->f19C) {
        return 0xD4E6;
    }
    if (arg2 == 0) {
        e = (Type2 *)(idx * 0x50 + (u32)arg0->f184);
        r = e->f4;
        if (r != NULL) {
            ret = func_01EBE1B8(arg0->f0, r, arg3, arg4);
            if (ret != 0) {
                return ret;
            }
        } else {
            *arg3 = e->f28;
            *arg4 = e->f30;
        }
    } else if (arg2 == 1) {
        e = (Type2 *)(idx * 0x50 + (u32)arg0->f184);
        r = e->f8;
        if (r != NULL) {
            ret = func_01EBE1B8(arg0->f0, r, arg3, arg4);
            if (ret != 0) {
                return ret;
            }
        } else {
            *arg3 = e->f28;
            *arg4 = e->f30;
        }
    } else {
        return 2;
    }
    return 0;
}
