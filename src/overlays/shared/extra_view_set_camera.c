#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern u128 D_003B67C0[];

/* Copies two quadwords into D_003B67C0. */
void extra_view_set_camera(u128 *arg0, u128 *arg1) {
    D_003B67C0[0] = *arg0;
    D_003B67C0[1] = *arg1;
}
