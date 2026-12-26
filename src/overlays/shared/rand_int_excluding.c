#include "common.h"
#include "names/levels.h"

extern s32 func_0058FF08(s32 a0);

// Looks up entry (count - 1) and returns it, or one more when that entry is at least excluded.
s32 rand_int_excluding(s32 count, s32 excluded) {
    s32 pick = func_0058FF08(count - 1);
    if (pick >= excluded) {
        pick = pick + 1;
    }
    return pick;
}
