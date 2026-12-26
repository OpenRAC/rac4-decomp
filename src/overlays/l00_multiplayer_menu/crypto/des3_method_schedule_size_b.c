#include "common.h"
#include "names/levels.h"

/* Method that stores 0x180, the size of three DES key schedules, and returns 0. */
s32 des3_method_schedule_size_b(s32 *size_out) {
    *size_out = 0x180;
    return 0;
}
