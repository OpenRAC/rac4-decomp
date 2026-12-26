/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern s32 dme_heap_free(s32*);
extern s32 net_pool_destroy(s32 *arg0);
extern void net_queue_destroy(void *arg0);
extern s32 net_transport_close(void *arg0);
extern s32 net_callbacks[];

// Tears down the object at arg0: its sub-records (0x90 bytes each) and its attached cache.
void net_endpoint_destroy(s32 *arg0) {
    s32 loc;
    s32 *ent;
    s32 *first;
    s32 var_s1 = 0;

    loc = (s32)arg0;
    if (loc != 0) {
        if (*(s32 *)loc != 0) {
            net_transport_close((void *)loc);
        }
        if (net_callbacks[0] != 0) {
            ((void (*)(s32))((s32 *)net_callbacks[0])[0x17])(-1);
            ((void (*)(s32))((s32 *)net_callbacks[0])[0x18])(-1);
        }
        first = *(s32 **)((u8 *)loc + 8);
        if (first != 0) {
            ent = first;
            if (*(u32 *)((u8 *)loc + 0x60) != 0) {
                do {
                    if (ent[0] != 0) {
                        net_queue_destroy((u8 *)ent + 0x14);
                        net_queue_destroy((u8 *)ent + 0x24);
                        dme_heap_free((s32 *)((u8 *)ent + 0x84));
                        if (net_callbacks[0] != 0) {
                            ((void (*)(s32, s32))((s32 *)net_callbacks[0])[0x14])(-1, ent[0x1D]);
                        }
                        libc_memset(ent, 0, 0x90);
                    }
                    var_s1++;
                    ent = (s32 *)((u8 *)ent + 0x90);
                } while (var_s1 < *(u32 *)((u8 *)loc + 0x60));
            }
            dme_heap_free((s32 *)((u8 *)loc + 8));
        }
        if (*(s32 *)((u8 *)loc + 0x44) != 0) {
            net_queue_destroy((u8 *)loc + 0x3C);
        }
        net_queue_destroy((u8 *)loc + 0x2C);
        net_pool_destroy((s32 *)((u8 *)loc + 0x14));
        dme_heap_free(&loc);
    }
}
