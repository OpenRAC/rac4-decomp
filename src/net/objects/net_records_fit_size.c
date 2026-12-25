/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_read_le16(u8 *arg0, u16 *arg1);

/* Returns how many bytes of whole records, counted from the start, fit within the limit (all of
   them when the buffer is not larger than it). */
u32 net_records_fit_size(u8 *records, u32 size, u32 limit) {
    u8 buf[4];
    u8 *end;
    u8 *p;
    u32 total;
    u32 next_total;
    u32 record_size;
    u16 v;

    p = records;
    total = 0;
    if (limit >= size) {
        total = size;
    } else {
        end = records + size;
        while (p < end) {
            buf[0] = *p;
            dme_read_le16(p + 1, (u16 *)&buf[2]);
            v = *(u16 *)&buf[2];
            record_size = v + 3;
            if (v != 0 && (buf[0] & ~0x7F)) {
                record_size = v + 7;
            }
            next_total = total + record_size;
            if (limit < next_total) {
                break;
            }
            p += record_size;
            total = next_total;
        }
    }
    return total;
}
