/* cflags: -Wuninitialized */
#include "pal/l00_menu_queue.h"
#include "names/pal/levels.h"

MenuQueueNode *D_00220ABC = NULL;

MenuQueueNode *mp_message_node_alloc(void)
{
    MenuQueueNode *node = D_00220ABC;

    if (node != NULL) {
        D_00220ABC = node->next;
        node->next = NULL;
    }
    return node;
}
