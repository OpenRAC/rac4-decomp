/* cflags: -fno-schedule-insns */
#include "common.h"
#include "pal/render_context.h"
#include "names/level_01.h"

extern PalDrawContext draw_camera;
extern PalDrawParameters D_L01_003A52C8;

typedef struct {
    u32 first;
    u32 second;
    u8 zero8;
    u8 pad09[3];
    u32 zeroC;
    u8 pad10[0x30];
} DrawRecord;

extern void func_004512D0(s32, s32 *, s32, s32, s32);

/* Sets up two draw records from a shared template and gives each its own first and second word. */
void func_L01_00416028(DrawRecord *records, const u32 *first, const u32 *second)
{
    s32 n;
    func_004512D0((s32)&draw_camera, (s32 *)records, 2, (s32)&D_L01_003A52C8, 1);
    for (n = 0; n < 2; ++n) {
        records[n].zero8 = 0;
        records[n].zeroC = 0;
        records[n].first = first[n];
        records[n].second = second[n];
    }
}
