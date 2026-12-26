#include "common.h"
#include "names/game.h"
typedef struct {
    int a, b, c;
} GuiEvent;
typedef struct {
    int f0, read, count, fC;
    GuiEvent records[64];
} GuiEventQueue;
extern int gui_event_queue_drop_oldest(GuiEventQueue *);
/* Copies the oldest event to out and removes it; returns 0 when the queue is empty. */
int gui_event_queue_pop(GuiEventQueue *queue, GuiEvent *out)
{
    if (!queue->count)
        return 0;
    *out = queue->records[queue->read];
    gui_event_queue_drop_oldest(queue);
    return 1;
}
