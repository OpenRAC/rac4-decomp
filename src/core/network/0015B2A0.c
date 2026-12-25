#include "common.h"

extern u8 D_001737E1_[];
extern u8 D_0021DF98;

/* Sets the flags at D_001737E1 and D_0021DF98. */
void func_0015B2A0(void) {
    D_001737E1_[0] = 1;
    D_0021DF98 = 1;
}
