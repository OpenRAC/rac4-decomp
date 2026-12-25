/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    s32 f0[6];
} Queue1;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x40];
    s32 f4C;
    s32 f50;
    Queue1 f54;
    Queue1 f6C;
    u8 pad84[0x2E0 - 0x84];
} Type1;

extern s32 dme_heap_calloc(void *, u64);
extern s32 dme_ring_init(Queue1 *, s32, void *);
extern void net_link_destroy(Type1 *);

/* Allocates the record of one direction and starts its two buffers, of the sizes first and second. Any failure
 * leaves the loop, which runs only once, and frees what there is. Returns the record or NULL. */
Type1 *func_01EC4D48(s32 key, s32 first, s32 second) {
    Type1 *link = NULL;

    while (1) {
        dme_heap_calloc(&link, sizeof(Type1));
        if (link == NULL) {
            break;
        }
        link->f8 = key;
        if (dme_ring_init(&link->f6C, first, NULL) != 0) {
            break;
        }
        link->f4C = first;
        if (dme_ring_init(&link->f54, second, NULL) != 0) {
            break;
        }
        link->f50 = second;
        return link;
    }
    net_link_destroy(link);
    return NULL;
}
