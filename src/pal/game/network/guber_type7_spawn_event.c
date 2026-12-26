#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Data {
    s16 coordinate;
    u8 pad[14];
    s32 result;
    s32 value;
} Data;

s32 guber_type7_channel = 0;
extern s32 object_id_none;
extern s32 guber_make_next_id(s32, s32);
extern void *guber_event_create(s32, s32, s32, s32);
extern void guber_event_write(void *, void *, s32);

/* Announces a new spawned type-7 guber: reserves a UID and queues event 0 carrying it, the moby
   class, the flags and a parent UID (the default when none is given). Returns the UID and, if
   asked, the event. */
s32 guber_type7_spawn_event(s16 a0, s16 a1, void **a2, s32 *a3)
{
    s32 result;
    void *context;
    Data data;
    s32 value;

    result = guber_make_next_id(6, -1);
    context = guber_event_create(guber_type7_channel, 0, 0, 0xFA);
    value = object_id_none;
    if (a3 != 0) {
        value = *a3;
    }
    data.result = result;
    guber_event_write(context, &data.result, 4);
    data.coordinate = a0;
    guber_event_write(context, &data.coordinate, 2);
    data.coordinate = a1;
    guber_event_write(context, &data.coordinate, 2);
    data.value = value;
    guber_event_write(context, &data.value, 4);
    if (a2 != 0) {
        *a2 = context;
    }
    return result;
}
