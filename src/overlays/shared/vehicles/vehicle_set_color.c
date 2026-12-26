/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Vehicle Vehicle;
typedef struct VehicleMoby VehicleMoby;
struct VehicleMoby {
    char _p0[0x60];
    s32 color;
};
struct Vehicle {
    char _p0[0x2B0];
    VehicleMoby *moby;
};

s32 func_006F5670(s32);
s32 func_L00_005F4648(void *, s32);
extern s32 is_multiplayer_view[];
#define D_0021E6B4 (D_0021E6B4_[0])

/* Sets the color value of a vehicle's moby from the color table entry `index`. In multiplayer it
   also passes the moby and index to func_L00_005F4648. */
void vehicle_set_color(Vehicle *vehicle, s32 color_index) {
    vehicle->moby->color = func_006F5670(color_index);
    if (is_multiplayer == 1) {
        func_L00_005F4648(vehicle->moby, color_index);
    }
}
