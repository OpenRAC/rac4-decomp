/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* OpenRAC/rac3-decomp references: func_L39_004DC670, func_L39_004DC790, func_L39_004DC838, func_L39_004DC8E0, func_L39_004DC938. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[4];
    s32 option10;
    s32 option1;
    s32 option6;
} PalTransportOptions;

typedef struct {
    u8 bytes[8];
} PalTransportPair;

typedef struct {
    PalTransportOptions *options;
    u8 pad04[0x7C];
    s32 option5;
    u8 pad84[4];
    PalTransportPair pair;
} PalTransportState;

typedef struct PalTransport {
    u8 pad00[0x1C];
    PalTransportState *state;
} PalTransport;

extern s32 func_L00_005184C8(PalTransport *transport);

s32 crypto_create_des_ede3(PalTransport *transport)
{
    s32 status = func_L00_005184C8(transport);

    if (status == 0) {
        transport->state->options->option1 = 0x18;
        transport->state->option5 = 0x18;
        transport->state->options->option6 = 8;
    }
    return status;
}

s32 crypto_get_cipher_attribute(const PalTransport *transport, s32 option, void *output)
{
    s32 status = 0;

    if (option == 1) {
        *(s32 *)output = transport->state->options->option1;
    } else if (option == 5) {
        *(s32 *)output = transport->state->option5;
    } else if (option == 6) {
        *(s32 *)output = transport->state->options->option6;
    } else if (option == 10) {
        *(s32 *)output = transport->state->options->option10;
    } else if (option == 8) {
        *(PalTransportPair *)output = transport->state->pair;
    } else {
        status = 0x2722;
    }
    return status;
}

/* Creates the cipher context with an 8-byte key and IV and returns the setup status. */
s32 crypto_create_des(PalTransport *transport)
{
    s32 status = func_L00_005184C8(transport);

    if (status == 0) {
        transport->state->options->option1 = 8;
        transport->state->option5 = 8;
        transport->state->options->option6 = 8;
    }
    return status;
}


s32 crypto_set_cipher_attribute(PalTransport *transport, s32 option, const void *input)
{
    s32 status = 0;

    if (option == 1) {
        transport->state->options->option1 = *(const s32 *)input;
    } else if (option == 5) {
        transport->state->option5 = *(const s32 *)input;
    } else if (option == 6) {
        transport->state->options->option6 = *(const s32 *)input;
    } else if (option == 10) {
        transport->state->options->option10 = *(const s32 *)input;
    } else if (option == 8) {
        transport->state->pair = *(const PalTransportPair *)input;
    } else {
        status = 0x2722;
    }
    return status;
}

typedef struct {
    u8 pad00[0x20];
    void *(*create)(void);
} PalTransportFactoryMethods;

typedef struct {
    u8 pad00[4];
    const PalTransportFactoryMethods *methods;
    u8 pad08[0x14];
    void **state;
} PalTransportFactory;

extern void *func_L00_0051AE10(void);
extern void func_L00_0051AEE0(u8 *state);

/* Replaces the operation's HMAC context and selects its digest method. Returns 0, 0x2715 if
   allocation fails or 0x2711 without a method. */
s32 crypto_create_digest(PalTransportFactory *factory)
{
    s32 status;
    void *result;

    if (factory->state != NULL) {
        func_L00_0051AEE0((u8 *)factory->state);
        factory->state = NULL;
    }
    factory->state = func_L00_0051AE10();
    if (factory->state == NULL) {
        status = 0x2715;
    } else {
        result = factory->methods->create();
        *factory->state = result;
        status = 0x2711;
        if (result != NULL) {
            status = 0;
        }
    }
    return status;
}
