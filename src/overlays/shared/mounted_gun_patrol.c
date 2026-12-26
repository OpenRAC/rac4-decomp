#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern int level_splines[];
extern void mounted_gun_patrol_spline(void *, int);
extern void mounted_gun_circle_host(void);

// Run `mounted_gun_patrol_spline` with the `level_splines` entry for the linked +0x1D0 state,
// or `mounted_gun_circle_host` when that state is -1.
void mounted_gun_patrol(unsigned char *object) {
    int state = *(int *)(*(unsigned char **)(object + 0xAC) + 0x1D0);
    if (state != -1) {
        mounted_gun_patrol_spline(object, level_splines[state]);
    } else {
        mounted_gun_circle_host();
    }
}
