/* NTSC-U: SIZE ours 744 / disc 784.
 * The free-list and heap insertion paths still differ around the two record copies.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_00772D80 nonmatching/l00_multiplayer_menu/func_L00_00772D80.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    u8 f1C[6];
    u8 pad22[0x3A];
    s32 f5C;
    u8 f60;
} Type1;

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[8];
    s32 f18;
    Type1 *f1C;
} Type2;

typedef struct {
    u8 f0;
    u8 pad1[3];
    s32 f4;
    s32 f8;
    u8 padC;
    u8 fD;
    u8 padE[2];
    s32 f10;
    u8 (*f14)(Type1 *, Type1 *);
    s32 f18;
    Type1 **f1C;
    Type2 *f20;
} Type3;

typedef struct {
    u8 pad0[0x1D];
    u8 f1D;
    u8 pad1E[0x36];
    Type3 *f54;
} Type4;

typedef struct {
    u32 words[25];
} Type5;

typedef struct {
    u32 f0;
    u16 f4;
} Type6;

extern Type4 *D_002233A4;
extern Type6 D_00221850[];

/* Queues a valid entry and installs the fallback if the final reply is empty. */
void func_L00_00772D80(Type1 *reply)
{
    Type4 *ctx = D_002233A4;
    Type3 *queue = ctx->f54;
    Type2 *pool;
    Type1 *entry;
    Type1 *swap;
    s32 i;
    s32 parent;

    if (ctx->f1D != 0) {
        return;
    }
    if (reply->f5C == 0 && (u32)reply->f18 - 40 < 60 && queue->f18 < queue->f10) {
        pool = queue->f20;
        entry = pool->f1C;
        if (entry != NULL) {
            pool->f18--;
            pool->f1C = *(Type1 **)((u8 *)entry + pool->fC);
            *(Type5 *)entry = *(Type5 *)reply;
            i = queue->f18++;
            queue->f1C[i] = entry;
            if (queue->f14 != NULL) {
                parent = i / 2;
                while (i > 0 && queue->f14(queue->f1C[parent], queue->f1C[i])) {
                    swap = queue->f1C[parent];
                    queue->f1C[parent] = queue->f1C[i];
                    queue->f1C[i] = swap;
                    i = parent;
                }
            }
        }
    }
    if (reply->f60 != 0) {
        if (queue->f18 == 0 && queue->f10 > 0) {
            pool = queue->f20;
            entry = pool->f1C;
            if (entry != NULL) {
                pool->f18--;
                pool->f1C = *(Type1 **)((u8 *)entry + pool->fC);
                entry->f18 = 99;
                *(u32 *)entry->f1C = D_00221850[0].f0;
                *(u16 *)(entry->f1C + 4) = D_00221850[0].f4;
                i = queue->f18++;
                queue->f1C[i] = entry;
                if (queue->f14 != NULL) {
                    parent = i / 2;
                    while (i > 0 && queue->f14(queue->f1C[parent], queue->f1C[i])) {
                        swap = queue->f1C[parent];
                        queue->f1C[parent] = queue->f1C[i];
                        queue->f1C[i] = swap;
                        i = parent;
                    }
                }
            }
        }
        queue->fD = 1;
        queue->f8 = queue->f4;
        queue->f0 = 0;
    }
}
