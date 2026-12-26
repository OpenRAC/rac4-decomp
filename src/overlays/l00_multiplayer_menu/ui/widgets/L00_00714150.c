#include "common.h"

// Call method +0x34, then method +0x38 with two out words; return 1.

typedef struct MpWidget MpWidget;

typedef struct MpWidgetVtable {
    char _p0[0x34];
    void (*f34)(MpWidget *arg0);
    void (*f38)(MpWidget *arg0, s32 *arg1, s32 *arg2);
} MpWidgetVtable;

struct MpWidget {
    char _p0[0x58];
    MpWidgetVtable *vtable;
};

/* Calls the vtable methods at +0x34 and +0x38 (with two output words) and returns 1. */
s32 func_L00_00714150(MpWidget *arg0) {
    s32 v[2];

    arg0->vtable->f34(arg0);
    arg0->vtable->f38(arg0, &v[0], &v[1]);
    return 1;
}
