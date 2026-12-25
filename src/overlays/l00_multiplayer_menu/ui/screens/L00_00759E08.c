#include "common.h"

// Call func_L00_0071B690, then method +0x1C of the object at +0x2A8 when there is one.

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
    char _p0[0x2A8];
    Type3 *f2A8;
} Type1;

extern void func_L00_0071B690(Type1 *arg0);

/* Runs the base menu page routine func_L00_0071B690, then calls method +0x1C of the widget at
   +0x2A8 when there is one. */
void func_L00_00759E08(Type1 *page) {
    Type3 *widget;

    func_L00_0071B690(page);
    widget = page->f2A8;
    if (widget != 0) {
        widget->f58->f1C(widget);
    }
}
