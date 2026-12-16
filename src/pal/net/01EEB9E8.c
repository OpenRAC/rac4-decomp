/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
typedef struct {
    char _p0[0x3C];
    void (*f3C)(Type1 *);
    void (*f40)(Type1 *);
    char _p44[0xC];
    void (*f50)(Type1 *);
} Vt;
struct Type1 {
    Vt *f0;
    char _p4[0x1C];
    void *f20;
    char _p24[0x51C];
    s32 f540;
    char _p544[0x8154];
    s32 f8698;
    s32 f869C;
    s32 f86A0;
};

extern void func_01F0C090(char *, s32);
extern char D_0019B8F0[];
extern s32 func_01EED598__pal(void);
extern s32 func_01EEA9A8(Type1 *);
extern s32 func_01EEAB08(Type1 *);
extern void func_01EED528(s32 arg0);
extern void func_01EEAF24(Type1 *);
extern void func_01EF0C1C(void *a0);
extern void func_01EEBEA4__pal(Type1 *, s32);

/* Asserts f20, returns if func_01EED598__pal() is set, polls by f8698, runs methods 0x3C/0x40 (code 9 unless f869C is 200 or 0x12E), calls func_01EEAF24 on 0x12E; past 0xE10 counts reports code 2, else method 0x50. */
void func_01EEB9E8__pal(Type1 *o) {
    s32 r;

    if (o->f20 == 0) {
        func_01F0C090(D_0019B8F0, 0x4CF);
    }
    if (func_01EED598__pal() != 0) {
        return;
    }
    if (o->f8698 != 0) {
        r = func_01EEA9A8(o);
    } else {
        r = func_01EEAB08(o);
    }
    if (r != 0) {
        o->f0->f3C(o);
        if (o->f869C != 200 && o->f869C != 0x12E) {
            func_01EED528(9);
        }
        o->f0->f40(o);
        if (o->f869C == 0x12E) {
            r = 0;
            func_01EEAF24(o);
        }
        func_01EF0C1C(&o->f540);
    }
    if (o->f86A0 > 0xE10) {
        func_01EED528(2);
        return;
    }
    o->f86A0++;
    if (r != 0) {
        o->f0->f50(o);
        func_01EEBEA4__pal(o, 1);
    }
}
