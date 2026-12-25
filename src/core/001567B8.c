/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x8];
    void *f8;
};

void func_01EF58F4(void *);
extern s32 D_00170020[];

/* C++ destructor: points the object's vtable at offset 8 back at D_00170020 and, when bit 0 of
   flags is set, frees the object with func_01EF58F4. */
void func_001567B8(Type1 *object, s32 flags) {
    s32 should_free;

    should_free = flags & 1;
    object->f8 = D_00170020;
    if (should_free != 0) {
        func_01EF58F4(object);
    }
}
