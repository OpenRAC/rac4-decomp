/* cflags: */
/* C from the PAL source src/pal/game/ui/hud/message_is_pending.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    int mode, age, id, index, line, record, f18;
    unsigned int handle;
    short wait, duration, delay;
    unsigned char active, pending;
} MessageState;
typedef struct { s16 tail; s16 head; s16 count; s16 f6; s16 event_id; char _pA[0xE]; } MessageQueueView;
extern MessageState message_state[];
extern MessageQueueView message_queue[];
extern s32 D_00222010[2];
extern s32 int_wrap_range(void *, s32, s32, s32);

/* Tells whether id is the current one or is held by one of the queued slots of the 16-entry ring after its head. */
s32 message_is_pending(s16 id)
{
    s32 i;
    s32 next;
    MessageQueueView *e;

    if (message_state[0].id == id) {
        return 1;
    }
    for (i = 0; i < message_queue[0].count; i = next) {
        next = i + 1;
        e = &message_queue[int_wrap_range(D_00222010, message_queue[0].tail + next, 0, 0xF)];
        if (e->event_id == id) {
            return 1;
        }
    }
    return 0;
}
