/* cflags: -mno-split-addresses */
#include "net_allocator.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x18];
    s32 f18;
};


/* Frees the download memory buffer object to its heap. */
void func_01F0C4CC(Type1 *sink) {
    func_01EF0550(sink->f18, (s32)sink);
}
