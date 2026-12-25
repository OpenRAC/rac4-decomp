/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C8C10). */
typedef struct Ssl3State {
    char pad[0x8C];
    s32 left;
    s32 offset;
    u8 *buf;
    s32 len;
} Ssl3State;
typedef struct Ssl {
    char pad0[0xC];
    void *rbio;
    char pad10[8];
    s32 rwstate;
    char pad1C[0x2C];
    u8 *packet;
    u32 packet_length;
    char pad50[4];
    Ssl3State *s3;
    s32 read_ahead;
} Ssl;
extern void *libc_memcpy(void *, const void *, unsigned int);
extern s32 *func_0011A1A0(void);
extern s32 func_L00_00516990(void *, u8 *, s32);

/* Makes n bytes available as the current packet, reading from the read BIO into the SSL 3 buffer
   as needed. With extend set it appends to the packet; returns n, or the failing read result. */
s32 ssl3_read_n(Ssl *ssl, s32 n, s32 max_read, s32 extend) {
    s32 read_result, packet_offset, buffered;

    if (ssl->s3->left >= n) {
        if (extend) {
            ssl->packet_length += n;
        } else {
            ssl->packet = &ssl->s3->buf[ssl->s3->offset];
            ssl->packet_length = n;
        }
        ssl->s3->left -= n;
        ssl->s3->offset += n;
        return n;
    }

    if (!ssl->read_ahead) max_read = n;
    if (max_read > ssl->s3->len) max_read = ssl->s3->len;

    packet_offset = 0;
    if (ssl->s3->left != 0 || (ssl->packet_length != 0 && extend)) {
        buffered = ssl->s3->left;
        if (extend) {
            packet_offset = ssl->packet_length;
            if (ssl->packet != ssl->s3->buf)
                libc_memcpy(ssl->s3->buf, ssl->packet, buffered + packet_offset);
        } else if (ssl->s3->offset != 0) {
            libc_memcpy(ssl->s3->buf, &ssl->s3->buf[ssl->s3->offset], buffered);
            ssl->s3->offset = 0;
        }
        ssl->s3->left = 0;
    } else {
        buffered = 0;
    }

    ssl->packet = ssl->s3->buf;

    while (buffered < n) {
        *func_0011A1A0() = 0;
        if (ssl->rbio != 0) {
            ssl->rwstate = 3;
            read_result = func_L00_00516990(ssl->rbio, &ssl->s3->buf[packet_offset + buffered], max_read - buffered);
        } else {
            ERR_put_error(0x14, 0x96, 0xD3, 0, 0);
            read_result = -1;
        }
        if (read_result <= 0) {
            ssl->s3->left += buffered;
            return read_result;
        }
        buffered += read_result;
    }

    if (buffered > n) {
        ssl->s3->offset = n + packet_offset;
        ssl->s3->left = buffered - n;
    } else {
        ssl->s3->offset = 0;
        ssl->s3->left = 0;
    }

    if (extend)
        ssl->packet_length += n;
    else
        ssl->packet_length += n;
    ssl->rwstate = 1;
    return n;
}
