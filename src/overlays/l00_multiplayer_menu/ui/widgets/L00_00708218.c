/* cflags: @ee29 -O2 -G8 */
#include "common.h"

extern u8 D_002209A2;
/* Read the old byte and replace it with the caller byte, returning the previous byte. */

/* Sets the byte at D_002209A2 and returns its previous value. */
u8 func_L00_00708218(u8 value) {
    u8 previous;

    previous = D_002209A2;
    D_002209A2 = value;
    return previous;
}
