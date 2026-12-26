#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s16 player_max_health_view[];
#define D_00171B50 (D_00171B50_[0])

// Check if global value modulo 5 is 0
s32 hero_health_gain_is_full_refill(void) {
    return (player_max_health % 5) == 0;
}
