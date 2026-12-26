/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F7320 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

typedef struct AlgNameEntry { char *name; } AlgNameEntry;

extern s32 lib_strcmp_forward(const char *, const char *);

/* Looks up a name in a null-terminated table of entries (whose first field is a lower case name string). The name is lower-cased into a 48-byte buffer first, so the lookup is case-insensitive.
 * Parameters: out receives the entry, list is the table, name the name to find. Returns 0, or 0x217 when no entry has that name. */
s32 alg_find_by_name(AlgNameEntry **entry_out, AlgNameEntry **table, const u8 *name) {
    char lower_name[48];
    s32 index;

    for (index = 0; name[index] != 0; index++) {
        lower_name[index] = ((u8)(name[index] - 'A') < 26) ? name[index] + 0x20 : name[index];
    }
    lower_name[index] = 0;
    for (index = 0; table[index] != 0; index++) {
        if (lib_strcmp_forward(table[index]->name, lower_name) == 0) {
            *entry_out = table[index];
            return 0;
        }
    }
    return 0x217;
}
