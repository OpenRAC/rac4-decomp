#include "common.h"

typedef struct {
    u8 pad0[0x12];
    s16 f12;
    u8 pad14[0x21 - 0x14];
    u8 f21;
    u8 f22;
    u8 f23;
    u8 f24;
    u8 f25;
    u8 f26;
    u8 pad27[0x36 - 0x27];
    s16 f36;
} Type_171B40;

typedef struct {
    u8 pad0[0x1E4];
    s32 f1E4;
} Type_171948;

typedef struct {
    u8 pad0[0xA];
    u8 fA;
    u8 padB;
} Entry;

typedef struct {
    Entry e[64];
    u8 pad300[4];
} Record;

extern u8 D_1D3F90[];
extern Type_171B40 D_171B40[];
extern u8 D_171B80[];
extern u8 D_171BA8[];
extern u8 D_21DAE8[];
extern u8 D_20FF08[];
extern u8 D_20FF20[];
extern u8 D_20B480[];
extern u8 D_21DA90[];
extern u8 D_171FE0[];
extern Record D_1F87F0[];
extern Type_171948 D_171948[];
extern u8 D_0021DAF1;

extern void func_L00_005BCBF0(void *, void *, s32);
extern void func_L00_005D73F8(void);

/* Resets the game's saved progress to its defaults while keeping the listed option and profile
   blocks, and afterwards keeps the higher of each old and new per-level record. */
void func_L15_004EC300(void) {
    u8 saved_block0[0x12B0];
    u8 save1[0x3C];
    u8 save2[0x28];
    u8 save3[9];
    u8 save4[0x14];
    u8 save5[0x11];
    u8 save6[0x3C];
    u8 save7[0x540];
    u8 save8[8];
    u8 save9[0xF0];
    s32 counts[15][64];
    u8 saved;
    s32 flag;
    s32 i;
    s32 j;
    s32 m;
    s32 next;
    s32 next2;
    s32 k;

    D_171B40[0].f26++;
    D_171B40[0].f21 = 0;
    D_171B40[0].f22 = 0;
    D_171B40[0].f23 = 0;
    D_171B40[0].f24 = 0;
    D_171B40[0].f25 = 0;
    D_171B40[0].f12 = 0;
    D_171B40[0].f36 = 0;

    k = 31;
    while (--k != -1) {
    }

    saved = D_0021DAF1;
    func_L00_005BCBF0(saved_block0, D_1D3F90, 0x12B0);
    func_L00_005BCBF0(save1, D_171B40, 0x3C);
    func_L00_005BCBF0(save2, D_171B80, 0x28);
    func_L00_005BCBF0(save6, D_171BA8, 0x3C);
    func_L00_005BCBF0(save3, D_21DAE8, 9);
    func_L00_005BCBF0(save4, D_20FF08, 0x14);
    func_L00_005BCBF0(save5, D_20FF20, 0x11);
    func_L00_005BCBF0(save7, D_20B480, 0x540);
    func_L00_005BCBF0(save8, D_21DA90, 8);
    func_L00_005BCBF0(save9, D_171FE0, 0xF0);

    for (i = 1; i < 16; i = next) {
        s32 n = i - 1;

        next = i + 1;

        for (j = 0; j < 64; j++) {
            Entry *e = (Entry *)((n % 20) * sizeof(Record) + j * sizeof(Entry) + (u32)D_1F87F0);

            counts[n][j] = e->fA - 1;
        }
    }

    flag = D_171948[0].f1E4 != 0;
    func_L00_005D73F8();
    D_171948[0].f1E4 = flag;

    func_L00_005BCBF0(D_1D3F90, saved_block0, 0x12B0);
    func_L00_005BCBF0(D_171B40, save1, 0x3C);
    func_L00_005BCBF0(D_171B80, save2, 0x28);
    func_L00_005BCBF0(D_171BA8, save6, 0x3C);
    func_L00_005BCBF0(D_21DAE8, save3, 9);
    func_L00_005BCBF0(D_20FF08, save4, 0x14);
    func_L00_005BCBF0(D_20FF20, save5, 0x11);
    D_0021DAF1 = saved;
    func_L00_005BCBF0(D_20B480, save7, 0x540);
    func_L00_005BCBF0(D_21DA90, save8, 8);
    func_L00_005BCBF0(D_171FE0, save9, 0xF0);

    for (i = 1; i < 16; i = next2) {
        s32 n = i - 1;

        next2 = i + 1;

        for (m = 0; m < 64; m++) {
            s32 v = counts[n][m] + 1;
            Entry *e = (Entry *)((n % 20) * sizeof(Record) + m * sizeof(Entry) + (u32)D_1F87F0);

            if (e->fA < v) {
                e->fA = v;
            }
        }
    }
}
