/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"




/* Clears all six lock-on target slots. */
void walker_clear_targets(s32 ignored, char *vars) {
    s32 *target;
    s32 remaining;

    target = (s32 *)(vars + 0x378);
    remaining = 5;
    do {
        remaining -= 1;
        if (*target != 0) {
            *target = 0;
        }
        target++;
    } while (remaining >= 0);
}
