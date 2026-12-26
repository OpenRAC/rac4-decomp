#include "common.h"
#include "names/game.h"
typedef struct {
    s32 a, b, c;
} GuiEvent;
typedef struct {
    s32 write;
    s32 pad;
    s32 count;
    s32 padC;
    GuiEvent entries[64];
} GuiEventQueue;
extern s32 gui_event_queue_drop_oldest(GuiEventQueue *);
/* Appends an event to the 64-entry ring, dropping the oldest when it is full; returns 1. */
s32 gui_event_queue_push(GuiEventQueue *queue, GuiEvent *event)
{
    if (queue->count == 64)
        gui_event_queue_drop_oldest(queue);
    queue->entries[queue->write] = *event;
    queue->write = (queue->write + 1) % 64;
    queue->count++;
    return 1;
}
