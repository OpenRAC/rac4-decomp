#include "common.h"
#include "names/pal/level_00.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 pad[3];
    s32 fC;
    u8 rest[0x30];
} DrawRecord;

extern s32 draw_camera;
extern u8 D_003CD4C0[];
extern void func_00451A90(s32, s32 *, s32, s32, s32);

/* Initialize the two draw records used by the link display. */
void func_L00_0057AC88(DrawRecord *entry, const s32 *first, const s32 *second)
{
    s32 remaining;

    func_00451A90((s32)&draw_camera, (s32 *)entry, 2, (s32)D_003CD4C0, 1);
    for (remaining = 1; remaining >= 0; remaining--) {
        entry->f8 = 0;
        entry->fC = 0;
        entry->f0 = *first++;
        entry->f4 = *second++;
        entry++;
    }
}
