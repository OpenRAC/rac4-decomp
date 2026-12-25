#include "common.h"
#include "names/levels.h"

// Call `err_get_error_values`(0, 0, 0, 0, 0).

extern void err_get_error_values(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* Calls err_get_error_values without removing the entry. */
void err_peek_error(void) {
    err_get_error_values(0, 0, 0, 0, 0);
}
