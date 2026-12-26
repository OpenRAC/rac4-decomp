#include "common.h"
#include "names/levels.h"

s32 dnas_write_session_size();                              /* extern */

/* Calls `dnas_write_session_size`. */
s32 dnas_request_write_size_word(void) {
    return dnas_write_session_size();
}
