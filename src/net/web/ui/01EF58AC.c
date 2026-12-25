/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
};

extern s32 D_00170020_[];
#define D_00170020 (D_00170020_[0])

/* Base constructor: stores the heap and the base table and clears the first word. */
void func_01EF58AC(Type1 *object, s32 heap) {
    object->f4 = heap;
    object->f8 = &D_00170020;
    object->f0 = 0;
}
