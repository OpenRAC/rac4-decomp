#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_L00_005C9F50(s32);
extern s32 mp_two_list_option_strings[];

// Fill the 22-entry table `mp_two_list_option_strings` with func_L00_005C9F50 lookups for the ids
// 0x2CF4-0x2CF9, 0x30DE-0x30EB and 0x3523-0x3524.
void mp_skin_names_load(void) {
    mp_two_list_option_strings[0] = func_L00_005C9F50(0x2CF4);
    mp_two_list_option_strings[1] = func_L00_005C9F50(0x2CF5);
    mp_two_list_option_strings[2] = func_L00_005C9F50(0x2CF6);
    mp_two_list_option_strings[3] = func_L00_005C9F50(0x2CF7);
    mp_two_list_option_strings[4] = func_L00_005C9F50(0x2CF8);
    mp_two_list_option_strings[5] = func_L00_005C9F50(0x2CF9);
    mp_two_list_option_strings[6] = func_L00_005C9F50(0x30DE);
    mp_two_list_option_strings[7] = func_L00_005C9F50(0x30DF);
    mp_two_list_option_strings[8] = func_L00_005C9F50(0x30E0);
    mp_two_list_option_strings[9] = func_L00_005C9F50(0x30E1);
    mp_two_list_option_strings[10] = func_L00_005C9F50(0x30E2);
    mp_two_list_option_strings[11] = func_L00_005C9F50(0x30E3);
    mp_two_list_option_strings[12] = func_L00_005C9F50(0x30E4);
    mp_two_list_option_strings[13] = func_L00_005C9F50(0x30E5);
    mp_two_list_option_strings[14] = func_L00_005C9F50(0x30E6);
    mp_two_list_option_strings[15] = func_L00_005C9F50(0x30E7);
    mp_two_list_option_strings[16] = func_L00_005C9F50(0x30E8);
    mp_two_list_option_strings[17] = func_L00_005C9F50(0x30E9);
    mp_two_list_option_strings[18] = func_L00_005C9F50(0x30EA);
    mp_two_list_option_strings[19] = func_L00_005C9F50(0x30EB);
    mp_two_list_option_strings[20] = func_L00_005C9F50(0x3523);
    mp_two_list_option_strings[21] = func_L00_005C9F50(0x3524);
}
