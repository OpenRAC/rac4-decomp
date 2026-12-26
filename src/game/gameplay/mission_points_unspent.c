#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 mission_points_earned(void);
extern s16 mission_points_spent_view[];
#define D_00171B5C (D_00171B5C_[0])

/* Returns the points summed by `mission_points_earned` minus the 16-bit value `mission_points_spent`, probably the
   points still to spend. */
s32 mission_points_unspent(void) {
    return mission_points_earned() - mission_points_spent;
}
