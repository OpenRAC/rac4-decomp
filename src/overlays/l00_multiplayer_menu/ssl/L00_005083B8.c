/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* OpenSSL's ssl23 get-method by version: SSL2_VERSION, SSL3_VERSION, TLS1_VERSION */

typedef struct S_00466C40 {
    s32 version;
    void *f04[4];
    s32 (*ssl_connect)();
    void *f18[13];
    void *(*get_ssl_method)();
    void *f50[3];
} S_00466C40;

extern s32 D_00499D6C __attribute__((section(".data")));
extern S_00466C40 D_00466C40;
extern S_00466C40 *func_L00_00508518(void);
extern s32 ssl3_connect();
extern void *D_00508388();

/* OpenSSL's SSLv23_client_method */
S_00466C40 *func_L00_005083B8(void) {
    if (D_00499D6C) {
        D_00499D6C = 0;
        D_00466C40 = *func_L00_00508518();
        D_00466C40.ssl_connect = ssl3_connect;
        D_00466C40.get_ssl_method = D_00508388;
    }
    return &D_00466C40;
}
