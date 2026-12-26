#include "common.h"
#include "names/levels.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t q[5];
} S_2BEE10;
extern S_2BEE10 D_003B1BB0;
extern void light_moby_spawn(S_2BEE10 *, u8 *, s32, s32);

/* from rac3-decomp's func_L01_0038E968 */
void eruptor_light(u8 *a0) {
    S_2BEE10 m = D_003B1BB0;
    light_moby_spawn(&m, a0 + 16, 0, 0);
}
