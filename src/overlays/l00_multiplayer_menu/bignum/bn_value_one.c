#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 bn_value_one_bignum[];

/* Returns the address of the static table at `bn_value_one_bignum`. */
u32 bn_value_one(void) {
    return (u32)bn_value_one_bignum;
}
