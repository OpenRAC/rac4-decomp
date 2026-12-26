/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 rt_dns_skip_question(void *, u8 *, u32, u32 *);
extern s32 dme_read_be16(u8 *arg0, u16 *arg1);

/* Checks the ID and flags of a DNS reply, skips the questions and returns the answer count.
   Returns 0 or a DNS error code (0xC359 for a bad or short packet). */
s32 rt_dns_read_header(void *query, u8 *packet, u32 size, u32 *offset, u32 *answer_count) {
    u16 value;
    u16 count;
    u32 question;
    s32 r;

    value = 0;
    count = 0;
    dme_read_be16(packet + *offset, &value);
    *offset += 2;
    if (value != *(u16 *)((u8 *)query + 0x218)) {
        return 0xC359;
    }
    dme_read_be16(packet + *offset, &value);
    *offset += 2;
    if (value & 0xF) {
        return ((value & 0xF) == 3) ? 0xC35C : 0xC35B;
    }
    if (!(value & 0x8000)) {
        return 0xC35B;
    }
    dme_read_be16(packet + *offset, &value);
    *offset += 2;
    dme_read_be16(packet + *offset, &count);
    *offset += 2;
    *answer_count = count;
    *offset += 4;
    if (size < *offset) {
        return 0xC359;
    }
    for (question = 0; question < value; question++) {
        r = rt_dns_skip_question(query, packet, size, offset);
        if (r != 0) {
            return r;
        }
    }
    return (size < *offset) ? 0xC359 : 0;
}
