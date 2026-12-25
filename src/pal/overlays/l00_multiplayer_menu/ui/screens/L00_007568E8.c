/* cflags: -G0 */
#include "pal/menu_handoff.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/resident_data.h"

extern s32 mp_profiles;



s32 copy_aligned(s32, s32, s32);


void func_L00_007568E8(void) {
    copy_aligned((s32)mp_profile_records, (s32)&mp_profiles, 0xF00);
}
