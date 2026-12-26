#include "common.h"
#include "names/pal/levels.h"

// Stores 16 in *arg0 and returns 0.
s32 cbc_get_state_size_mp_menu(s32 *arg0) {
    *arg0 = 0x10;
    return 0;
}
