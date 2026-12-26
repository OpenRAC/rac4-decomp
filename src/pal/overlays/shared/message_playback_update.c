#include "pal/message_queue.h"
#include "names/pal/levels.h"

/* Process the next queued message and its sound and subtitle timers. */
void message_playback_update(void)
{
#include "pal/message_queue_body.inc"
}
