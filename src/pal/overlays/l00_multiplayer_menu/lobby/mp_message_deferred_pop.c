/* cflags: @ee29-01 -O2 -G8 */
#include "pal/l00_menu_queue.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

MenuQueueNode *mp_message_deferred_pop(void)
{
    MenuQueueNode *node = mp_message_deferred_head;

    if (node != NULL) {
        mp_message_deferred_head = node->next;
        if (mp_message_deferred_head == NULL)
            D_00220ACC = NULL;
        node->next = D_00220ABC;
        D_00220ABC = node;
    }
    return node;
}
