#include "common.h"
#include "names/core.h"

typedef struct Type2 {
    u8 pad0[4];
    s32 f4;
} Type2;

typedef struct Type5 {
    s32 f0;
    s32 f4;
} Type5;

typedef struct AssetEntry {
    Type2 *f0;
    s32 f4;
    s32 f8;
    s32 fC;
    Type5 *f10;
} AssetEntry;

typedef struct AssetQueue {
    s32 head;
    s32 tail;
    s32 count;
    AssetEntry *ring[8];
} AssetQueue;

extern void func_001634A8(s32 repeat);
extern void func_00163840(s32, s32, s32, s32, Type5 *, void (*)(void), s32);
extern s32 disc_read_is_busy(void);
extern void func_004996D8(void);
extern AssetQueue D_002F3BD0;

/* If the disc is idle, skips empty slots at the head of the load queue and starts the read for
   the next asset. */
void func_00499790(void) {
    AssetEntry *entry;

    if (D_002F3BD0.head == D_002F3BD0.tail) {
        return;
    }
    if (disc_read_is_busy() != 0) {
        return;
    }
    entry = D_002F3BD0.ring[D_002F3BD0.head];
    if (entry->f0 == 0) {
        D_002F3BD0.count--;
        D_002F3BD0.head = (D_002F3BD0.head + 1) % 8;
        if (D_002F3BD0.head == D_002F3BD0.tail) {
            return;
        }
        entry = D_002F3BD0.ring[D_002F3BD0.head];
        while (entry->f0 == 0) {
            D_002F3BD0.count--;
            D_002F3BD0.head = (D_002F3BD0.head + 1) % 8;
            if (D_002F3BD0.head == D_002F3BD0.tail) {
                return;
            }
            entry = D_002F3BD0.ring[D_002F3BD0.head];
        }
        if (D_002F3BD0.head == D_002F3BD0.tail) {
            return;
        }
    }
    func_00163840(0, entry->f0->f4, entry->fC + entry->f10->f0, entry->f10->f4, entry->f10, func_004996D8, 0);
    func_001634A8(1);
}
