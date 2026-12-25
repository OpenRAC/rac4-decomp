/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004F7320. */
#include "common.h"
#include "names/levels.h"

typedef struct {
    const s8 *name;
} NamedEntry;

extern s32 func_L00_00533488(const s8 *, const s8 *);

/* Finds `name`, lower-cased into a 48-byte buffer, in a null-terminated table of named entries
   and stores the entry in `out`. Returns 0, or 0x217 when absent. */
s32 name_table_lookup(const NamedEntry **out, const NamedEntry **table, const u8 *name)
{
    s8 lower_name[48];
    s32 i;

    for (i = 0; name[i] != 0; i++) {
        lower_name[i] = (u8)(name[i] - 'A') < 26 ? name[i] + ('a' - 'A') : name[i];
    }
    lower_name[i] = 0;

    for (i = 0; table[i] != NULL; i++) {
        if (func_L00_00533488(table[i]->name, lower_name) == 0) {
            *out = table[i];
            return 0;
        }
    }
    return 0x217;
}
