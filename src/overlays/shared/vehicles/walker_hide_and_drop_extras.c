#include "common.h"
#include "names/levels.h"

extern void func_004E7A58(void *, int);
extern void ridden_vehicle_release_attached(void *, int);

// Clear the +0x98 word and set bits 0 and 6 of the +0x34 flags, then run
// `ridden_vehicle_release_attached` when the linked +0x2F0 byte is set, otherwise
// func_004E7A58.
void walker_hide_and_drop_extras(unsigned char *object) {
    *(int *)(object + 0x98) = 0;
    *(unsigned short *)(object + 0x34) |= 0x41;
    if (*(*(unsigned char **)(object + 0xAC) + 0x2F0) != 0) {
        ridden_vehicle_release_attached(object, 0);
    } else {
        func_004E7A58(object, 0);
    }
}
