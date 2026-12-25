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

/* Calls method +0xE8 of the widget at +0xB0. */
void func_L00_0071AB38(Type1 *screen) {
    Type3 *widget = screen->fB0;

    widget->f58->fE8(widget);
}
