/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x20];
    s32 (*f20)();
};
struct Type1 {
    char _p0[0x4];
    s32 f4;
    char _p8[0x50];
    Type2 *f58;
};

/* Calls the widget's vtable method at +0x20 when the new state is below 4, or when the old state
   is below 4; returns the old state. */
s32 func_L00_007108F8(Type1 *widget, s32 new_state) {
    s32 temp_s0;

    temp_s0 = widget->f4;
    if (((temp_s0 < 4) && (new_state >= 4)) || (new_state < 4)) {
        widget->f58->f20();
    }
    return temp_s0;
}
