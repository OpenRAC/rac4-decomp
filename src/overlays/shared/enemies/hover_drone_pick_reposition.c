#include "common.h"
#include "names/levels.h"

typedef struct DroneRepositionMoby DroneRepositionMoby;
typedef struct DroneRepositionCheckVars DroneRepositionCheckVars;
struct DroneRepositionCheckVars {
    char _p0[0x610];
    u8 f610;
};
struct DroneRepositionMoby {
    char _p0[0xAC];
    DroneRepositionCheckVars *vars;
};

s32 func_L00_005E60A0(s32);

/* Returns 1, except when vars+0x610 is set and func_L00_005E60A0(2) returns 0, when it returns
   0. The result chooses the drone's reposition state. */
s32 hover_drone_pick_reposition(DroneRepositionMoby *moby) {
    s32 result = 1;
    if (moby->vars->f610 != 0) {
        if (func_L00_005E60A0(2) == 0) goto zero;
        result = 1;
    }
    return result;
zero:
    return 0;
}
