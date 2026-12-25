/* cflags: -G0 */
#include "common.h"

extern s32 D_21D940[];

/* Clears the pending state and flags of the background disc read. */
void func_001637F0(void) {
    s32 *request = D_21D940;

    request[1] = 0;
    request[2] = 0;
}
