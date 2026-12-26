#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

/* Stores a position and a rotation as the carrier's base transform (pvar+0xD70 and +0xD80). */
void carrier_set_base_transform(void *vars, u128 position, u128 *angle) {
    u128 tmp[1];

    tmp[0] = *angle;
    *(u128 *)((u8 *)vars + 0xD70) = position;
    *(u128 *)((u8 *)vars + 0xD80) = tmp[0];
}
