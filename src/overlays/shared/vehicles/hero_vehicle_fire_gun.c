/* cflags: @ee29 -O2 -G0 -ffast-math -Wuninitialized */
#include "common.h"
#include "names/levels.h"

extern int hover_ship_fire_gun(unsigned int, unsigned int, int, unsigned int);

/* Calls the vehicle's gun routine with the request's target and color when the hero is in a
   vehicle. Returns the hero's vehicle pointer, or that routine's result. */
int hero_vehicle_fire_gun(int request, int a2, int a3)
{
    int vehicle = *(int *)(*(unsigned int *)(request + 24) + 12020);

    if (vehicle)
        vehicle = hover_ship_fire_gun(*(int *)(vehicle + 688), request + 64, a3, *(int *)(request + 48));
    return vehicle;
}
