#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x26];
    u16 next;
    u16 f28;
    u8 flags;
    u8 pad2B[5];
} Entry30;

typedef struct {
    s32 f0;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
    u16 fC;
    u16 fE;
} Slot10;

typedef struct {
    u8 data[0x20];
} Def20;

extern u16 tactical_buckets[];
extern Entry30 D_24F120[];
extern s32 tactical_used_cells;
extern s32 tactical_free_cells;
extern Slot10 tactical_queries[];
extern Def20 tactical_brush_layer_0;
extern Def20 D_0024B040;
extern Def20 tactical_brush_layer_3;
extern Def20 D_0024B080;
extern Def20 D_0024B0A0;
extern Def20 D_0024B0C0;
extern u8 tactical_cell_list[];
extern s32 D_00222C50[2];
s32 tactical_map_ready = 0;

extern int tactical_cell_clear(u16 index, long flag);
/* PAL passes the final flag in a3, independently of f12/f13. */
extern s32 tactical_brush_init(void *arg0, void *arg1, s32 arg2, f32 arg4, f32 arg5, s32 arg3);
extern void cell_list_clear(void *);
extern void deferred_callback_queue_reset(void);

/* Builds the tactical map once: empties the buckets, links all 2048 cells into the free list,
   resets the eight queries, sets up the six brushes and clears the best-cell list. Returns 0 if
   a cell cannot be reset. */
s32 tactical_map_init(void)
{
    s32 i;

    if (tactical_map_ready != 0) {
        return 1;
    }
    for (i = 0; i < 0x1000; i++) {
        tactical_buckets[i] = 0x801;
    }
    tactical_used_cells = 0x801;
    tactical_free_cells = 0;
    for (i = 0; i < 0x800; i++) {
        if (!tactical_cell_clear(i, 1)) {
            return 0;
        }
        D_24F120[i].f28 = i + 1;
        D_24F120[i].next = 0x801;
        D_24F120[i].flags |= 0x80;
    }
    D_24F120[0x7FF].f28 = 0x801;
    for (i = 0; i < 8; i++) {
        tactical_queries[i].f8 = i;
        tactical_queries[i].f0 = 0;
        tactical_queries[i].f6 = 0;
        tactical_queries[i].fC = 0xFFFF;
    }
    if (!tactical_brush_init(&tactical_brush_layer_0, D_00222C50, 0, 0.0f, 1024.0f, 1)) {
        return 1;
    }
    if (!tactical_brush_init(&D_0024B040, D_00222C50, 1, 1.0f, 128.0f, 1)) {
        return 1;
    }
    if (!tactical_brush_init(&tactical_brush_layer_3, D_00222C50, 3, 0.0f, 1024.0f, 1)) {
        return 1;
    }
    if (!tactical_brush_init(&D_0024B080, D_00222C50, 4, 0.0f, 1024.0f, 1)) {
        return 1;
    }
    if (!tactical_brush_init(&D_0024B0A0, D_00222C50, 5, 0.0f, 1024.0f, 0)) {
        return 1;
    }
    if (!tactical_brush_init(&D_0024B0C0, D_00222C50, 6, 0.0f, 1024.0f, 0)) {
        return 1;
    }
    cell_list_clear(tactical_cell_list);
    deferred_callback_queue_reset();
    tactical_map_ready = 1;
    return 1;
}
