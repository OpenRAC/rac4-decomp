#include "common.h"
#include "names/game.h"

extern void popup_queue_init(char *);

/* Resets a popup queue. */
void popup_queue_clear(char *queue) {
    popup_queue_init(queue);
}
