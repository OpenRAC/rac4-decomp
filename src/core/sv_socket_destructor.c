/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x8];
    void *vtable;
};

void svsock_free(void *);
extern s32 sv_socket_vtable[];

/* C++ destructor: points the object's vtable at offset 8 back at `sv_socket_vtable` and, when bit 0 of
   flags is set, frees the object with `svsock_free`. */
void sv_socket_destructor(Type1 *object, s32 flags) {
    s32 should_free;

    should_free = flags & 1;
    object->vtable = sv_socket_vtable;
    if (should_free != 0) {
        svsock_free(object);
    }
}
