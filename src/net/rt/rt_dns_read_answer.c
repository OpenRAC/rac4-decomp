/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 func_01EA9800(u8 *arg0, u8 *arg1);
extern s32 dme_read_be16(u8 *arg0, u16 *arg1);

typedef struct { union { u64 v; u32 w[2]; } u; } __attribute__((packed)) Unal8;

/* Advances past one DNS answer and, when it is an IPv4 address record, copies the address into
   the result list and counts it. Returns 0, or 0xC35A when the packet ends early. */
s32 rt_dns_read_answer(void *query, u8 *packet, u32 size, u32 *offset, u8 *address, u32 *count) {
    u8 label_length;
    u16 record_type;
    u16 record_class;
    u16 data_length;

    record_type = 0;
    record_class = 0;
    data_length = 0;
    label_length = 0;
    if (*count >= 0x10) {
        return 0;
    }
    for (;;) {
        func_01EA9800(packet + *offset, &label_length);
        *offset += 1;
        if (label_length & 0xC0) {
            *offset += 1;
            break;
        }
        if (label_length == 0) {
            break;
        }
        *offset += label_length;
    }
    if (size < *offset) {
        return 0xC35A;
    }
    dme_read_be16(packet + *offset, &record_type);
    *offset += 2;
    dme_read_be16(packet + *offset, &record_class);
    *offset += 6;
    dme_read_be16(packet + *offset, &data_length);
    *offset += 2;
    if (record_type == 1 && record_class == 1 && data_length == 4) {
        *(Unal8 *)address = *(Unal8 *)(packet + *offset);
        *count += 1;
    }
    *offset += data_length;
    return (size < *offset) ? 0xC35A : 0;
}
