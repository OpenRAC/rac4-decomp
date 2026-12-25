#include "common.h"
#include "names/net.h"

/* Consumes a class zero record 20 without doing anything: returns its length, 12. */
s32 dme_skip_control_20(void) {
    return 12;
}
