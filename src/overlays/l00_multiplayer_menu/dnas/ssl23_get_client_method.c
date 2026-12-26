/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004BEFB8 (src/levels/39_multiplayer_menu/L39_004BEF58.c at fbb91ce4), with this game's names and offsets. */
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

extern s32 ssl23_client_method_uninitialized __attribute__((section(".data")));
extern SslMethod ssl23_client_method_table;
extern SslMethod *ssl23_base_method(void);
extern s32 ssl23_connect();
extern void *D_004FAD58();

/* OpenSSL's SSLv23_client_method */
SslMethod *ssl23_get_client_method(void) {
    if (ssl23_client_method_uninitialized) {
        ssl23_client_method_uninitialized = 0;
        ssl23_client_method_table = *ssl23_base_method();
        ssl23_client_method_table.ssl_connect = ssl23_connect;
        ssl23_client_method_table.get_ssl_method = D_004FAD58;
    }
    return &ssl23_client_method_table;
}
