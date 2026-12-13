/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 2/840 (2 words differ).
 * First differing words at +0x1E4, +0x1E8.
 * Review the data layout.
 * Reproduce with python3 tools/check_func.py --version pal func_01ECC498__pal nonmatching/pal/net/func_01ECC498.c --diff
 */
#include "common.h"

typedef struct {
    u8 f0[0x404];
    u32 f404;
    u8 f408[0x58];
    s32 f460;
} Type1;

typedef struct {
    u8 f0[0x10];
    u32 f10;
    u32 f14;
} Type2;

typedef struct {
    u8 f0[0x10C];
    u32 f10C;
    u8 f110[0x68];
    void **f178;
} Type3;

typedef struct {
    u8 f0[0x10];
    u32 f10;
} Type4;

typedef struct {
    u8 f0, f1, f2, f3, f4, f5;
    u8 f6[2];
    u32 f8;
    u8 fC[4];
    void *f10;
    u8 f14[0xC];
    s32 f20;
    u8 f24[2];
    u16 f26;
    u32 f28;
    u8 f2C[8];
    u32 f34;
    u8 f38[4];
    void *f3C;
    u8 f40[4];
} Type5;

typedef struct {
    Type1 *f0;
    u8 f4;
    u8 f5[3];
    s32 f8;
    u32 fC;
    u8 f10[0x24];
    s32 f34;
    s32 f38;
    void *f3C;
} Type6;

extern Type1 *D_001B7410[];
extern Type3 *D_00167FB8[];
extern Type4 *D_00167F7C[];
extern u8 D_001B70D8[];
extern f64 D_00197CA0;

extern Type2 *func_01EC8EA8(Type1 *, u32);
extern s32 func_01EC9B08(u32 *, Type1 *);
extern Type5 *func_01EC9A28(u32);
extern s32 func_01EA71C8(void *, u32 *);
extern s32 func_01ECC1C0(void *, u32, u32);
extern void *func_0011A518(void *, s32, u32);
extern s32 func_01EA1270(Type6 *, void *, s32);
extern void func_01EA6D70(void *, u32);
extern void func_01EA70B0(void *, s32);
extern void *func_0011A370(void *, const void *, u32);
extern void func_01EA06A8(void *);
extern s32 func_01EA6D00(void *);
extern void func_01ECC2E8(u32, u32);

void func_01ECC498__pal(void) {
    Type1 *context = D_001B7410[0];
    u32 peer = 0x100;
    u32 index;
    Type2 *range;

    if (context == NULL || D_00167FB8[0]->f10C == 0) {
        return;
    }
    range = func_01EC8EA8(context, context->f404);
    if (range == NULL || range->f10 >= D_00167FB8[0]->f10C || func_01EC9B08(&peer, context) != 0 ||
        peer >= 0x100) {
        return;
    }
    for (index = 0; index < range->f14; index++) {
        u32 slot = index + range->f10;
        Type5 *entry = func_01EC9A28(slot);
        u32 recipient;
        u32 count;
        void *queue;

        if (entry == NULL || entry->f0 != 2) {
            continue;
        }
        recipient = entry->f8;
        if (D_00167FB8[0]->f178[entry->f3] != NULL && context->f404 != peer && entry->f5 != 0) {
            recipient = peer;
        }
        if ((u32)entry == (u32)-0x2C)
            continue;
        queue = entry->f2C;
        count = 0;
        if (func_01EA71C8(queue, &count) != 0) {
            continue;
        }
        if (count != 0) {
            Type6 request;
            u32 reply[12];
            u32 elapsed = D_00167F7C[0]->f10 - entry->f28;
            s32 size;

            count = entry->f26 < count ? entry->f26 : count;
            count = count < 256 ? count : 255;
            if ((f64)(count * 1000) >= (f64)(s32)(entry->f20 * elapsed) * D_00197CA0) {
                continue;
            }
            size = func_01ECC1C0(D_001B70D8, slot, count);
            func_0011A518(&request, 0, sizeof(request));
            request.fC = recipient;
            request.f4 = 0x50;
            request.f34 = context->f460;
            request.f8 = 0xE;
            request.f0 = context;
            request.f38 = size;
            request.f3C = D_001B70D8;
            if (func_01EA1270(&request, reply, 0) == 0) {
                entry->f28 = D_00167F7C[0]->f10;
                func_01EA6D70(queue, count);
                func_01EA70B0(queue, 1);
                func_0011A370(entry->f10, entry->f3C, entry->f34);
            }
        } else if (entry->f4 != 0) {
            func_01EA06A8(&entry->f10);
            func_01EA6D00(queue);
            entry->f10 = NULL;
            entry->f0 = 1;
            func_01ECC2E8(recipient, slot);
        }
    }
}
