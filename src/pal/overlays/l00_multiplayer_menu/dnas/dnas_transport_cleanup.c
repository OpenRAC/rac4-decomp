/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004B93F8. */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct S {
      u8 pad0[0x10];
      void *f10;
} S;

extern s32 D_L00_00498D88;
extern S D_L00_00498CF8[];
extern void *dnas_ssl_ctx;
extern s32 D_L00_00498D7C;
extern s32 D_L00_00498D80;
extern char dnas_server_host[];
extern void ssl_dispatch_name_free(void *);
extern void SSL_CTX_free(void *);
extern void ssl_library_cleanup(void);
extern void func_L00_005667C8(s32);
extern void func_00126BB0(s32);
extern s32 dnas_random_menu(void);

/* Frees the trusted names, SSL context and library state, deletes the worker thread and
   semaphore and overwrites the host name with random bytes. Returns 0. */
s32 dnas_transport_cleanup(void) {
    u32 i;
    u32 j;
    char *host;

    if (D_L00_00498D88 != 0) {
        for (i = 0; i < 6; i++) {
            if (D_L00_00498CF8[i].f10 != 0) {
                ssl_dispatch_name_free(D_L00_00498CF8[i].f10);
                D_L00_00498CF8[i].f10 = 0;
            }
        }
        if (dnas_ssl_ctx != 0) {
            SSL_CTX_free(dnas_ssl_ctx);
            dnas_ssl_ctx = 0;
        }
        ssl_library_cleanup();
    }
    func_L00_005667C8(D_L00_00498D7C);
    D_L00_00498D7C = -1;
    func_00126BB0(D_L00_00498D80);
    D_L00_00498D80 = -1;
    host = dnas_server_host;
    for (j = 0; j < 0x200; j++) {
        host[j] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
    return 0;
}
