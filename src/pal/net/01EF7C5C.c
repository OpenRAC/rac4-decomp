/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_slot_queue.h"

extern char *D_0016E608;
extern s32 func_01EE3960(void *);
extern s32 func_01EE3AAC(void *);

/* Return the value held by the current queue item, or the default. */
char *func_01EF7C5C__pal(NetworkSlotQueue *queue)
{
    if (queue->capacity <= 0) {
        return D_0016E608;
    }
    return (char *)func_01EE3AAC((void *)func_01EE3960(queue->slots[queue->current]));
}
