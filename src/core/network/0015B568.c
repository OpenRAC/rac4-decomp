/* cflags: -G0 */
#include "common.h"

extern u8 D_001725E0;

/* Sets the byte at D_001725E0, which makes the next network update send its report immediately. */
void func_0015B568(void) {
    D_001725E0 = 1;
}
