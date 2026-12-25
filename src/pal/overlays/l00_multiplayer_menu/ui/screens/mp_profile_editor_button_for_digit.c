/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
#include "common.h"
#include "names/pal/levels.h"

/* Returns the pad button bit for a code digit: 0 to 3 give 0x1000, 4 to 7 give 0x4000, 8 to 11
   give 0x8000 and anything else 0x2000. */
s32 mp_profile_editor_button_for_digit(void *object, u32 digit) {
    if (digit < 4) {
        return 0x1000;
    }
    if (digit - 4 < 4) {
        return 0x4000;
    }
    return (digit - 8 >= 4) ? 0x2000 : 0x8000;
}
