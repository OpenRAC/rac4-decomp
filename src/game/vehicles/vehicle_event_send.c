#include "common.h"
#include "names/game.h"
extern void *guber_event_find(char *, int, int);
extern char *guber_event_create(char *, int, int, int);
extern void guber_event_write(void *, const void *, int);
/* Queues a network event of the given type for a vehicle, carrying value and aimed at target
   client, unless one of that type is already queued. Types 6 and 13 are sent only once per
   vehicle. */
void vehicle_event_send(char *vehicle, int value, unsigned short type, int target_client)
{
    char *event;
    int data;
    if (type == 6 || type == 13) {
        if (*(int *)(vehicle + 0x304))
            return;
        *(int *)(vehicle + 0x304) = 1;
    }
    if (guber_event_find(vehicle, type, 0))
        return;
    event = guber_event_create(vehicle, type, 0, -1);
    data = value;
    guber_event_write(event, &data, 4);
    *(int *)(event + 0x50) = target_client;
    *(int *)(vehicle + 0x320) = 0;
}
