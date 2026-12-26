#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

s32 func_L00_005BCBF0(void *, void *, s32);
extern s32 mp_profile_records_view[];
extern s32 mp_profiles_short_view[];
#define D_003DB030 (D_003DB030_[0])
#define D_1DFD70 (D_1DFD70_[0])

/* Copies the eight profile records (0xF00 bytes) into their saved copy. */
void mp_profiles_save_backup(void) {
    func_L00_005BCBF0(&mp_profiles_short, &mp_profile_records, 0xF00);
}
