#include "common.h"
#include "names/resident_data.h"

extern s32 current_level;

void func_0054AAD8(s32);                               /* extern */

/* Calls func_0054AAD8 with the current level number. */
void func_L00_007024D0(void) {
    func_0054AAD8(current_level);
}
