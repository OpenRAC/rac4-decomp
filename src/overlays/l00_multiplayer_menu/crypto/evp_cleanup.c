/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void obj_name_cleanup(s32);

/* Remove the registered digest and cipher names. */
void evp_cleanup(void) {
    obj_name_cleanup(2);
    obj_name_cleanup(1);
}
