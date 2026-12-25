/* cflags: @ee296 -O2 -G0 -fno-gcse */
#include "net_transfer.h"
#include "names/core.h"
#include "names/net.h"

struct NetTransferRing {
    s32 f0;
    s32 f4;
    u8 pad8[0x18];
    u8 *f20;
    s32 f24;
    u8 *f28;
    u8 *f2C;
    s32 *f30;
};

extern void libc_memset(void *, s32, s32);

/* Reserves size payload bytes plus an 8-byte header in the ring, in 64-byte units. Returns the
   one or two writable spans and their sizes (two when the space wraps), or -1 when the ring is
   too full. */
s32 net_ring_reserve(NetTransferRing *ring, s32 size, u8 **first, s32 *first_size, u8 **second, s32 *second_size) {
    s32 *header;
    u32 blocks;
    u32 bytes_needed;
    u8 *base;
    u8 *read_ptr;
    u8 *write_ptr;
    u32 front;
    u32 back;
    u32 len;
    u32 rest;

    blocks = (u32)(size + 8) / 64 + (((size + 8) & 0x3F) != 0);
    bytes_needed = blocks << 6;
    base = ring->f28;
    read_ptr = base + *ring->f30;
    write_ptr = ring->f20;
    if (read_ptr < write_ptr) {
        front = read_ptr - base;
        back = ring->f2C - write_ptr;
    } else if (write_ptr < read_ptr) {
        back = read_ptr - write_ptr;
        front = 0;
    } else {
        front = read_ptr - base;
        back = ring->f2C - read_ptr;
    }
    if (front != 0) {
        front -= 0x40;
    } else {
        back -= 0x40;
    }
    if (back + front < bytes_needed) {
        return -1;
    }
    header = (s32 *)ring->f20;
    libc_memset(header, 0, 8);
    header[0] = size;
    header[1] = blocks;
    *first = (u8 *)(header + 2);
    *second = NULL;
    len = bytes_needed < back ? bytes_needed : back;
    ring->f20 += len;
    *first_size = len - 8;
    *second_size = 0;
    if (ring->f20 >= ring->f2C) {
        rest = bytes_needed < back ? 0 : bytes_needed - back;
        ring->f20 = ring->f28;
        *second_size = rest;
        if (rest != 0) {
            *second = ring->f28;
            ring->f20 += rest;
        }
    }
    ring->f4++;
    return 0;
}
