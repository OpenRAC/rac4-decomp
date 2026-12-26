#include "common.h"
#include "names/levels.h"

void dnas_write_session_size();                              /* extern */

/* Calls `dnas_write_session_size`. */
void dnas_request_write_size_word(void) {
    dnas_write_session_size();
}
