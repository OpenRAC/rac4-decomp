/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* OpenSSL's ssl23 get-method by version: SSL2_VERSION, SSL3_VERSION, TLS1_VERSION */

typedef struct SslMethod {
    s32 version;
    void *f04[4];
    s32 (*ssl_connect)();
    void *f18[13];
    void *(*get_ssl_method)();
    void *f50[3];
} SslMethod;

extern s32 tlsv1_client_method_uninitialized __attribute__((section(".data")));
extern SslMethod tlsv1_client_method_data;
extern SslMethod *func_L00_00508518(void);
extern s32 ssl3_connect();
extern void *D_00508388();

/* Returns the TLS 1.0 client method: the SSL 3 base method with its own connect and method
   lookup functions, copied on the first call. */
SslMethod *tlsv1_client_method(void) {
    if (tlsv1_client_method_uninitialized) {
        tlsv1_client_method_uninitialized = 0;
        tlsv1_client_method_data = *func_L00_00508518();
        tlsv1_client_method_data.ssl_connect = ssl3_connect;
        tlsv1_client_method_data.get_ssl_method = D_00508388;
    }
    return &tlsv1_client_method_data;
}
