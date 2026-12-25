/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "net_control_list.h"
#include "names/net.h"

extern s32 D_0016AC20;
extern void cert_destroy(s32);

/* Frees every certificate in both lists. */
void cert_free_all(void) {
    NetControlNode *p;

    while ((p = D_0016AC1C) != 0) {
        cert_list_remove(p);
        cert_destroy((s32)p);
    }
    while ((p = D_0016AC18) != 0) {
        cert_list_remove(p);
        cert_destroy((s32)p);
    }
    D_0016AC20 = 0;
}
