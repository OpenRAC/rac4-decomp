/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct SvSock SvSock;
struct SvSock {
    s32 f0;
    s32 heap;
    s32 vtable;
};

extern s32 sv_socket_vtable_view[];
#define D_00170020 (D_00170020_[0])

/* Base constructor: stores the heap and the base table and clears the first word. */
void svsock_init(SvSock *object, s32 heap) {
    object->heap = heap;
    object->vtable = &sv_socket_vtable;
    object->f0 = 0;
}
