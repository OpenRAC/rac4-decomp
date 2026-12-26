#include "common.h"
#include "names/game.h"

typedef struct Moby Moby;
typedef struct VehicleVars VehicleVars;
struct VehicleVars {
    char _p0[0x2B4];
    s32 rider_index;
};
struct Moby {
    char _p0[0xAC];
    VehicleVars *vars;
};

/* Stores the riding hero's index in the object's variables (+0x2B4). */
void vehicle_set_rider(Moby *moby, s32 hero_index) {
    moby->vars->rider_index = hero_index;
}
