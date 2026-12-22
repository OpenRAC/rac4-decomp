/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
typedef struct {
    char pad0[0x38];
    s64 (*f38)(Type1 *);
} Type2;
struct Type1 {
    char pad0[0x10];
    Type2 *f10;
};

extern s32 func_01EEE12C(void);
extern Type1 *func_01EEE45C(void);
extern s32 D_0016E448;

s32 func_01EF0A58(Type1 *a0)
{
    s32 r = func_01EEE12C();
    if (a0 != NULL) {
        D_0016E448 = a0->f10->f38(a0);
    } else if (r != 0) {
        Type1 *p = func_01EEE45C();
        D_0016E448 = p->f10->f38(p);
    } else {
        D_0016E448 = 0;
    }
    return D_0016E448;
}
