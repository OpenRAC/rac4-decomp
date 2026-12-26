#include "common.h"
#include "names/levels.h"
void *vehicle_find_mp_menu();                          /* extern */

/* Returns the value stored for the key passed through to the lookup, or 0 when it has none. */
s32 moby_value_get(void) {
    void *entry;

    entry = vehicle_find_mp_menu();
    if (entry != NULL) {
        return (*(s32 *)((u8 *)(entry) + 4));
    }
    return 0;
}
