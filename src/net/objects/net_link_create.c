/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    s32 f0[6];
} Queue1;

typedef struct {
    u8 pad0[8];
    s32 key;
    u8 padC[0x40];
    s32 send_ring_size;
    s32 receive_ring_size;
    Queue1 receive_ring;
    Queue1 send_ring;
    u8 pad84[0x2E0 - 0x84];
} NetLink;

extern s32 dme_heap_calloc(void *, u64);
extern s32 dme_ring_init(Queue1 *, s32, void *);
extern void net_link_destroy(NetLink *);

/* Allocates the record of one direction and starts its two buffers, of the sizes first and second. Any failure
 * leaves the loop, which runs only once, and frees what there is. Returns the record or NULL. */
NetLink *net_link_create(s32 key, s32 first, s32 second) {
    NetLink *link = NULL;

    while (1) {
        dme_heap_calloc(&link, sizeof(NetLink));
        if (link == NULL) {
            break;
        }
        link->key = key;
        if (dme_ring_init(&link->send_ring, first, NULL) != 0) {
            break;
        }
        link->send_ring_size = first;
        if (dme_ring_init(&link->receive_ring, second, NULL) != 0) {
            break;
        }
        link->receive_ring_size = second;
        return link;
    }
    net_link_destroy(link);
    return NULL;
}
