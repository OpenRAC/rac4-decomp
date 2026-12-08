/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss. SIZE ours 164 / disc 156.
 * Historical compiled precursor: SIZE ours 164 / disc 156.
 *
 * Queue initialization preserves the saved queue and the allocator call. The extra size sign
 * extension and branch slots differ. The allocator receives the zero-extended low word of the
 * s64 input; the caller must keep the queue size representable and the backing allocation
 * valid.
 *
 * Canonical byte-fill declaration replaces the old void/signed-size declaration. The reported
 * verdict belongs to the compiled precursor.
 *
 * Reproduce from the clone root:
 *   python3 tools/check_func.py --version pal func_01EA6C60__pal nonmatching/pal/net/func_01EA6C60.c --diff
 */
#include "net_transfer_record.h"

extern void *func_0011A518(void *, s32, u32);
extern s32 func_01EA9550(s32 *, s64);

/* Reset the queue and allocate its backing storage. */
s32 func_01EA6C60__pal(NetTransferQueue *queue, s64 size, s32 address)
{
    s32 result = 2;
    s32 *handle;

    if (queue != 0 && size != 0) {
        func_0011A518(queue, 0, sizeof(*queue));
        handle = &queue->f10;
        result = func_01EA9550(handle, (u32)size);
        if (result != 0)
            return 0x64;
        if (*handle == 0)
            return 0x64;
        queue->f14 = address;
        queue->f8 = size;
        queue->f0 = 0;
        queue->f4 = 0;
        queue->fC = 0;
    }
    return result;
}
