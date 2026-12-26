/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004F7320. */
#include "common.h"
#include "names/pal/game.h"

extern s32 lib_strcmp_forward(const char *, const char *);
typedef struct AlgNameEntry { char *name; } AlgNameEntry;

/* Finds `name`, lower-cased into a 48-byte buffer, in a null-terminated table of named entries
   and stores the entry in `out`. Returns 0, or 0x217 when absent. */
s32 alg_find_by_name(AlgNameEntry **out, AlgNameEntry **list, const u8 *name) {
    char buf[48];
    s32 i;

    for (i = 0; name[i] != 0; i++) {
        buf[i] = ((u8)(name[i] - 'A') < 26) ? name[i] + 0x20 : name[i];
    }
    buf[i] = 0;
    for (i = 0; list[i] != 0; i++) {
        if (lib_strcmp_forward(list[i]->name, buf) == 0) {
            *out = list[i];
            return 0;
        }
    }
    return 0x217;
}
