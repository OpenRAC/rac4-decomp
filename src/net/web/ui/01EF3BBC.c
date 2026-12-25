/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x28];
    s32 (*f28)();
};
struct Type1 {
    char _p0[0x8];
    s32 f8;
    char _pC[0x9C];
    s32 fA8;
    char _pAC[0x4];
    Type2 *fB0;
};

/* Sets the widget's focus flag, which stays 0 unless the widget accepts input and is not
   blocked. */
void func_01EF3BBC(Type1 *widget, s32 focused) {
    s32 value;

    value = 0;
    if (widget->fB0->f28() != 0) {
        value = (widget->fA8 == 0) ? (focused != 0) : 0;
    }
    widget->f8 = value;
}
