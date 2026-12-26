/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { u16 flags_and_length; u16 sequence; } Hdr;
typedef struct { char _p0[0x64]; u16 next_sequence; } Peer;
typedef struct { char _p0[0x7C]; u16 next_sequence; } Obj;
extern void *libc_memset(void *, s32, u32);
/* Writes a packet header: flags and length in the first halfword, then a sequence number that
   skips 0, taken from the connection (flag 0x4000) or the endpoint (flag 0x2000). */
void net_packet_write_header(Obj *endpoint, Peer *connection, u16 flags, s32 length, Hdr *header) {
    libc_memset(header, 0, 4);
    header->flags_and_length = (flags & 0xF800) | (length & 0x7FF);
    if (flags & 0x4000) {
        if (connection != 0) {
            header->sequence = connection->next_sequence;
            connection->next_sequence++;
            if (connection->next_sequence == 0) {
                connection->next_sequence++;
            }
        }
    } else if (flags & 0x2000) {
        header->sequence = endpoint->next_sequence;
        endpoint->next_sequence++;
        if (endpoint->next_sequence == 0) {
            endpoint->next_sequence++;
        }
    } else {
        header->sequence = 0;
    }
}
