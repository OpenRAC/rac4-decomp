/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 *libc_errno_ptr(void);
extern s32 SSL_state(PalMenuConnection *connection);
extern void ssl_undefined_function(PalMenuConnection *connection);
extern void ERR_put_error(s32 group, s32 code, s32 reason, const char *file, s32 line);
extern s32 ssl_read(PalMenuConnection *connection, void *buffer, s32 count);

static inline s32 transferStream(PalMenuConnection *connection, void *buffer, s32 count, s32 writing)
{
    s32 result;
    s32 errorCode = writing ? 0x79 : 0x78;
    s32 (*probe)(PalMenuConnection *);

    *libc_errno_ptr() = 0;
    if ((SSL_state(connection) & 0x3000) == 0) {
        goto blocked;
    }
    if (connection->f1C != 0) {
        goto blocked;
    }
    probe = connection->f20;
    if (probe == NULL) {
        ERR_put_error(0x14, errorCode, 0x44D, NULL, 0);
        return -1;
    }
    result = probe(connection);
    if (result < 0) {
        return result;
    }
    if (result == 0) {
        ERR_put_error(0x14, errorCode, 0xE5, NULL, 0);
        return -1;
    }
    return ssl_read(connection, buffer, count);
blocked:
    ssl_undefined_function(connection);
    return -1;
}

/* Runs the handshake when needed and reads from the connection into `buffer`. Returns the byte
   count or -1 on a state or handshake error. */
s32 ssl23_read(PalMenuConnection *connection, void *buffer, s32 count)
{
    return transferStream(connection, buffer, count, 0);
}
