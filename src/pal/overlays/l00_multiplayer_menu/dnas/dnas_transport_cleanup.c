/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004B93F8. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct S {
      u8 pad0[0x10];
      void *f10;
} S;

extern s32 D_L00_00498D88;
extern S D_L00_00498CF8[];
extern void *dnas_ssl_ctx;
extern s32 dnas_transport_thread_id;
extern s32 dnas_resolver_semaphore;
extern char dnas_server_host[];
extern void ssl_dispatch_name_free(void *);
extern void SSL_CTX_free_ntsc(void *);
extern void ssl_library_cleanup(void);
extern void net_contexts_release_forward(s32);
extern void delete_sema(s32);
extern s32 dnas_random_menu_ntsc(void);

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
            SSL_CTX_free_ntsc(dnas_ssl_ctx);
            dnas_ssl_ctx = 0;
        }
        ssl_library_cleanup();
    }
    net_contexts_release_forward(dnas_transport_thread_id);
    dnas_transport_thread_id = -1;
    delete_sema(dnas_resolver_semaphore);
    dnas_resolver_semaphore = -1;
    host = dnas_server_host;
    for (j = 0; j < 0x200; j++) {
        host[j] = (u32)((f32)dnas_random_menu_ntsc() / 2147483520.0f * 256.0f);
    }
    return 0;
}
