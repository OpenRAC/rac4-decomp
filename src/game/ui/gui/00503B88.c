#include "common.h"
#include "names/game.h"
typedef struct {
    s32 a, b, c;
} GuiEvent;
extern GuiEvent *func_00503B70(GuiEvent *);
extern void gui_event_init(GuiEvent *, s32, s32, s32, s32);
/* Constructs 16 events and fills each with an empty event; returns the list. */
GuiEvent *func_00503B88(GuiEvent *events)
{
    GuiEvent *p = events;
    s32 count = 15;
    GuiEvent value;
    do {
        func_00503B70(p);
        p++;
        count--;
    } while (count != -1);
    gui_event_init(&value, 0, 0, 0, 0);
    {
        GuiEvent *next = events;
        do {
            *next = value;
            next++;
        } while ((s32)next < (s32)(events + 16));
    }
    return events;
}
