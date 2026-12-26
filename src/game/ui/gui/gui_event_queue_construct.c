/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct GuiEventQueue GuiEventQueue;
struct GuiEventQueue {
    s32 f0;
    s32 f4;
    s32 f8;
};

s32 gui_event_construct(s32);

/* Constructs the 64 events of an event queue and empties it. */
void *gui_event_queue_construct(GuiEventQueue *queue) {
    s32 var_s2;
    unsigned char *var_s0;

    var_s0 = (unsigned char *)queue + 0x10;
    var_s2 = 0x3F;
    do {
        var_s2 -= 1;
        gui_event_construct((s32)var_s0);
        var_s0 += 0xC;
    } while (var_s2 != -1);
    queue->f0 = 0;
    queue->f4 = 0;
    queue->f8 = 0;
    return queue;
}
