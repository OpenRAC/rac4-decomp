#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;

struct Type1 {
    char _p0[0x5C];
    s32 f5C;
    s32 f60;
    f32 f64;
    f32 f68;
    f32 f6C;
    f32 f70;
    s32 f74;
    s32 f78;
};

struct Type2 {
    char _p0[0x40];
    s32 f40;
    s32 f44;
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    s32 f58;
};

void mp_widget_init(Type1 *, Type2 *);

/* Initializes the base widget and copies the element, image index, four floats and color from
   the descriptor. */
void func_L00_00711FA0(Type1 *widget, Type2 *desc) {
    mp_widget_init(widget, desc);
    widget->f5C = desc->f40;
    widget->f60 = desc->f44;
    widget->f64 = desc->f48;
    widget->f6C = desc->f50;
    widget->f68 = desc->f4C;
    widget->f70 = desc->f54;
    widget->f74 = desc->f58;
    widget->f78 = 0;
}
