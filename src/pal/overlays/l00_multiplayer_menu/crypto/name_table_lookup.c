/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004F7320. */
#include "common.h"

extern s32 func_00403498(const char *, const char *);
typedef struct E { char *name; } E;

/* Finds `name`, lower-cased into a 48-byte buffer, in a null-terminated table of named entries
   and stores the entry in `out`. Returns 0, or 0x217 when absent. */
s32 func_003FFB80__pal(E **out, E **list, const u8 *name) {
    char buf[48];
    s32 i;

    for (i = 0; name[i] != 0; i++) {
        buf[i] = ((u8)(name[i] - 'A') < 26) ? name[i] + 0x20 : name[i];
    }
    buf[i] = 0;
    for (i = 0; list[i] != 0; i++) {
        if (func_00403498(list[i]->name, buf) == 0) {
            *out = list[i];
            return 0;
        }
    }
    return 0x217;
}
