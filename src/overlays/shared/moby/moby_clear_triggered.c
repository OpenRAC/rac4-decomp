#include "common.h"
#include "names/levels.h"

/* Clears the triggered bit (4) of the flags at +0xBE. */
void moby_clear_triggered(u8 *moby) {
    moby[0xBE] &= ~4;
}
