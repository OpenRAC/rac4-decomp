#include "common.h"
#include "names/net.h"

extern s32 dme_heap_free(s32 *);

/* Passes the address of a stack copy of arg0 to `dme_heap_free` when arg0 is nonzero. */
void net_schema_free(s32 arg0) {
    s32 tmp;

    tmp = arg0;
    if (arg0 != 0) {
        dme_heap_free(&tmp);
    }
}
