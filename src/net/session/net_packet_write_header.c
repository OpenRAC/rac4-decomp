/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { u16 f0; u16 f2; } Hdr;
typedef struct { char _p0[0x64]; u16 f64; } Peer;
typedef struct { char _p0[0x7C]; u16 f7C; } Obj;
extern void *libc_memset(void *, s32, u32);
/* Writes a packet header: flags and length in the first halfword, then a sequence number that
   skips 0, taken from the connection (flag 0x4000) or the endpoint (flag 0x2000). */
void net_packet_write_header(Obj *endpoint, Peer *connection, u16 flags, s32 length, Hdr *header) {
    libc_memset(header, 0, 4);
    header->f0 = (flags & 0xF800) | (length & 0x7FF);
    if (flags & 0x4000) {
        if (connection != 0) {
            header->f2 = connection->f64;
            connection->f64++;
            if (connection->f64 == 0) {
                connection->f64++;
            }
        }
    } else if (flags & 0x2000) {
        header->f2 = endpoint->f7C;
        endpoint->f7C++;
        if (endpoint->f7C == 0) {
            endpoint->f7C++;
        }
    } else {
        header->f2 = 0;
    }
}
