#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void func_L01_004BDE30(void);
extern void func_L01_004BDE38(void);
void *wandering_character_activation_interface[2] = {(void *)func_L01_004BDE30, (void *)func_L01_004BDE38};

/* For selector 19, stores 12 in the size output and returns a table of two functions that do
   nothing; otherwise returns 0. */
s32 wandering_character_get_interface(s32 unused, s32 selector, u32 *size_out) {
    if (selector == 19) {
        *size_out = 12;
        return (u32)wandering_character_activation_interface;
    }
    return 0;
}
