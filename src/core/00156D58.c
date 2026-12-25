/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xB0];
    void *fB0;
};

void func_01EF3748(void *);
extern s32 D_0016FF60[];

/* C++ destructor: points the object's vtable at offset 0xB0 back at D_0016FF60 and, when bit 0
   of flags is set, frees the object with func_01EF3748. */
void func_00156D58(Type1 *object, s32 flags) {
    s32 should_free;

    should_free = flags & 1;
    object->fB0 = D_0016FF60;
    if (should_free != 0) {
        func_01EF3748(object);
    }
}
