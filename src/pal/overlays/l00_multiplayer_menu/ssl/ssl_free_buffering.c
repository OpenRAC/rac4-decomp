/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern PalConnectionRequest *bio_pop(PalConnectionRequest *request);
extern s32 bio_free(PalConnectionRequest *request);
extern s32 ssl_algorithm_flags[];

extern void *bio_get_buffer_method(void);
extern PalConnectionRequest *bio_new(void *table);
extern s32 func_L00_00517148(PalConnectionRequest *request, s32 command, s32 option, void *value);
extern s32 bio_int_ctrl(PalConnectionRequest *request, s32 command, s32 option, s32 value);
extern PalConnectionRequest *bio_push_pal(PalConnectionRequest *request, PalConnectionRequest *head);
extern void ERR_put_error_pal(s32, s32, s32, const char *, s32);

/* Creates or reuses the connection's write buffer BIO, resets it and sizes it, then pushes it in
   front of the write BIO or pops it off. Returns 1, or 0 on failure. */
s32 ssl_init_buffering(PalMenuConnection *connection, s32 attach)
{
    PalConnectionRequest *request;

    if (connection->f14 == NULL) {
        request = bio_new(bio_get_buffer_method());
        if (request == NULL) {
            return 0;
        }
        connection->f14 = request;
    } else {
        request = connection->f14;
        if (request == connection->f10) {
            connection->f10 = bio_pop(request);
        }
    }

    func_L00_00517148(request, 1, 0, NULL);
    if (bio_int_ctrl(request, 0x75, 0x800, 1) == 0 &&
        bio_int_ctrl(request, 0x75, 1, 0) == 0) {
        ERR_put_error_pal(0x14, 0xB8, 0x807, NULL, 0);
        return 0;
    }

    if (attach != 0) {
        if (connection->f10 != request) {
            connection->f10 = bio_push_pal(request, connection->f10);
        }
    } else if (connection->f10 == request) {
        connection->f10 = bio_pop(request);
    }
    return 1;
}

/* Pops the write buffer BIO off the connection, if there is one, and frees it. */
void ssl_free_buffering(PalMenuConnection *connection)
{
    PalConnectionRequest *request = connection->f14;
    if (request != NULL) {
        if (request == connection->f10) {
            PalConnectionRequest *next = bio_pop(request);
            if (next != NULL) {
                connection->f10 = next;
            }
        }
        bio_free(connection->f14);
        connection->f14 = NULL;
    }
}

/* Returns the connection's handshake state. */
s32 SSL_state(PalMenuConnection *ssl)
{
    return ssl->f30;
}

/* Returns 1. */
s32 ammo_pad_is_usable(PalMenuConnection *connection)
{
    return 1;
}

/* Adds the given bits to the enabled algorithm flags and returns 1. */
s32 ssl_enable_algorithms(s64 flags)
{
    ssl_algorithm_flags[0] |= (s32)flags;
    return 1;
}

/* Marks the connection state and reports success. */
s32 ssl2_shutdown(PalMenuConnection *connection)
{
    connection->f2C = 3;
    return 1;
}

extern s32 SSL_clear(PalMenuConnection *connection, s32 arg1);

s32 SSL_accept(PalMenuConnection *connection)
{
    if (!(SSL_state(connection) & 0x3000) ||
        (SSL_state(connection) & 0x4000)) {
        SSL_clear(connection, 0);
    }
    return connection->methods->f10(connection);
}

/* Writes through the method's write slot. After a close_notify has been sent it reports an error
   and returns -1. */
s32 SSL_write(PalMenuConnection *connection, void *buffer, s32 length)
{
    if (connection->f2C & 1) {
        connection->f18 = 1;
        ERR_put_error_pal(0x14, 0xD1, 0xCF, NULL, 0);
        return -1;
    }
    return connection->methods->f20(connection, buffer, length);
}

extern void bio_free_all(PalConnectionRequest *request);

/* Sets the connection's read and write BIOs, popping the buffering BIO off and freeing the old
   BIOs that are no longer used. */
void SSL_set_bio(PalMenuConnection *connection, PalConnectionRequest *first, PalConnectionRequest *second)
{
    PalConnectionRequest *head;
    if (connection->f14 != NULL && connection->f10 == connection->f14) {
        PalConnectionRequest *previous = connection->f10;
        connection->f10 = previous->next;
        previous->next = NULL;
    }
    head = connection->f0C;
    if (head != NULL && head != first) {
        bio_free_all(head);
    }
    head = connection->f10;
    if (head != NULL && head != second && connection->f0C != head) {
        bio_free_all(head);
    }
    connection->f0C = first;
    connection->f10 = second;
}
