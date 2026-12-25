#include "common.h"
#include "names/net.h"

extern s32 dme_heap_free(s32*);

// Stores its argument in a local and passes the local's address on when the argument is nonzero.
void func_01ED3F20(s32 arg0) {
    s32 local;

    local = arg0;
    if (arg0 != 0) {
        dme_heap_free(&local);
    }
}
