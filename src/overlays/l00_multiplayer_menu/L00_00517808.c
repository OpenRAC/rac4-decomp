/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern u8 D_0049E9E0[];

/* func_L00_00517808: Return the shared graphics state containing display mode, GS revision and
 * vertical sync callback information. */
u8 * func_L00_00517808(void) {
    return D_0049E9E0;
}
