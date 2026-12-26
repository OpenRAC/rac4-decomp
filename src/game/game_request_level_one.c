/* cflags: -G8 */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

void level_change_request(s32, s32, s32);
extern s32 D_00171B2C[];
extern s16 D_1DFC48[];

s32 cutscene_skip_flags = 0;

// Sets the three globals and calls `level_change_request`; the first two stores are a
// chained assignment, as retail's order needs.
void game_request_level_one(void) {
    D_1DFC48[0] = (D_00171B2C[0] = 1);
    cutscene_skip_flags = 1;
    level_change_request(1, 1, -1);
}
