/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern void *net_queue_insert_after(void *, s32, void *);

/* Inserts a node built from the pieces in spans at the head of the queue `queue`. */
void *net_queue_push_front(void *queue, void *spans)
{
    return net_queue_insert_after(queue, 0, spans);
}
