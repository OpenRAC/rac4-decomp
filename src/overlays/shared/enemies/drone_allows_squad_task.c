#include "common.h"
#include "names/levels.h"

/* Returns whether the second argument is 3. */
s32 drone_allows_squad_task(s32 unused, s32 value) {
    return value == 0x3;
}
