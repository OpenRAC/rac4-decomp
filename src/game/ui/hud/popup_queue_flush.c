#include "common.h"
#include "names/game.h"

void popup_queue_clear(s32 *);                             /* extern */
void popup_queue_mark_pending();                                  /* extern */

/* Marks every waiting popup in the bit array, zeroes the queue's first word and resets the
   queue. */
void popup_queue_flush(s32 *queue) {
    popup_queue_mark_pending();
    *queue = 0;
    popup_queue_clear(queue);
}
