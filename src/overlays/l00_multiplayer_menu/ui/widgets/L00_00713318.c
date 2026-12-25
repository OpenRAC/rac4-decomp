#include "common.h"
#include "names/levels.h"

// Call `mp_widget_init`, then copy +0x40 of arg1 to +0x5C.

typedef struct Type2 {
    char _p0[0x40];
    s32 f40;
} Type2;

typedef struct Type1 {
    char _p0[0x5C];
    s32 f5C;
} Type1;

extern void mp_widget_init(Type1 *arg0, Type2 *arg1);

/* Initializes the base widget and copies the text pointer word from the descriptor. */
void func_L00_00713318(Type1 *line, Type2 *desc) {
    mp_widget_init(line, desc);
    line->f5C = desc->f40;
}
