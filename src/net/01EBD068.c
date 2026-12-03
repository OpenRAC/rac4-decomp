/* cflags: @ee296 -O2 -G0 -falign-loops=1 -falign-jumps=1 */
#include "common.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { u8 pad[0x20]; u16 f20; u16 f22; } Hdr;
extern s32 func_01EB9990(void *a0, u16 key, void *buf);
extern s32 func_01EBAE58(void *c, void *it, u16 key, s32 d);

/* Releases the bitmap entries of record arg1 in arg0, calling func_01EBAE58 for each one in use. */
s32 func_01EBD068(void *arg0, u16 arg1, u32 arg2) {
    Hdr h;
    IovList l;
    u8 *rec;
    u32 *p;
    u32 key;
    u32 s4;
    u32 s1;
    u32 bit;
    u32 sp84;
    u32 sp88;
    u32 sp8C;
    s32 ret;

    key = arg1 & 0xFFFF;
    sp84 = 0;
    sp88 = 0;
    sp8C = 0;
    rec = *(u8 **)((u8 *)arg0 + 0x184) + (((key << 2) + key) << 4);
    if ((*(u32 **)(rec + 0x4C))[0] != 0) {
    ret = func_01EB9990(arg0, key, &h);
    if (ret != 0) {
        return ret;
    }
    l.count = 0;
    l.v[l.count].p = &h;
    l.total = 0;
    l.v[l.count].n = sizeof(h);
    l.total += sizeof(h);
    l.count++;
    s4 = 1;
    if (arg2 > s4) {
        do {
            s1 = 0;
            do {
                bit = 1 << s1;
                if (bit & (*(u32 **)(rec + 0x4C))[s4]) {
                    u32 idx;
                    u8 *other;
                    idx = (((s4 - 1) << 5) + s1) & 0xFFFF;
                    if (idx == key) {
                        sp88 = s1;
                        sp8C = 1;
                        sp84 = s4;
                    } else {
                        other = (u8 *)((((idx << 2) + idx) << 4) + *(u32 *)((u8 *)arg0 + 0x184));
                        h.f20 = *(u16 *)(other + 0x34);
                        func_01EBAE58(arg0, other, 0xF000, (s32)&l);
                        (*(u32 **)(rec + 0x4C))[s4] &= ~bit;
                        (*(u32 **)(rec + 0x4C))[0] -= 1;
                    }
                }
                s1 += 1;
            } while (s1 < 0x20);
            s4 += 1;
        } while (s4 < arg2);
    }
    if (sp8C != 0) {
        u32 idx;
        u8 *other;
        idx = ((((sp84 - 1) << 5) + sp88) & 0xFFFF);
        other = (u8 *)((((idx << 2) + idx) << 4) + *(u32 *)((u8 *)arg0 + 0x184));
        bit = 1 << sp88;
        h.f20 = *(u16 *)(other + 0x34);
        func_01EBAE58(arg0, other, 0xF000, (s32)&l);
        p = *(u32 **)(rec + 0x4C);
        p[sp84] &= ~bit;
        p[0] -= 1;
    }
    }
    return 0;
}
