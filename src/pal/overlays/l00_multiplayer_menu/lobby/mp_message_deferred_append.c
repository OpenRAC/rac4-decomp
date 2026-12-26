/* cflags: -Wuninitialized */
#include "pal/l00_menu_queue.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

MenuQueueNode *mp_message_deferred_head = NULL;
MenuQueueNode *D_00220ACC = NULL;

/* Appends a message record to the end of a linked list, keeping the head pointer set. */
void mp_message_deferred_append(MenuQueueNode *node)
{
    if (D_00220ACC != NULL)
        D_00220ACC->next = node;
    D_00220ACC = node;
    if (mp_message_deferred_head == NULL)
        mp_message_deferred_head = node;
}
