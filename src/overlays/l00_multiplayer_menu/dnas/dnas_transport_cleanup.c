/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004B93F8 (src/levels/39_multiplayer_menu/L39_004B9160.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct DnasTrustAnchor {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ void *certificate;
} DnasTrustAnchor;

extern s32 dnas_ssl_enabled;
extern DnasTrustAnchor dnas_trust_anchors[];
extern void *dnas_ssl_ctx;
extern s32 dnas_transport_thread_id;
extern s32 func_00498D80;
extern char dnas_server_host[];
extern void ssl_dispatch_name_free(void *);
extern void SSL_CTX_free(void *);
extern void ssl_library_cleanup(void);
extern void net_contexts_release_forward(s32);
extern void delete_sema(s32);
extern s32 dnas_random_menu(void);

/* Frees the trusted names, SSL context and library state, deletes the worker thread and
   semaphore and overwrites the host name with random bytes. Returns 0. */
s32 dnas_transport_cleanup(void) {
    u32 i;
    u32 j;
    char *host;

    if (dnas_ssl_enabled != 0) {
        for (i = 0; i < 6; i++) {
            if (dnas_trust_anchors[i].certificate != 0) {
                ssl_dispatch_name_free(dnas_trust_anchors[i].certificate);
                dnas_trust_anchors[i].certificate = 0;
            }
        }
        if (dnas_ssl_ctx != 0) {
            SSL_CTX_free(dnas_ssl_ctx);
            dnas_ssl_ctx = 0;
        }
        ssl_library_cleanup();
    }
    net_contexts_release_forward(dnas_transport_thread_id);
    dnas_transport_thread_id = -1;
    delete_sema(func_00498D80);
    func_00498D80 = -1;
    host = dnas_server_host;
    for (j = 0; j < 0x200; j++) {
        host[j] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
    return 0;
}
