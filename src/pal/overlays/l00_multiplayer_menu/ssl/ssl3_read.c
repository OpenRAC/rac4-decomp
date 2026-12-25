/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"
#include "pal/menu_packet.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern s32 *func_0011A1A0(void);
extern s32 ssl3_read_bytes(PalMenuConnection *connection, s32 command, void *buffer, s32 count);
extern s64 err_get_error(void);
extern s32 ssl3_check_renegotiation(PalMenuConnection *connection);

/* Reads up to the given number of bytes of application data, retrying once if a handshake
   interrupted the read. Returns the byte count or the I/O result. */
s32 ssl3_read(PalMenuConnection *ssl, void *buffer, s32 len)
{
    s32 result;

    *func_0011A1A0() = 0;
    if (ssl->state->f114 != 0) {
        ssl3_check_renegotiation(ssl);
    }
    ssl->state->f120 = 1;
    result = ssl3_read_bytes(ssl, 0x17, buffer, len);
    if (result == -1 && ssl->state->f120 == 0) {
        err_get_error();
        ssl->state->f120 = 0;
        ssl->f1C++;
        result = ssl3_read_bytes(ssl, 0x17, buffer, len);
        ssl->f1C--;
    } else {
        ssl->state->f120 = 0;
    }
    return result;
}

/* Starts a requested renegotiation once no data is buffered and no handshake is running, setting
   the state to 0x3004. Returns 1 if it did. */
s32 ssl3_check_renegotiation(PalMenuConnection *connection)
{
    PalMenuConnectionState *state = connection->state;
    s32 result = 0;
    if (state->f114 && state->f8C == NULL && state->fA4 == NULL &&
        (SSL_state(connection) & 0x3000) == 0) {
        connection->f30 = 0x3004;
        result = 1;
        connection->state->f114 = 0;
        connection->state->f11C++;
        connection->state->f118++;
    }
    return result;
}

extern void dh_free(void *object);
extern void func_L00_00508810(MenuEntryArray *array, MenuEntryRelease release);
extern void ssl_dispatch_name_free(void *object);

/* Releases what the SSLv3 handshake allocated: the key block, the temporary DH parameters and
   the list of certificate authority names. */
void func_L00_004FEA78(PalMenuConnection *ssl)
{
    func_L00_00528288(ssl);
    if (ssl->state->f160 != NULL) {
        dh_free(ssl->state->f160);
        ssl->state->f160 = NULL;
    }
    if (ssl->state->f17C != NULL) {
        func_L00_00508810(ssl->state->f17C, ssl_dispatch_name_free);
        ssl->state->f17C = NULL;
    }
}

struct MenuResources {
    u8 pad00[0x20];
    void *f20;
    void *f24;
    void *f28;
    void *f2C;
    void *f30;
    u8 pad34[0x0C];
    void *entries[10];
    MenuEntryArray *f68;
    s32 f6C;
};

extern s32 func_L00_004FAFF0(s32 *handle, s32 value, s32 group, const char *file, s32 line);
extern void rsa_free(void *resource);
extern void func_L00_004F7EA0(void *resource);
extern void func_L00_004F8720(void *resource);
extern const char D_L00_004AC9C0[];

/* Drops a reference to the certificate container; when none is left, frees its temporary keys,
   its five certificate and key pairs, its extra chain and the container. */
void ssl_cert_free(MenuResources *obj)
{
    void **first;
    void **second;
    s32 index;

    if (func_L00_004FAFF0(&obj->f6C, -1, 0xD, D_L00_004AC9C0, 0x4F) > 0) {
        return;
    }
    if (obj->f20 != NULL) {
        rsa_free(obj->f20);
    }
    if (obj->f24 != NULL) {
        rsa_free(obj->f24);
    }
    if (obj->f28 != NULL) {
        rsa_free(obj->f28);
    }
    if (obj->f2C != NULL) {
        dh_free(obj->f2C);
    }
    if (obj->f30 != NULL) {
        dh_free(obj->f30);
    }

    second = &obj->entries[1];
    first = &obj->entries[0];
    for (index = 4; index >= 0; index--) {
        if (*first != NULL) {
            func_L00_004F7EA0(*first);
        }
        if (*second != NULL) {
            func_L00_004F8720(*second);
        }
        second += 2;
        first += 2;
    }

    if (obj->f68 != NULL) {
        func_L00_00508810(obj->f68, func_L00_004F7EA0);
    }
    crypto_free(obj);
}

extern void func_L00_004F89C8(s32 group, s32 code, s32 reason, const char *file, s32 line);
extern s32 func_L00_004FF9A8(PalMenuConnection *connection, s32 mode);
extern void *func_L00_00508260(void);
extern void *libc_memset(void *dest, s32 value, u32 size);
extern void *func_L00_0051AC40(void);
extern void func_L00_0051ACB8(void *object);
extern const char D_L00_004AC9D8[];

/* Creates a connection from a context: copies its settings, takes references, allocates the
   initial buffer and runs the method's constructor. Returns the connection, or null after
   reporting an error. */
PalMenuConnection *ssl_connection_new(PalMenuPacketContext *ctx)
{
    PalMenuPacketRegistry *registry = func_L00_00508260();
    MenuEntryArray *entries = registry->f0;
    PalMenuConnection *connection;

    if (ctx == NULL) {
        func_L00_004F89C8(0x14, 0xBA, 0xC3, NULL, 0);
        return NULL;
    }
    if (ctx->methods == NULL) {
        func_L00_004F89C8(0x14, 0xBA, 0xE4, NULL, 0);
        return NULL;
    }
    connection = func_L00_004FB1D8(sizeof(*connection));
    if (connection == NULL) {
        goto allocation_failed;
    }

    libc_memset(connection, 0, sizeof(*connection));
    if (ctx->fA0 != NULL) {
        func_L00_004FAFF0(&ctx->fA0->f6C, 1, 0xD, D_L00_004AC9D8, 0x121);
        connection->f84 = ctx->fA0;
    } else {
        connection->f84 = NULL;
    }
    connection->f8C = ctx->fB4;
    connection->f90 = ctx->fB8;
    connection->fB4 = ctx->fAC;
    connection->fB8 = ctx->fA8;
    connection->fBC = ctx->fB0;
    func_L00_004FAFF0(&ctx->f78, 1, 0xC, D_L00_004AC9D8, 0x12C);
    connection->fDC = ctx;
    connection->fE8 = 0;
    connection->methods = ctx->methods;
    if ((connection->f128 = func_L00_0051AC40()) == NULL) {
        goto clean_connection;
    }
    if (connection->methods->f04(connection) != 0) {
        goto initialized;
    }

clean_connection:
    if (connection->f128 != NULL) {
        func_L00_0051ACB8(connection->f128);
    }
    func_L00_005009A8(ctx);
    crypto_free(connection);
    goto allocation_failed;

initialized:
    connection->fFC = 1;
    connection->f24 = ctx->methods->f10 != ssl_undefined_function;
    connection->f100 = ctx->f08;
    connection->f114 = connection->fDC->f118;
    connection->f110 = connection->fDC->f114;
    connection->f88 = 0;
    func_L00_004FF9A8(connection, 1);
    crypto_new_ex_data(entries, connection, &connection->fF0);
    return connection;

allocation_failed:
    func_L00_004F89C8(0x14, 0xBA, 0x21, NULL, 0);
    return NULL;
}

extern s32 ssl_clear_bad_session(PalMenuConnection *connection);
extern void func_L00_00507E38(PalMenuSession *session);
extern void func_L00_00517468(void *object);
extern void ssl_clear_cipher_contexts(PalMenuConnection *connection);
extern s32 ssl_switch_method(PalMenuConnection *connection, PalMenuConnectionMethods *methods);
extern s32 func_L00_004FFF60(PalMenuConnection *connection);

/* Initialize the connection and restart the appropriate request path. */
s32 func_L00_004FF9A8(PalMenuConnection *connection, s32 mode)
{
    s32 state;
    s32 type;

    if (connection->methods == NULL) {
        func_L00_004F89C8(0x14, 0xA5, 0xBC, NULL, 0);
        return 0;
    }
    if (ssl_clear_bad_session(connection) != 0) {
        func_L00_00507E38(connection->fB0);
        connection->fB0 = NULL;
    }
    state = connection->f24 ? 0x6000 : 0x5000;
    connection->fD4 = 0;
    connection->f30 = state;
    connection->f5C = 0;
    connection->f2C = 0;
    connection->f04 = 0;
    type = connection->methods->type;
    connection->f18 = 1;
    connection->type = type;
    connection->f10C = type;
    connection->f38 = 0xF0;
    connection->f58 = connection->fDC->fA4;
    if (connection->pendingBuffer != NULL) {
        func_L00_00517468(connection->pendingBuffer);
        connection->pendingBuffer = NULL;
    }
    ssl_clear_cipher_contexts(connection);
    connection->f108 = 0;
    if (mode == 0 && (connection->fB0 == NULL || connection->f20 == func_L00_004FFF60)) {
        if (!ssl_switch_method(connection, connection->fDC->methods)) {
            return 0;
        }
    } else {
        connection->methods->f08(connection);
    }
    return 1;
}
