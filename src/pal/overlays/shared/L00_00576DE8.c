/* cflags: -fno-schedule-insns */
#include "pal/render_context.h"

typedef struct {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 pad09[3];
    u32 f0C;
    u8 pad10[0x30];
} PalDrawRecord;

extern void func_00451A90(s32, s32 *, s32, s32, s32);
extern PalDrawParameters D_L00_004AB3F0;
extern PalDrawParameters D_L01_003A52C8;
extern PalDrawParameters D_003A6458;
/* Level 06 and 13 bind different presets from the existing D_003A96F0 symbol. */
extern PalDrawParameters D_L01_003A96F0;
extern PalDrawParameters D_003AB1A0;
extern PalDrawParameters D_003AB6A0;

/* Initialize a pair of render records and apply their per-record settings. */
static inline void init_draw_pair(PalDrawRecord *records, const u32 *first, const u32 *second,
                                 const PalDrawParameters *parameters)
{
    s32 i;

    func_00451A90((s32)&D_00222C28, (s32 *)records, 2, (s32)parameters, 1);
    for (i = 0; i < 2; i++) {
        records[i].f08 = 0;
        records[i].f0C = 0;
        records[i].f00 = first[i];
        records[i].f04 = second[i];
    }
}

void func_L00_00576DE8(void *records, void *first, void *second)
{
    init_draw_pair(records, first, second, &D_L00_004AB3F0);
}

void func_L01_00416C20(PalDrawRecord *records, const u32 *first, const u32 *second)
{
    init_draw_pair(records, first, second, &D_L01_003A52C8);
}

void func_L01_0043E780(PalDrawRecord *records, const u32 *first, const u32 *second)
{
    init_draw_pair(records, first, second, &D_003A6458);
}

void func_L01_00467D20(PalDrawRecord *records, const u32 *first, const u32 *second)
{
    init_draw_pair(records, first, second, &D_L01_003A96F0);
}

void func_L01_004CA788(PalDrawRecord *records, const u32 *first, const u32 *second)
{
    init_draw_pair(records, first, second, &D_003AB1A0);
}

void func_L01_004DF820(PalDrawRecord *records, const u32 *first, const u32 *second)
{
    init_draw_pair(records, first, second, &D_003AB6A0);
}
