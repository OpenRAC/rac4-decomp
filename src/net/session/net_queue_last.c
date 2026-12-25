/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Return the last node of the observed allocator-backed list. */


/* Returns the last node of the queue `queue`, or NULL. */
void *net_queue_last(void *queue) {
    void *next;
    void *last;

    last = NULL;
    if ((queue != NULL) && ((*(void **)((s8 *)(queue) + (8))) != NULL) && ((*(u32 *)((s8 *)(queue) + (0))) != 0)) {
        next = (*(void **)((s8 *)(queue) + (0xC)));
        if (next != NULL) {
            do {
                last = next;
                next = NULL;
                if (last != NULL) {
                    next = (*(void **)((s8 *)(last) + (4)));
                }
            } while (next != NULL);
        }
    }
    return last;
}
