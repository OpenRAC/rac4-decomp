/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x38];
    s32 (*f38)();
};
struct Type1 {
    char _p0[0x58];
    Type2 *f58;
};

/* Calls the vtable method at +0x38 and returns 1. */
s32 func_L00_007141A0(Type1 *arg0) {
    arg0->f58->f38();
    return 1;
}
