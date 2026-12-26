#include "common.h"
#include "names/levels.h"

// With bit 1 of +0x2C set, set +0x18 and return 0; else call method +0x18 of the table at +0x8.

typedef struct Type1 Type1;

typedef struct Type2 {
    char _p0[0x18];
    s32 (*read)(Type1 *arg0, void *buffer, s32 length);
} Type2;

struct Type1 {
    char _p0[0x8];
    Type2 *method;
    char _pC[0x18 - 0xC];
    s32 rwstate;
    char _p1C[0x2C - 0x1C];
    s32 shutdown;
};

/* Reads through the method's read slot. After a close_notify has been received (shutdown bit 1)
   it sets rwstate to nothing and returns 0. */
s32 ssl_read(Type1 *ssl, void *buffer, s32 length) {
    if ((ssl->shutdown & 2) == 0) {
        return ssl->method->read(ssl, buffer, length);
    }
    ssl->rwstate = 1;
    return 0;
}
