/* cflags: @ee296 -O2 -G0 -mips3 */
/*
 * PAL SCES_532.85 near miss. SIZE ours 156 / disc 164.
 *
 * The wrap branch fills its delay slot with a store instead of subtraction, and the final
 * status branch is scheduled differently. The queue must be initialized and the reported
 * available byte count must be nonnegative and within its capacity.
 *
 * Reproduce from the clone root:
 *   python3 tools/check_func.py --version pal func_01EA6D70__pal nonmatching/pal/net/func_01EA6D70.c --diff
 */
#include "net_transfer_record.h"

extern s32 func_01EA71C8(void *object, s32 *out);

/* Consume bytes from the queue and wrap its read cursor as needed. */
s32 func_01EA6D70__pal(NetTransferQueue *queue, u32 count)
{
    s32 available = 0;
    s32 result;
    u32 current;
    u32 remaining;

    if (queue == 0)
        return 2;
    if (count == 0)
        return 0;
    result = func_01EA71C8(queue, &available);
    if (result != 0)
        return result;
    if ((u32)available < count)
        return 0xC8;
    current = queue->f0;
    remaining = (u32)queue->f8 - current;
    if (count < remaining)
        queue->f0 = current + count;
    else
        queue->f0 = count - remaining;
    queue->fC = (u32)queue->fC - count;
    result = func_01EA70B0(queue, 0);
    if (result != 0)
        return result;
    return 0;
}
