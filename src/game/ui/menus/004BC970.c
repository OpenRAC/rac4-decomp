#include "common.h"
#include "names/game_data.h"
#include "names/resident_data.h"

s32 func_004BCA10();
s32 func_004BCAE0();
s32 func_004BCB90();
s32 func_0054AB78(s32);
extern s32 current_level;
extern s32 challenge_menu_level;

// Choose a result: func_004BCA10 when `current_level` equals
// func_0054AB78(`challenge_menu_level`), else func_004BCAE0, func_004BCA10 and
// func_004BCB90 in turn until one gives something other than -1. Returns 0 when
// all give -1.
s32 func_004BC970(void) {
    s32 result;

    result = -1;
    if (current_level == func_0054AB78(challenge_menu_level)) {
        result = func_004BCA10();
    }
    if (result == -1) {
        result = func_004BCAE0();
        if (result == -1) {
            result = func_004BCA10();
            if (result == -1) {
                result = func_004BCB90();
            }
        }
    }
    return result == -1 ? 0 : result;
}
