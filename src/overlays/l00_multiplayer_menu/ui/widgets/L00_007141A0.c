/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct MpWidget MpWidget;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x38];
    s32 (*f38)();
};
struct MpWidget {
    char _p0[0x58];
    Type2 *vtable;
};

/* Calls the vtable method at +0x38 and returns 1. */
s32 func_L00_007141A0(MpWidget *arg0) {
    arg0->vtable->f38();
    return 1;
}
