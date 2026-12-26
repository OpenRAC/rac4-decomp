/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/net.h"

typedef struct { u64 f0; u64 f8; } __attribute__((packed)) RingDescriptor;
typedef struct { u8 f0[0x34]; u64 remote_descriptor_first; u64 remote_descriptor_second; } __attribute__((packed)) NetTransferRing;
/* Copies sixteen bytes into the destination at offset 0x34. */
s32 net_ring_set_remote_descriptor(NetTransferRing *dst, const RingDescriptor *src) {
    u64 first = src->f0;
    u64 second = src->f8;
    dst->remote_descriptor_first = first;
    dst->remote_descriptor_second = second;
    return 0;
}
