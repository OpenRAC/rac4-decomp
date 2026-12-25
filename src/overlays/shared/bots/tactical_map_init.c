#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x26];
    s16 unk26;
    s16 unk28;
    u8 unk2A;
    u8 pad2B[0x5];
} Entry48;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u16 unkC;
    s16 unkE;
} Entry16;

extern s32 func_L01_00572020(s32, s32);
extern void cell_list_clear(void *);
extern s32 func_L01_00573B60(void *, void *, s32, f32, f32, s32);
extern void func_L01_00573CD0(void);

s32 tactical_map_ready = 0;
extern s16 tactical_buckets[0x1000];
extern Entry48 D_0024F120[0x800];
extern Entry16 tactical_queries[8];
extern u8 D_0024AF20[];
extern u8 D_0024AF40[];
extern u8 D_0024AF60[];
extern u8 D_0024AF80[];
extern u8 D_0024AFA0[];
extern u8 D_0024AFC0[];
extern u8 D_0024AFE0[];
extern s32 tactical_used_cells;
extern s32 tactical_free_cells;
extern s32 D_00222B50;

/* Builds the tactical map once: empties the buckets, links all 2048 cells into the free list,
   resets the eight queries, sets up the six brushes and clears the best-cell list. Returns 0 if
   a cell cannot be reset. */
s32 tactical_map_init(void) {
    s32 i;

    if (tactical_map_ready == 0) {
        u16 none = 0x801;
        for (i = 0xFFF; i >= 0; i--) {
            tactical_buckets[i] = none;
        }
        tactical_used_cells = 0x801;
        tactical_free_cells = 0;
        for (i = 0; i < 0x800; i++) {
            if (func_L01_00572020((u16)i, 1) == 0) {
                return 0;
            }
            D_0024F120[i].unk28 = i + 1;
            D_0024F120[i].unk26 = 0x801;
            D_0024F120[i].unk2A |= 0x80;
        }
        D_0024F120[0x7FF].unk28 = 0x801;
        for (i = 0; i < 8; i++) {
            tactical_queries[i].unk8 = i;
            tactical_queries[i].unk0 = 0;
            tactical_queries[i].unk6 = 0;
            tactical_queries[i].unkC = 0xFFFF;
        }
        if (func_L01_00573B60(D_0024AF20, &D_00222B50, 0, 0.0f, 1024.0f, 1) != 0 &&
            func_L01_00573B60(D_0024AF40, &D_00222B50, 1, 1.0f, 128.0f, 1) != 0 &&
            func_L01_00573B60(D_0024AF60, &D_00222B50, 3, 0.0f, 1024.0f, 1) != 0 &&
            func_L01_00573B60(D_0024AF80, &D_00222B50, 4, 0.0f, 1024.0f, 1) != 0 &&
            func_L01_00573B60(D_0024AFA0, &D_00222B50, 5, 0.0f, 1024.0f, 0) != 0 &&
            func_L01_00573B60(D_0024AFC0, &D_00222B50, 6, 0.0f, 1024.0f, 0) != 0) {
            cell_list_clear(D_0024AFE0);
            func_L01_00573CD0();
            tactical_map_ready = 1;
            return 1;
        }
    }
    return 1;
}
