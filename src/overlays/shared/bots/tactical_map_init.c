#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x26];
    s16 unk26;
    s16 next;
    u8 flags;
    u8 pad2B[0x5];
} TacticalCell;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 step_count;
    s16 buffer_index;
    s16 unkA;
    u16 tag;
    s16 unkE;
} TacticalQuery;

extern s32 tactical_cell_clear(s32, s32);
extern void cell_list_clear(void *);
extern s32 tactical_brush_init(void *, void *, s32, f32, f32, s32);
extern void func_L01_00573CD0(void);

s32 tactical_map_ready = 0;
extern s16 tactical_buckets[0x1000];
extern TacticalCell tactical_cells[0x800];
extern TacticalQuery tactical_queries[8];
extern u8 tactical_brush_layer_0[];
extern u8 D_0024AF40[];
extern u8 tactical_brush_layer_3[];
extern u8 D_0024AF80[];
extern u8 D_0024AFA0[];
extern u8 D_0024AFC0[];
extern u8 tactical_cell_list[];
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
            if (tactical_cell_clear((u16)i, 1) == 0) {
                return 0;
            }
            tactical_cells[i].next = i + 1;
            tactical_cells[i].unk26 = 0x801;
            tactical_cells[i].flags |= 0x80;
        }
        tactical_cells[0x7FF].next = 0x801;
        for (i = 0; i < 8; i++) {
            tactical_queries[i].buffer_index = i;
            tactical_queries[i].unk0 = 0;
            tactical_queries[i].step_count = 0;
            tactical_queries[i].tag = 0xFFFF;
        }
        if (tactical_brush_init(tactical_brush_layer_0, &D_00222B50, 0, 0.0f, 1024.0f, 1) != 0 &&
            tactical_brush_init(D_0024AF40, &D_00222B50, 1, 1.0f, 128.0f, 1) != 0 &&
            tactical_brush_init(tactical_brush_layer_3, &D_00222B50, 3, 0.0f, 1024.0f, 1) != 0 &&
            tactical_brush_init(D_0024AF80, &D_00222B50, 4, 0.0f, 1024.0f, 1) != 0 &&
            tactical_brush_init(D_0024AFA0, &D_00222B50, 5, 0.0f, 1024.0f, 0) != 0 &&
            tactical_brush_init(D_0024AFC0, &D_00222B50, 6, 0.0f, 1024.0f, 0) != 0) {
            cell_list_clear(tactical_cell_list);
            func_L01_00573CD0();
            tactical_map_ready = 1;
            return 1;
        }
    }
    return 1;
}
