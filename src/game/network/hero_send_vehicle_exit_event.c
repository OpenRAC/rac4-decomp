#include "common.h"
#include "names/game.h"

extern s32 guber_event_exists(s32 *, s32);
extern void *guber_event_create(s32 *, s32, s32, s32);
extern void guber_event_write(void *, void *, s32);

/* Unless one already exists, creates a guber event of type 6 holding the two bytes. */
void hero_send_vehicle_exit_event(s32 *guber, s32 first_flag, s32 second_flag)
{
    u8 byte;
    void *event;
    if (!guber_event_exists(guber, 6)) {
        event = guber_event_create(guber, 6, 0, 0);
        byte = first_flag;
        guber_event_write(event, &byte, 1);
        byte = second_flag;
        guber_event_write(event, &byte, 1);
    }
}
