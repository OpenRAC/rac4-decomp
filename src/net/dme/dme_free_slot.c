/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern void dme_heap_free(s32 *);
/* Frees the allocation in the slot if there is one. */
void dme_free_slot(s32 *slot) {
    if (*slot != 0) {
        dme_heap_free(slot);
    }
}
