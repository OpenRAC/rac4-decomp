/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { u16 f0; u16 idx; u8 f4; s8 f5; } Req;
extern void func_01EB7DB8(u8 *arg0);
extern s32 func_01EBAE58(void *, void *, u16, IovList *);
extern void func_01EBD390(void *, void *);

// Copies a 6-byte request, then either starts table entry arg1 through func_01EBAE58 or frees the entry it names; returns a status code.
s32 func_01EBD450(u8 *arg0, u16 arg1, u8 *arg2) {
    Req req;
    IovList l;
    u16 mode;
    s32 ret;

    __builtin_memcpy(&req, arg2, 6);
    mode = *(u16 *)(arg0 + 0x1A4);
    if (mode == 0xFFFE) {
        goto zero;
    }
    if (mode == *(u16 *)(arg0 + 0x1A2)) {
        if (req.idx >= *(u16 *)(arg0 + 0x19C)) {
            return 0xD4E6;
        }
        if (*(s32 *)(*(u8 **)(arg0 + 0x184) + req.idx * 0x50) == 0) {
            req.f4 = 1;
        } else {
            req.f4 = 0;
        }
        l.count = 0;
        l.total = 0;
        l.v[l.count].p = &req;
        l.v[l.count].n = 6;
        l.total += 6;
        l.count++;
        ret = func_01EBAE58(arg0, *(u8 **)(arg0 + 0x184) + arg1 * 0x50, 0xF000, &l);
        if (ret != 0) {
            return ret;
        }
        goto zero;
    }
    if (mode == 0xFFFE) {
        goto zero;
    }
    if (req.f4 != 0) {
        func_01EBD390(arg0, *(u8 **)(arg0 + 0x184) + req.idx * 0x50);
        return 0;
    }
    func_01EB7DB8(arg0);
    if (*(s32 *)(arg0 + 0x1F0) != 0) {
        ((void (*)(s32, s32, s32, s32))*(s32 *)(arg0 + 0x1F0))(0xFFFE, 0, 0xD4E5, *(s32 *)(arg0 + 0x218));
    }
    return 0xD4E5;
zero:
    return 0;
}
