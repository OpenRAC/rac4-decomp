/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern void dme_heap_free(void **);
/* Frees the object; returns 2 when it is NULL. */
s32 net_address_query_destroy(void *query) {
    void *p = NULL;
    if (query == NULL) {
        return 2;
    }
    p = query;
    dme_heap_free(&p);
    return 0;
}
