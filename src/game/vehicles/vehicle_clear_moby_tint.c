#include "common.h"
#include "names/game.h"

extern void *moby_get_reaction_vars(int);
extern void moby_clear_tint(int, int);

/* Clears the halfword at +0x5C of the data bound to the vehicle's moby, if there is any, and
   removes the moby's tint. */
void vehicle_clear_moby_tint(void *vehicle) {
    void *moby_data;

    moby_data = moby_get_reaction_vars(*(int *)((unsigned char *)vehicle + 0x2B0));
    if (moby_data != 0) {
        *(short *)((unsigned char *)moby_data + 0x5C) = 0;
    }
    moby_clear_tint(*(int *)((unsigned char *)vehicle + 0x2B0), 0);
}
