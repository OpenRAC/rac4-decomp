/* cflags: */
/* C from the PAL source src/pal/overlays/shared/weapons/blast_spawn_light.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/levels.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t q[5];
} S_2BEE10;
extern S_2BEE10 D_003B2410;
extern void light_moby_spawn(S_2BEE10 *, u8 *, s32, s32);

/* PAL: from rac3-decomp's func_L01_0038E968 */
void dome_blast_spawn_light(u8 *a0) {
    S_2BEE10 m = D_003B2410;
    light_moby_spawn(&m, a0 + 16, 0, 0);
}
