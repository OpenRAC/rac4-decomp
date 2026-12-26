#include "common.h"
#include "names/levels.h"

s32 SSL_clear();

/* Resets the connection with `SSL_clear` and returns its result. */
s32 ssl_clear_and_restore_method(s32 connection) {
    return SSL_clear(connection, 0);
}
