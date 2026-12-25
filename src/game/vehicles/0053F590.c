#include "common.h"
#include "names/game.h"

extern void *func_00476660(int);
extern void moby_clear_tint(int, int);

/* Clears the halfword at +0x5C of the data bound to the vehicle's moby, if there is any, and
   removes the moby's tint. */
void func_0053F590(void *vehicle) {
    void *moby_data;

    moby_data = func_00476660(*(int *)((unsigned char *)vehicle + 0x2B0));
    if (moby_data != 0) {
        *(short *)((unsigned char *)moby_data + 0x5C) = 0;
    }
    moby_clear_tint(*(int *)((unsigned char *)vehicle + 0x2B0), 0);
}
