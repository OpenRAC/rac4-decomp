/* cflags: -G0 */
#include "common.h"

/* Returns the point strip of the path entry of a beam link, or 0 when it has none. */
s32 func_L01_0043C160(char *moby) {
    char *entry=*(char**)(*(char**)(moby+172)+108);
    if(entry) return *(s32*)(entry+16);
    return 0;
}
