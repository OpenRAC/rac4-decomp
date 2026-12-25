/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004BEFB8 (src/levels/39_multiplayer_menu/L39_004BEF58.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

/* OpenSSL's ssl23 get-method by version: SSL2_VERSION, SSL3_VERSION, TLS1_VERSION */

typedef struct S_004BEFB8 {
    s32 version;
    void *f04[4];
    s32 (*ssl_connect)();
    void *f18[13];
    void *(*get_ssl_method)();
    void *f50[3];
} S_004BEFB8;

extern s32 D_00498EB0 __attribute__((section(".data")));
extern S_004BEFB8 D_00466A70;
extern S_004BEFB8 *func_L00_004FB918(void);
extern s32 func_L00_004FAF10();
extern void *D_004FAD58();

/* OpenSSL's SSLv23_client_method */
S_004BEFB8 *func_L00_004FADB8(void) {
    if (D_00498EB0) {
        D_00498EB0 = 0;
        D_00466A70 = *func_L00_004FB918();
        D_00466A70.ssl_connect = func_L00_004FAF10;
        D_00466A70.get_ssl_method = D_004FAD58;
    }
    return &D_00466A70;
}
