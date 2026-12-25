/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x14];
    s32 (*f14)();
};
struct Type1 {
    char _p0[0x8];
    Type2 *f8;
};

s32 func_005015E0(s32, void *);
s32 gui_element_copy(s32, void *);
s32 func_0050D2C8(s32, void *, s32);

/* Copies a group from the second argument to the first when the source is a group (type id 8
   check): base fields and then the block from +0x40. Always returns 0. */
s32 func_0050C5C0(s32 destination, Type1 *source) {
    if (source->f8->f14(source, 8) != 0) {
        gui_element_copy(destination, source);
        func_005015E0(destination, source);
        func_0050D2C8(destination + 0x40, (void *)((char *)source + 0x40), 0x1C8);
    }
    return 0;
}
