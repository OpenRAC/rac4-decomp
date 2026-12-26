/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct ShipMoby ShipMoby;
typedef struct ShipVars ShipVars;
typedef struct Vehicle Vehicle;
struct Vehicle {
    char net_id[0x2B0];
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

s32 hover_ship_reset_moby(s32);

/* Calls `hover_ship_reset_moby` on the moby of the vehicle held in the moby's private data. */
void hover_ship_reset_from_vehicle(ShipMoby *moby) {
    hover_ship_reset_moby(moby->vars->vehicle->moby);
}
