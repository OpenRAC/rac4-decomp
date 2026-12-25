/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x5C];
    s32 f5C;
};

s32 mp_widget_init();

/* Initializes the base widget and clears the color override at +0x5C. */
void func_L00_00710D30(Type1 *label) {
    mp_widget_init();
    label->f5C = 0;
}
