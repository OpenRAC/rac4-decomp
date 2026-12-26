#include "pal/message_queue.h"
#include "names/pal/levels.h"

/* Process the next queued message and its sound and subtitle timers. */
void message_update_l15_pal(void)
{
#include "pal/message_queue_body.inc"
}
