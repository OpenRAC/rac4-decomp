#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 voice_roster_ids;
s32 voice_roster_count = 0;
/* Stores its two arguments in two small globals. */
void voice_roster_set(s32 arg0, s32 arg1) {
    voice_roster_count = arg0;
    voice_roster_ids = arg1;
}
