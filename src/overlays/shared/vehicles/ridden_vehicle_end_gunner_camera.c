#include "common.h"
#include "names/levels.h"

extern void func_00520C50(unsigned char arg0, int arg1);
extern void walker_reset_weapons(void *object);

/* Fires func_00520C50 unless the state byte at +0x33C is 0x7F, then stores 0x40 in that byte and calls `walker_reset_weapons` with the first argument. */
void ridden_vehicle_end_gunner_camera(int arg0, void *arg1) {
    if (((unsigned char *)arg1)[0x33C] != 0x7F) {
        func_00520C50(((unsigned char *)arg1)[0x33C], 0);
    }
    ((unsigned char *)arg1)[0x33C] = 0x40;
    walker_reset_weapons((void *)arg0);
}
