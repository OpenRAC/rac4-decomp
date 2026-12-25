#include "common.h"
#include "names/net.h"

/* Returns the difference of the two u16 values, left minus right. */
s32 net_compare_u16(u16 *left, u16 *right) {
    u16 b = *right;
    return *left - b;
}
