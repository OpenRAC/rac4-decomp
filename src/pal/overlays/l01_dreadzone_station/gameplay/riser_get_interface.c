#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

s32 riser_progress_interface = 0;
s32 riser_activation_interface = 0;

/* Interface query: selector 20 gives an 8-byte table and 19 a 12-byte one, storing the size;
   other selectors give 0. From rac3-decomp's func_L01_003A4938. */
s32 *riser_get_interface(s32 a0, s32 selector, s32 *size_out) {
    switch (selector) {
    case 20:
        *size_out = 8;
        return &riser_progress_interface;
    case 19:
        *size_out = 12;
        return &riser_activation_interface;
    }
    return 0;
}
