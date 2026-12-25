#include "common.h"
#include "names/resident_data.h"

extern s32 match_results[];

/* Turns the sign of `match_results` round. */
void func_L00_0073AAA0(void) {
    match_results[0] = -match_results[0];
}
