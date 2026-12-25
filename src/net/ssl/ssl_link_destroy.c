/* cflags: @ee296 -O2 -G0 */
#include "net_control_list.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x34];
    NetControlNode *f34;
    char _p38[0x3E4];
    void *f41C;
    void *f420;
};

void cert_destroy(s32);
extern s32 D_0016A930;
extern void (*D_0016A938)(void *);

/* Frees a secure link, its buffers and the server certificate. Returns 0. */
s32 ssl_link_destroy(Type1 *link) {
    NetControlNode *node;

    if (link != NULL) {
        node = link->f34;
        if (node != 0) {
            cert_list_remove(node);
            cert_destroy((s32)link->f34);
        }
        D_0016A938(link->f420);
        D_0016A938(link->f41C);
        D_0016A938(link);
        D_0016A930 -= 1;
    }
    return 0;
}
