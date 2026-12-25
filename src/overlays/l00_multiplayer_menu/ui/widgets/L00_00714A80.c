/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type1 {
    char _p0[0x5C];
    s32 f5C;
    char _p60[0x10];
    s32 f70;
    s32 f74;
    s32 f78;
    s32 f7C;
};
struct Type2 {
    char _p0[0x40];
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
};

void mp_widget_init();

/* Initializes the base widget and copies the bar element, value, minimum, maximum and step from
   the descriptor. */
void func_L00_00714A80(Type1 *slider, Type2 *desc) {
    mp_widget_init();
    slider->f5C = (s32) desc->f40;
    slider->f70 = (s32) desc->f44;
    slider->f74 = (s32) desc->f48;
    slider->f78 = (s32) desc->f4C;
    slider->f7C = (s32) desc->f50;
}
