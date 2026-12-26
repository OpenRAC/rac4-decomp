/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_transfer_record.h"
#include "names/pal/net.h"

/* Advance the write cursor, account for the bytes and notify the queue. */
s32 dme_ring_commit_write(NetTransferQueue *queue, u32 count)
{
    s32 available = 0;
    s32 status = 2;

    if (queue != NULL) {
        if (count != 0) {
            status = dme_ring_free(queue, &available);
            if (status != 0)
                return status;
            if ((u32)available >= count) {
                u32 tail = (u32)queue->f8 - queue->write_index;
                if (count < tail) {
                    queue->write_index += count;
                } else {
                    queue->write_index = count - tail;
                }
                do {
                    queue->used += count;
                } while (0);
                status = dme_ring_normalize(queue, 0);
                if (status != 0)
                    return status;
            } else {
                return 0xC8;
            }
        }
        status = 0;
    }
    return status;
}
