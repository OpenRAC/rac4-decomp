/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_slot_queue.h"
#include "names/pal/net.h"

extern char *D_0016E608;
extern s32 xml_node_first_child(void *);
extern s32 xml_node_value(void *);

/* Return the value held by the current queue item, or the default. */
char *func_01EF7C5C__pal(NetworkSlotQueue *queue)
{
    if (queue->capacity <= 0) {
        return D_0016E608;
    }
    return (char *)xml_node_value((void *)xml_node_first_child(queue->slots[queue->current]));
}
