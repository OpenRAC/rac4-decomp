#include "common.h"
#include "names/pal/levels.h"

// True for no moby; false if pvar+0x3B is set or the moby at +0xB8 is in state 5 below 100;
// otherwise the opposite of `walker_legs_is_moving`.

typedef struct VehicleMoby {
    char _p0[0x20];
    u8 f20;
    char _p21[0x6A - 0x21];
    u16 f6A;
} VehicleMoby;

typedef struct WalkerLegsVars {
    char _p0[0x3B];
    u8 f3B;
} WalkerLegsVars;

typedef struct Type1 {
    char _p0[0xAC];
    WalkerLegsVars *fAC;
    char _pB0[0xB8 - 0xB0];
    VehicleMoby *fB8;
} Type1;

extern s32 walker_legs_is_moving(Type1 *arg0);

/* Returns true for no moby; false when the data byte at +0x3B is set or the vehicle is in state
   5 below 100 frames; otherwise the opposite of walker_legs_is_moving. */
s32 walker_legs_is_at_rest(Type1 *moby) {
    VehicleMoby *vehicle;

    if (moby == 0) {
        return 1;
    }
    if (moby->fAC->f3B != 0) {
        return 0;
    }
    vehicle = moby->fB8;
    if (vehicle->f20 == 5 && vehicle->f6A < 100) {
        return 0;
    }
    return walker_legs_is_moving(moby) == 0;
}
