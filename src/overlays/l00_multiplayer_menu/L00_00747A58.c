#include "common.h"

typedef struct Slot {
    u8 pad0[0x40];
    u8 x40;
    u8 pad41[0x9B];
    u8 xDC;
    u8 padDD[0x103];
} Slot;

typedef struct Ent {
    u8 pad0[0x1A8];
    s32 x1A8;
    u8 pad1AC[0x414];
} Ent;

typedef struct Obj {
    u8 pad0[0x264];
    s32 ids[4];
    s32 pos[4];
    u8 pad284[0x10];
    u8 flags[4];
} Obj;

extern Slot D_001DFD70[];
extern Ent D_001EE600[];
extern s32 D_004EC530[];
extern s32 D_004EC560[];

s32 func_L00_00764660(u8 *);
void *func_0011A518(void *, s32, unsigned int);
void func_L00_007647B0(s32);
void func_L00_00717DF0(s32, s32);

// Marks the five entries of D_004EC560 as taken, frees the ones whose group (D_004EC530) no
// active slot uses, then lets each of the four players step their choice left (input bit
// 0x8000) or right (0x2000), wrapping round and skipping taken entries.
void func_L00_00747A58(Obj *a) {
    s32 used[64];
    s32 n;
    s32 i;
    s32 k;
    u32 j;
    s32 d;
    s32 v;
    Slot *p;
    Ent *e;

    n = func_L00_00764660((u8 *)a);
    func_0011A518(used, 0, 0x100);
    for (k = 0; k < 5; k++) {
        used[D_004EC560[k]] = 1;
    }
    for (i = 0; i < 5; i++) {
        for (k = 0; k < 0xF00; k += 0x1E0) {
            p = (Slot *)((u8 *)D_001DFD70 + k);
            if (p->xDC != 0 && (p->x40 & D_004EC530[i]) != 0) {
                used[D_004EC560[i]] = 0;
            }
        }
    }
    for (j = 0; j < 4; j++) {
        if (~a->ids[j] == 0 || a->flags[j] != 0) {
            continue;
        }
        e = &D_001EE600[a->ids[j]];
        v = e->x1A8;
        if (v & 0x8000) {
            d = -1;
        } else if (v & 0x2000) {
            d = 1;
        } else {
            d = 0;
        }
        if (d != 0) {
            func_L00_007647B0(0x57);
            do {
                a->pos[j] += d;
                if (a->pos[j] < 0) {
                    a->pos[j] += n;
                }
                a->pos[j] %= n;
            } while (used[a->pos[j]] == 1);
            func_L00_00717DF0(a->pos[j], j);
        }
    }
}
