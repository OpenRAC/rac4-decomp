/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct ShipMoby ShipMoby;
typedef struct ShipVars ShipVars;
typedef struct Vehicle Vehicle;
struct Vehicle {
    char _p0[0x2B0];
    s32 moby;
};
struct ShipVars {
    char _p0[0x170];
    Vehicle *vehicle;
};
struct ShipMoby {
    char _p0[0xAC];
    ShipVars *vars;
};

s32 func_L05_00465258(s32);

/* Calls func_L05_00465258 on the moby of the vehicle held in the moby's private data. */
void func_L05_00464500(ShipMoby *moby) {
    func_L05_00465258(moby->vars->vehicle->moby);
}
