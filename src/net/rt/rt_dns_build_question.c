/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    s8 f0[0x14];
    u8 f14[0x200];
    s32 f214;
    u16 f218;
};
extern s32 dme_write_u8(u8 *arg0, s32 arg1);
extern s32 dme_write_be16(u8 *arg0, s32 arg1);
extern u16 rt_dns_next_id[];

/* Builds the DNS question packet for a dotted name in the pending query: a fresh ID, the header
   and the labels with their length prefixes. Returns 0. */
s32 rt_dns_build_question(Type1 *query, s8 *name) {
    u16 *next_id;
    u16 i;
    u8 *packet;
    u8 *tail;
    s32 offset;
    s32 label_length;
    s32 length_at;
    s8 character;

    packet = query->f14;
    next_id = rt_dns_next_id;
    query->f218 = (*next_id)++;
    dme_write_be16(packet, query->f218);
    dme_write_be16(packet + 2, 0x100);
    dme_write_be16(packet + 4, 1);
    dme_write_be16(packet + 6, 0);
    dme_write_be16(packet + 8, 0);
    dme_write_be16(packet + 10, 0);

    offset = 0xD;
    label_length = 0;
    length_at = 0xC;
    i = 1;
    do {
        character = *name;
        if (character == 0x2E) {
            dme_write_u8(packet + length_at, label_length & 0xFF);
            length_at = offset;
            label_length = 0;
            offset += 1;
        } else if (character == 0) {
            dme_write_u8(packet + length_at, label_length & 0xFF);
            dme_write_u8(packet + offset, 0);
            offset += 1;
            break;
        } else {
            dme_write_u8(packet + offset, (u8) *name);
            label_length += 1;
            offset += 1;
        }
        i++;
        name++;
    } while (i < 0x100);

    tail = packet + offset;
    offset += 2;
    dme_write_be16(tail, 1);
    dme_write_be16(packet + offset, 1);
    offset += 2;
    query->f214 = offset;
    return 0;
}
