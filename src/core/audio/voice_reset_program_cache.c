/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 voice_vu_program_loaded;

/* Clears `voice_vu_program_loaded`, probably the record of which VU program is loaded. */
void voice_reset_program_cache(void) {
    voice_vu_program_loaded = 0;
}
