#include "common.h"
#include "names/levels.h"

// Call `err_get_error_values`(1, 0, 0, 0, 0).

extern s64 err_get_error_values(s32 flags, void **first, s32 *firstLength, void **second, s32 *secondLength);

/* Returns the oldest queued error code and removes it, or 0 if the queue is empty. */
s64 err_get_error(void) {
    return err_get_error_values(1, NULL, NULL, NULL, NULL);
}
