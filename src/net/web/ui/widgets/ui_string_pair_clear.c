#include "common.h"
#include "names/net.h"

/* Clears a key and value pair of strings. */
void ui_string_pair_clear(s32 *pair) {
    pair[0] = 0;
    pair[1] = 0;
}
