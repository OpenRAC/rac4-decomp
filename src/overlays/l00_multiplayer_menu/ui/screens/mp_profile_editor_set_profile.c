/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 mp_profile_records_restore();
s32 mp_edited_profile_index = 0;
s32 mp_profile_editor_new_profile = 0;

/* Restores the profile table from its saved copy, then selects which profile the editor works on
   and stores a second flag used by its input handling. */
void mp_profile_editor_set_profile(s32 profile_index, s32 flag) {
    mp_profile_records_restore();
    mp_edited_profile_index = profile_index;
    mp_profile_editor_new_profile = flag;
}
