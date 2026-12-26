#include "common.h"
#include "names/level_00.h"

extern u8 bn_value_one_bignum[];

/* Returns the address of the static table at `bn_value_one_bignum`. */
u32 func_L00_00546E60(void) {
    return (u32)bn_value_one_bignum;
}
