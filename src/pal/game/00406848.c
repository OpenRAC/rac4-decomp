/* cflags: @ee296 -O2 -G0 */
#include "common.h"

// Two openers of a pair of streams: the source at +0x3C (opened one of two ways, by the mode
// at +0x68 in the second) and the destination at +0x10; both must report the same length,
// and the buffer at +0x70 is reallocated to twice that length.

typedef struct {
    char _p0[0x10];
    char f10[0x2C];
    char f3C[0x2C];
    s32 f68;
    s32 f6C;
    void *f70;
    s32 f74;
} StreamPair;

extern s32 func_004071F0(void *, s32);
extern s32 func_00407220__pal(void *);
extern s32 func_004071B0(void *, s32 *);
extern s32 func_00407448(void *, s32, s32);
extern s32 func_00407478(void *, s32, s32);
extern s32 func_00407408(void *, s32 *);
extern void func_00403308(void *, s32, s32);
extern void func_00403440(void *);
extern void *func_004033B0(s32);

s32 func_00406848__pal(StreamPair *p, s32 arg1, s32 arg2, s32 arg3)
{
    s32 want;
    s32 have;
    s32 r;
    void *buf;

    r = func_004071F0(p->f3C, arg1);
    if (r != 0) {
        return r;
    }
    r = func_004071B0(p->f3C, &want);
    if (r != 0) {
        return r;
    }
    r = func_00407448(p->f10, arg2, arg3);
    if (r != 0) {
        return r;
    }
    r = func_00407408(p->f10, &have);
    if (r != 0) {
        return r;
    }
    if (have != want) {
        return 0x20C;
    }
    if (p->f70 != NULL) {
        func_00403308(p->f70, 0, p->f74 * 2);
        func_00403440(p->f70);
    }
    p->f74 = have;
    buf = func_004033B0(have * 2);
    p->f6C = 0;
    p->f70 = buf;
    if (buf == NULL) {
        return 0x206;
    }
    return r;
}

s32 func_00406940__pal(StreamPair *p, s32 arg1, s32 arg2, s32 arg3)
{
    s32 want;
    s32 have;
    s32 r;
    void *buf;

    if ((u32)(p->f68 - 4) < 4) {
        r = func_004071F0(p->f3C, arg1);
        if (r != 0) {
            return r;
        }
    } else {
        r = func_00407220__pal(p->f3C);
        if (r != 0) {
            return r;
        }
    }
    r = func_004071B0(p->f3C, &want);
    if (r != 0) {
        return r;
    }
    r = func_00407478(p->f10, arg2, arg3);
    if (r != 0) {
        return r;
    }
    r = func_00407408(p->f10, &have);
    if (r != 0) {
        return r;
    }
    if (have != want) {
        return 0x20C;
    }
    if (p->f70 != NULL) {
        func_00403308(p->f70, 0, p->f74 * 2);
        func_00403440(p->f70);
    }
    p->f74 = have;
    buf = func_004033B0(have * 2);
    p->f6C = 0;
    p->f70 = buf;
    if (buf == NULL) {
        return 0x206;
    }
    return r;
}
