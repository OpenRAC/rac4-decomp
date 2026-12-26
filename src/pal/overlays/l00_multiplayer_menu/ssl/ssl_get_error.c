/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"
#include "names/pal/levels.h"

extern u64 err_peek_error(void);
extern s32 ssl_get_want_state(PalMenuConnection *connection);
extern PalConnectionRequest *ssl_get_rbio(PalMenuConnection *connection);
extern PalConnectionRequest *ssl_get_wbio(PalMenuConnection *connection);
extern s32 bio_read_flag(PalConnectionRequest *request);
extern s32 bio_write_flag_pal(PalConnectionRequest *request);
extern s32 bio_retry_reason(PalConnectionRequest *request);

/* Turns an I/O return value into an SSL error code from the error queue, the wanted operation
   and the BIO retry flags. */
s32 SSL_get_error(PalMenuConnection *connection, s32 status)
{
    u64 code;
    PalConnectionRequest *request;

    if (status > 0) {
        return 0;
    }
    code = err_peek_error();
    if (code != 0) {
        return (s32)((code >> 24) & 0xFF) != 2 ? 1 : 5;
    }
    if (status < 0 && ssl_get_want_state(connection) == 3) {
        request = ssl_get_rbio(connection);
        if (bio_read_flag(request)) {
            return 2;
        }
        if (bio_write_flag_pal(request)) {
            return 3;
        }
        if (bio_should_io_special(request)) {
            goto status_from_request;
        }
    }
    if (status < 0 && ssl_get_want_state(connection) == 2) {
        request = ssl_get_wbio(connection);
        if (bio_write_flag_pal(request)) {
            return 3;
        }
        if (bio_read_flag(request)) {
            return 2;
        }
        if (bio_should_io_special(request)) {
        status_from_request:
            return bio_retry_reason(request) != 2 ? 5 : 7;
        }
    }
    if (status < 0 && ssl_get_want_state(connection) == 4) {
        return 4;
    }
    if (status == 0) {
        if (connection->type == 2) {
            return 6;
        }
        if ((connection->f2C & 2) && connection->state->f104 == 0) {
            return 6;
        }
    }
    return 5;
}
