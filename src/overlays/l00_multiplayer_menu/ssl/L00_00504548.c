/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
typedef struct Type3 Type3;
typedef struct Type4 Type4;
typedef struct Type5 Type5;
typedef struct Type6 Type6;
typedef struct Type7 Type7;

struct Type7 {
    s32 f00;
    s32 f04;
};

struct Type3 {
    u8 pad[4];
    Type7 *f04;
};

struct Type5 {
    u8 pad[0x16C];
    s32 f16C;
};

struct Type2 {
    u8 pad[0xDC];
    s32 (*fDC)(Type1 *, Type4 **, Type4 **);
};

struct Type1 {
    s32 f00;
    u8 pad04[0x14];
    s32 f18;
    u8 pad1C[0x14];
    s32 f30;
    u8 pad34[0xC];
    s32 f40;
    s32 f44;
    u8 pad48[0xC];
    Type5 *f54;
    u8 pad58[0x2C];
    Type3 *f84;
    u8 pad88[0x54];
    Type2 *fDC;
};

extern s32 ssl_use_certificate(Type1 *, Type4 *);
extern s32 ssl_use_private_key(Type1 *, Type4 *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void ssl_dispatch_cert_free(void *);
extern void ssl_dispatch_key_free(void *);
extern s32 ssl3_send_alert(Type1 *, s32, s32);
extern unsigned long ssl3_output_cert_chain(Type1 *, void *);
extern s32 func_L00_00505F80(Type1 *, s32);

// Advances connection states 0x1170..0x1173 and installs the two objects the packet-context callback returns.
s32 func_L00_00504548(Type1 *arg0)
{
    Type4 *first = NULL;
    Type4 *second = NULL;
    s32 state = arg0->f30;
    s32 result;
    Type3 *res;

    if (state == 0x1170) {
        res = arg0->f84;
        if (res == NULL || res->f04->f00 == 0 || res->f04->f04 == 0) {
            arg0->f30 = 0x1171;
            state = 0x1171;
        } else {
            arg0->f30 = 0x1172;
            state = 0x1172;
        }
    }

    if (state == 0x1171) {
        result = 0;
        if (arg0->fDC->fDC != NULL) {
            result = arg0->fDC->fDC(arg0, &first, &second);
        }
        if (result < 0) {
            arg0->f18 = 4;
            return -1;
        }
        arg0->f18 = 1;
        if (result == 1 && second != NULL && first != NULL) {
            arg0->f30 = state;
            if (!ssl_use_certificate(arg0, first) || !ssl_use_private_key(arg0, second)) {
                result = 0;
            }
        } else if (result == 1) {
            result = 0;
            ERR_put_error(0x14, 0x98, 0x6A, 0, 0);
        }
        if (first != NULL) {
            ssl_dispatch_cert_free(first);
        }
        if (second != NULL) {
            ssl_dispatch_key_free(second);
        }
        if (result == 0) {
            if (arg0->f00 == 0x300) {
                arg0->f54->f16C = 0;
                ssl3_send_alert(arg0, 1, 0x29);
                return 1;
            }
            arg0->f54->f16C = 2;
        }
        arg0->f30 = 0x1172;
        state = 0x1172;
    }

    if (state == 0x1172) {
        arg0->f30 = 0x1173;
        arg0->f40 = ssl3_output_cert_chain(arg0, arg0->f54->f16C == 2 ? NULL : (void *)arg0->f84->f04->f00);
        arg0->f44 = 0;
    }

    return func_L00_00505F80(arg0, 0x16);
}
