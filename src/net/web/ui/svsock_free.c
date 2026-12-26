/* cflags: -mno-split-addresses */
#include "net_allocator.h"
#include "names/net.h"

typedef struct SvSock SvSock;
struct SvSock {
    char _p0[0x4];
    s32 heap;
};


/* Frees the object to the heap stored in it. */
void svsock_free(SvSock *object) {
    heap_free(object->heap, (s32)object);
}
