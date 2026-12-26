#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct FlyingRiderVars FlyingRiderVars;
struct FlyingRiderVars {
    char _p0[0x3C0];
    s32 f410;
};
struct Moby {
    char _p0[0xAC];
    FlyingRiderVars *vars;
};

s32 flying_rider_reset(void *);
s32 flying_rider_is_destroyed(void *);


/* Resets the flying rider when the word at +0x3C0 of its private data is set and it is in its
   destroyed state. */
void flying_rider_reset_if_destroyed(Moby *moby) {
    if ((moby->vars->f410 != 0) && (flying_rider_is_destroyed(moby) != 0)) {
        flying_rider_reset(moby);
    }
}
