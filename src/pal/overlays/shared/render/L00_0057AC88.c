#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"

typedef struct {
    s32 first;
    s32 second;
    u8 zero8;
    u8 pad[3];
    s32 zeroC;
    u8 rest[0x30];
} DrawRecord;

extern s32 draw_camera;
extern u8 D_003CD4C0[];
extern void effect_pieces_randomize_motion(s32, s32 *, s32, s32, s32);

/* Initialize the two draw records used by the link display. */
void func_L00_0057AC88(DrawRecord *entry, const s32 *first, const s32 *second)
{
    s32 remaining;

    effect_pieces_randomize_motion((s32)&draw_camera, (s32 *)entry, 2, (s32)D_003CD4C0, 1);
    for (remaining = 1; remaining >= 0; remaining--) {
        entry->zero8 = 0;
        entry->zeroC = 0;
        entry->first = *first++;
        entry->second = *second++;
        entry++;
    }
}
