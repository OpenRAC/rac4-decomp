#include "common.h"
#include "names/core.h"

void voice_release_vu_programs();                                  /* extern */

/* Calls `voice_release_vu_programs`. */
void voice_end_frame(void) {
    voice_release_vu_programs();
}
