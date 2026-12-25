#include "common.h"
#include "names/level_00.h"

extern s32 dnas_ssl_enabled[];

/* Selects SSL or plain socket I/O for the next connection and returns 0. */
s32 func_L00_004F5A78(s32 enabled) {
    dnas_ssl_enabled[0] = enabled;
    return 0;
}
