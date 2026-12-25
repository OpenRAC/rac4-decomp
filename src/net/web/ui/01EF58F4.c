/* cflags: -mno-split-addresses */
#include "net_allocator.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x4];
    s32 f4;
};


/* Frees the object to the heap stored in it. */
void func_01EF58F4(Type1 *object) {
    func_01EF0550(object->f4, (s32)object);
}
