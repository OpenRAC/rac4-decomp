/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    s32 fields[4];
    s32 value;
    s32 reserved;
} Entry;
extern Entry D_003B7F30[];

/* Returns the word at +0x10 of the first queued squad command whose target is key, or 0. */
s32 squad_command_find_claimer(s32 target)
{
    s32 i = 0;
    do {
        if (D_003B7F30[i].fields[1] == target) {
            return D_003B7F30[i].value;
        }
        i++;
    } while (i < 8);
    return 0;
}
