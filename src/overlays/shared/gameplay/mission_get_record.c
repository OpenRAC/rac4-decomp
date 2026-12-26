/* Load the global pointer to a callback slot, return zero if either pointer is null, otherwise call the callback. */
/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 (**mission_record_getter_table)();

/* Returns the mission record from the first function of the table at `mission_record_getter_table`, passing the
   caller's arguments through, or 0 when there is none. */
s32 mission_get_record(void) {
    s32 (*temp_v0)();

    if ((mission_record_getter_table == NULL) || (temp_v0 = *mission_record_getter_table, (temp_v0 == NULL))) {
        return 0;
    }
    return temp_v0();
}
