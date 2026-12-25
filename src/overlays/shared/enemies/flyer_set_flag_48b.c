#include "common.h"
#include "names/levels.h"

// Raise the +0x48B flag of the linked +0xAC object.
void flyer_set_flag_48b(u8 *moby) {
    *(u8 *)(*(u8 **)(moby + 0xAC) + 0x48B) = 1;
}
