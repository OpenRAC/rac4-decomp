#include "common.h"
#include "names/levels.h"

// Return +0x60 when set, else +0x10 of the object at +0xDC (0 when there is none).

typedef struct Type2 {
    char _p0[0x10];
    s32 f10;
} Type2;

typedef struct Type1 {
    char _p0[0x60];
    s32 f60;
    char _p64[0xDC - 0x64];
    Type2 *fDC;
} Type1;

/* Returns the connection's own cipher list, else its context's, else null. */
s32 ssl_get_ciphers(Type1 *ssl) {
    if (ssl != 0 && ssl->f60 != 0) {
        return ssl->f60;
    }
    if (ssl->fDC == 0) {
        return 0;
    }
    return ssl->fDC->f10;
}
