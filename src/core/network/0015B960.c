/* cflags: -G0 */
#include "common.h"

extern u8 D_001725E8;

/* Sets the byte at D_001725E8, which makes the next network update send its second report
   immediately. */
void func_0015B960(void) {
    D_001725E8 = 1;
}
