#include "common.h"

// Calls func_L01_004AAD50 with the moby and the first 16 bytes of its pvar.

typedef int u128 __attribute__((mode(TI)));

typedef struct Type1 {
    char _p0[0xAC];
    u128 *fAC;
} Type1;

extern void func_L01_004AAD50(Type1 *arg0, u128 arg1);

/* Draws the shot's trail; also passes the first quadword of the pvars, which the callee does not
   take. */
void func_L01_004AAD30(Type1 *moby) {
    func_L01_004AAD50(moby, *moby->fAC);
}
