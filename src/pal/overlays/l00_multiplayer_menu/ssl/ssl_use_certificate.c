/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
typedef struct Type3 Type3;
typedef struct Type4 Type4;

struct Type2 {
    u8 pad[0xA0];
    Type3 *fA0;
};

struct Type1 {
    u8 pad[0x84];
    Type3 *f84;
    u8 pad88[0x54];
    Type2 *fDC;
};

extern Type3 *ssl_cert_new_pal(void);
extern void ssl_cert_free(Type3 *);
extern void ERR_put_error_pal(s32, s32, s32, const char *, s32);
extern s32 ssl_set_cert(Type3 *, Type4 *);
extern s32 ssl_set_pkey(Type3 *, Type4 *);

/* Installs a certificate on the connection, first giving it its own certificate container if it
   shares the context's. Returns 1 on success. */
s32 ssl_use_certificate(Type1 *ssl, Type4 *x509)
{
    Type3 *current;
    Type3 *replacement;

    if (x509 == NULL) {
        ERR_put_error_pal(0x14, 0xC7, 0x23, NULL, 0);
        return 0;
    }

    current = ssl->f84;
    if (current == NULL || current == ssl->fDC->fA0) {
        replacement = ssl_cert_new_pal();
        if (replacement == NULL) {
            ERR_put_error_pal(0x14, 0xC7, 0x21, NULL, 0);
            return 0;
        }
        if (ssl->f84 != NULL) {
            ssl_cert_free(ssl->f84);
        }
        ssl->f84 = replacement;
        current = replacement;
    }

    return ssl_set_cert(current, x509);
}

/* Installs a private key on the connection, first giving it its own certificate container if it
   shares the context's. Returns 1 on success. */
s32 ssl_use_private_key(Type1 *ssl, Type4 *pkey)
{
    Type3 *current;
    Type3 *replacement;

    if (pkey == NULL) {
        ERR_put_error_pal(0x14, 0xCA, 0x23, NULL, 0);
        return 0;
    }

    current = ssl->f84;
    if (current == NULL || current == ssl->fDC->fA0) {
        replacement = ssl_cert_new_pal();
        if (replacement == NULL) {
            ERR_put_error_pal(0x14, 0xCA, 0x21, NULL, 0);
            return 0;
        }
        if (ssl->f84 != NULL) {
            ssl_cert_free(ssl->f84);
        }
        ssl->f84 = replacement;
        current = replacement;
    }

    return ssl_set_pkey(current, pkey);
}
