#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 dh_default_method_getter[];

// Store the value in the first word of `dh_default_method_getter`.
void dh_set_default_method_getter(s32 value) {
    dh_default_method_getter[0] = value;
}
