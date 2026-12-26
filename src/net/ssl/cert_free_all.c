/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "net_control_list.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 ssl_builtin_certificate;
extern void cert_destroy(s32);

/* Frees every certificate in both lists. */
void cert_free_all(void) {
    NetControlNode *p;

    while ((p = cert_untrusted_list) != 0) {
        cert_list_remove(p);
        cert_destroy((s32)p);
    }
    while ((p = cert_trusted_list) != 0) {
        cert_list_remove(p);
        cert_destroy((s32)p);
    }
    ssl_builtin_certificate = 0;
}
