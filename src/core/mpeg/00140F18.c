/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern void mpeg_error(void *, void *);
extern u8 D_00195460[];

/* Reports the decoder error message at D_00195460. */
void func_00140F18(void *arg0) {
    mpeg_error(arg0, D_00195460);
}
