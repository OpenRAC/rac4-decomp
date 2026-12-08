/* cflags: @ee296 -O2 -G0 */
#include "net_transfer.h"


extern s32 D_00167EF8;
extern void *func_0011A370(void *, const void *, u32);

/* Copies a request and its vectors into the reserved transfer buffers. */
s32 func_01E9D828(void *request, s32 size, void *vectors) {
    u8 *first;
    s32 firstSize;
    u8 *second;
    s32 secondSize;
    NetTransferList *list = vectors;
    u8 *dst;
    s32 available;
    u8 *src;
    s32 remaining;
    s32 n;
    s32 i;

    /* Empty lists may use word-array backing for total and count. */
    if (func_01E9B2D0((NetTransferRing *)D_00167EF8,
                      (s32)((u32)size + (u32)*(s32 *)((u8 *)vectors + sizeof(list->v))),
                      &first, &firstSize, &second, &secondSize) != 0) {
        return -0x222;
    }
    src = request;
    remaining = size;
    dst = first;
    available = firstSize;
    if (src != 0 && remaining > 0) {
        n = remaining < available ? remaining : available;
        if (n != 0) {
            func_0011A370(dst, src, n);
            dst += n;
            src += n;
            remaining -= n;
            available -= n;
        }
        if (available == 0) {
            dst = second;
            available = secondSize;
        }
        if (remaining != 0) {
            func_0011A370(dst, src, remaining);
            dst += remaining;
            available -= remaining;
        }
    }
    for (i = 0; i < *(s32 *)((u8 *)vectors + sizeof(list->v) + sizeof(list->total)); ) {
        src = list->v[i].p;
        remaining = list->v[i].n;
        i++;
        if (src != 0 && remaining > 0) {
            n = remaining < available ? remaining : available;
            if (n != 0) {
                func_0011A370(dst, src, n);
                dst += n;
                src += n;
                remaining -= n;
                available -= n;
            }
            if (available == 0) {
                dst = second;
                available = secondSize;
            }
            if (remaining != 0) {
                func_0011A370(dst, src, remaining);
                dst += remaining;
                available -= remaining;
            }
        }
    }
    func_01E9B460(D_00167EF8, first, second);
    return 0;
}
