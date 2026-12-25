/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"
#include "names/net.h"
typedef struct { u64 v; } __attribute__((packed)) Unal8;
/* Copies the ring 16-byte descriptor at +0x24 (size and buffer bounds) to out for the exchange
   with the other processor. Returns 0. */
s32 net_ring_get_descriptor(void *ring, void *out) {
    u64 a = ((Unal8 *)((u8 *)ring + 0x24))->v;
    u64 b = ((Unal8 *)((u8 *)ring + 0x2C))->v;
    ((Unal8 *)out)->v = a;
    ((Unal8 *)((u8 *)out + 8))->v = b;
    return 0;
}
