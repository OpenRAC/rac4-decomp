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
    char _p0[0xB0];
    Type3 *fB0;
} Type1;

/* Calls the method at +0xE8 on the screen's first widget. */
void func_L00_00739B20(Type1 *menu) {
    Type3 *widget = menu->fB0;

    widget->f58->fE8(widget);
}
