#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void copy_aligned(void *, const void *, u32);
extern s32 mp_profile_records[];
extern s32 mp_profiles_short[];

/* Restores the menu's saved table. */
void mp_profile_records_restore(void) {
    copy_aligned(mp_profile_records, mp_profiles_short, 0xF00);
}
