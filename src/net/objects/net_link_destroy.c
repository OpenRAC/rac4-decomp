/* cflags: @ee32-040921 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/net.h"

typedef struct {
    u8 pad00[0x54];
    NetTransferQueue first;
    NetTransferQueue second;
} NetTransferPair;

extern s32 dme_heap_free(s32 *);
/* Frees a link and its two queues. Does nothing for NULL. */
void net_link_destroy(s32 link) {
    if (link != 0) {
        dme_ring_destroy(&((NetTransferPair *)link)->first);
        dme_ring_destroy(&((NetTransferPair *)link)->second);
        dme_heap_free(&link);
    }
}
