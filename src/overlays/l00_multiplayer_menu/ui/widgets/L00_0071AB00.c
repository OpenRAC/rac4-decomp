#include "common.h"

// Call func_L00_0071B690, then method +0x1C of the object at +0x268.

typedef struct Type3 Type3;

typedef struct Type2 {
    char _p0[0x1C];
    void (*f1C)(Type3 *arg0);
} Type2;

struct Type3 {
    char _p0[0x58];
    Type2 *f58;
};

typedef struct Type1 {
    char _p0[0x268];
    Type3 *f268;
} Type1;

extern void func_L00_0071B690(Type1 *arg0);

/* Runs the base screen update and then the keyboard widget's update. */
void func_L00_0071AB00(Type1 *screen) {
    Type3 *keyboard;

    func_L00_0071B690(screen);
    keyboard = screen->f268;
    keyboard->f58->f1C(keyboard);
}
