#include "common.h"
#include "names/levels.h"

s32 SSL_clear();

/* Resets the connection with `SSL_clear` and returns its result. */
s32 func_L00_004FF488(s32 connection) {
    return SSL_clear(connection, 0);
}
