#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct {
    u32 header;
    u32 created_tick;
    char p8[0x44];
    u32 send_tick;
} GuberEvent;
typedef struct {
    u8 pad[0x218];
    u32 tick;
} Profile00172160;
extern Profile00172160 online_session_state;

/* Stamps a network event with the current tick, sets its send tick delay ticks ahead, and stores
   delay plus lifetime in the header's upper bits, or 0 when lifetime is not positive. */
void guber_event_set_times(GuberEvent *event, s32 delay, s32 lifetime)
{
    u32 now = online_session_state.tick;
    event->created_tick = now;
    if (lifetime > 0)
        event->header = (event->header & 0x3FFF) |
                ((online_session_state.tick + delay + lifetime - now) << 14);
    else
        event->header &= 0x3FFF;
    event->send_tick = online_session_state.tick + delay;
}
