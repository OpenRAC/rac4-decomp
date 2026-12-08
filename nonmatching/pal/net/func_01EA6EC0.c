/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. Stock verdict: BYTES 4/272 (3 words differ).
 * Positional PAL relocation audit: 4/4 references agree in both carriers.
 * The unsigned available-space test around +0x50..+0x58 uses a different temporary register.
 * Valid ring bounds, initialized counts and readable source of size bytes are required. The C
 * declaration in 01EF55DC omits the PAL data and size arguments. Reconcile queue types and
 * callers before landing an exact replacement.
 * From the clone root:
 * python tools/check_func.py --version pal func_01EA6EC0__pal nonmatching/pal/net/func_01EA6EC0.c --diff
 */
#include "net_transfer_record.h"

extern void *func_0011A370(void *, const void *, u32);
extern s32 func_01EA7248(s32 *queue, s32 *out);

/* Append data to the ring, splitting the copy when it crosses the end. */
s32 func_01EA6EC0__pal(NetTransferQueue *queue, u8 *data, u32 size)
{
    s32 result = 2;
    s32 available = 0;
    u32 untilEnd;

    if (queue != NULL && data != NULL && size != 0) {
        s32 error = func_01EA7248(&queue->f0, &available);
        if (error != 0)
            return error;
        if ((u32)available < size)
            return 0xC8;

        untilEnd = (u32)queue->f8 - (u32)queue->f4;
        if (untilEnd >= size) {
            func_0011A370((u8 *)((u32)queue->f10 + (u32)queue->f4), data, size);
            queue->fC += size;
            queue->f4 += size;
            if (queue->f4 == queue->f8)
                queue->f4 = 0;
        } else {
            size -= untilEnd;
            func_0011A370((u8 *)((u32)queue->f10 + (u32)queue->f4), data, untilEnd);
            queue->fC += untilEnd;
            func_0011A370((u8 *)queue->f10, data + untilEnd, size);
            queue->fC += size;
            queue->f4 = size;
        }
        result = 0;
    }
    return result;
}
