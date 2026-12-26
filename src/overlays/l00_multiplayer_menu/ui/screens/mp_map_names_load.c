#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 func_L00_005C9F50(s32);
extern s32 mp_option_choice_strings[];

// Fill the 11-entry table `mp_option_choice_strings` with func_L00_005C9F50 lookups for the ids
// 0x2EB5-0x2EBF.
void mp_map_names_load(void) {
    mp_option_choice_strings[0] = func_L00_005C9F50(0x2EB5);
    mp_option_choice_strings[1] = func_L00_005C9F50(0x2EB6);
    mp_option_choice_strings[2] = func_L00_005C9F50(0x2EB7);
    mp_option_choice_strings[3] = func_L00_005C9F50(0x2EB8);
    mp_option_choice_strings[4] = func_L00_005C9F50(0x2EB9);
    mp_option_choice_strings[5] = func_L00_005C9F50(0x2EBA);
    mp_option_choice_strings[6] = func_L00_005C9F50(0x2EBB);
    mp_option_choice_strings[7] = func_L00_005C9F50(0x2EBC);
    mp_option_choice_strings[8] = func_L00_005C9F50(0x2EBD);
    mp_option_choice_strings[9] = func_L00_005C9F50(0x2EBE);
    mp_option_choice_strings[10] = func_L00_005C9F50(0x2EBF);
}
