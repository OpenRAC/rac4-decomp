/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 lo;
    s32 hi;
    char *f8;
    void (*fC)(char *, s32, char *, void *, void *);
} R_10;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
} Arg2;

extern void func_0011A518(void *, s32, s32);
extern char *func_0011AFC8(char *, char *, s32);
extern R_10 *func_01E9AAC8(s32 key, R_10 *r);

extern R_10 *D_00165F80[];
extern R_10 *D_00165F84[];
extern R_10 *D_00165F88[];

/* Looks up a message entry by error codes and formats or copies it into buf. */
void func_01E9AB50(char *buf, s32 size, Arg2 *arg2, s32 *arg3) {
    R_10 *r;
    s32 key;

    r = 0;
    key = 0;
    if (buf == 0 || size == 0) {
        return;
    }
    switch (arg2->f28) {
    case 2:
        key = arg3[0];
        break;
    case 3:
        if (arg3[0] == 0x12E) {
            key = arg3[1];
        } else {
            key = arg3[0];
        }
        break;
    case 4:
        if (arg3[0] == 0x12E) {
            key = arg3[1];
        } else {
            key = arg3[0];
        }
        break;
    }
    if (key != 0 && arg2->f30 > 0 && arg2->f30 < 4) {
        r = func_01E9AAC8(key, D_00165F84[0]);
    }
    if (arg2->f2C != 0) {
        r = func_01E9AAC8(arg2->f2C, D_00165F80[0]);
    }
    if (r == 0) {
        r = func_01E9AAC8(arg2->f30, D_00165F88[0]);
    }
    func_0011A518(buf, 0, size);
    if (r != 0) {
        if (r->fC != 0) {
            r->fC(buf, size, r->f8, arg2, arg3);
        } else {
            func_0011AFC8(buf, r->f8, size);
        }
    }
}
