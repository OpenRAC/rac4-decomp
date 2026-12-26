#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void func_L01_004BCD18(void);
extern void func_L01_004BCD20(void);
void *talking_character_activation_interface[2] = {(void *)func_L01_004BCD18, (void *)func_L01_004BCD20};

/* For selector 19, stores 12 to the output and returns the two-function table `talking_character_activation_interface`; else
   returns 0. */
s32 talking_character_get_interface(s32 unused, s32 selector, u32 *out_value) {
    if (selector == 19) {
        *out_value = 12;
        return (u32)talking_character_activation_interface;
    }
    return 0;
}
