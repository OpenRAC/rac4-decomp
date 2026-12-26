#include "common.h"
#include "names/core.h"

void voice_reset_program_cache();                                  /* extern */

/* Calls `voice_reset_program_cache`. */
void voice_release_vu_programs(void) {
    voice_reset_program_cache();
}
