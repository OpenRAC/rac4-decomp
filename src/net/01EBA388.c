/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EBB0E0(s32, s32, s32, s32);

typedef struct __attribute__((packed)) {
    u16 a;
    u16 id;
    s8 b4;
    s8 b5;
} Pkt;

/* Calls func_01EBB0E0 on the first non-null pointer of the table entry named by the packet at arg2, when its id matches. */
s32 func_01EBA388(u8 *arg0, s32 unused, Pkt *arg2) {
    Pkt pkt = *arg2;
    u16 key;
    u8 *e;
    s32 p;
    s32 ret;

    key = *(u16 *)&pkt.b4;
    e = (u8 *)(pkt.id * 0x50 + *(s32 *)(arg0 + 0x184));
    if (*(u16 *)(e + 0x34) != key) {
        return 0;
    }
    ret = 0;
    p = *(s32 *)(e + 4);
    if (p != 0) {
        func_01EBB0E0((s32)arg0, p, 1, 0xD2F3);
        return ret;
    }
    p = *(s32 *)(e + 8);
    if (p != 0) {
        func_01EBB0E0((s32)arg0, p, 1, 0xD2F3);
    }
    return ret;
}
