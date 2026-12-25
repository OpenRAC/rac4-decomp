#include "common.h"
#include "names/game.h"

typedef struct {
    u32 target;
    u32 flags;
    u32 data;
} GuiEvent;

/* Fills an event with its target id, its flags (low and high halves combined) and its data word. */
void gui_event_init(GuiEvent *event, u32 target, u32 low, u32 high, u32 data)
{
    event->target = target;
    event->flags = low | high;
    event->data = data;
}
