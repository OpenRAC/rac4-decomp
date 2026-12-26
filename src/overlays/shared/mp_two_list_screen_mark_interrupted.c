#include "common.h"
#include "names/levels.h"

// Raise the +0x277 flag.
void mp_two_list_screen_mark_interrupted(u8 *player) {
    player[0x277] = 1;
}
