#include "common.h"

// Call method +0xE8 of the object at +0xB0.

typedef struct Type3 Type3;

typedef struct Type2 {
    char _p0[0xE8];
    void (*fE8)(Type3 *arg0);
} Type2;

struct Type3 {
    char _p0[0x58];
    Type2 *f58;
};

typedef struct Type1 {
    char _p0[0xB4];
    Type3 *fB0;
} Type1;

/* Calls the +0xE8 method of the widget in slot 1 (+0xB4). */
void func_L00_0072A150(Type1 *arg0) {
    Type3 *o = arg0->fB0;

    o->f58->fE8(o);
}
