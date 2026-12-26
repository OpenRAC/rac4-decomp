#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct { unsigned type:4; unsigned payload_size:6; unsigned c:4; unsigned rest:18; int pad; int guber_id; char pad2[68]; int target_client; char payload_used; char unsent; } GuberEvent;
extern GuberEvent *guber_event_alloc(void);
extern void guber_event_set_times(GuberEvent *, int, int);
extern int local_client_index[];
/* Allocates a network event of the given type for the object whose id is at guber, with no
   payload and no target client, sets its send delay and lifetime, and returns it. */
GuberEvent *guber_event_create(int *guber, int type, int delay, int lifetime) {
 GuberEvent *event = guber_event_alloc();
 event->type = type;
 event->guber_id = *guber;
 event->payload_size = 0;
 event->c = local_client_index[0];
 event->payload_used = 0;
 event->target_client = -1;
 event->unsent = 1;
 guber_event_set_times(event, delay, lifetime);
 return event;
}
