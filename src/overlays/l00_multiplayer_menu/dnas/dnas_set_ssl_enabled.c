#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 dnas_ssl_enabled[];

/* Selects SSL or plain socket I/O for the next connection and returns 0. */
s32 dnas_set_ssl_enabled(s32 enabled) {
    dnas_ssl_enabled[0] = enabled;
    return 0;
}
