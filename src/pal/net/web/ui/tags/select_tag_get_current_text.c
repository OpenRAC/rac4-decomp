/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_slot_queue.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern char *select_tag_empty_text;
extern s32 xml_node_first_child(void *);
extern s32 xml_node_value(void *);

/* Return the value held by the current queue item, or the default. */
char *select_tag_get_current_text(NetworkSlotQueue *queue)
{
    if (queue->capacity <= 0) {
        return select_tag_empty_text;
    }
    return (char *)xml_node_value((void *)xml_node_first_child(queue->slots[queue->current]));
}
