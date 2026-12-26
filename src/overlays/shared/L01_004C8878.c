#include "common.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 pad[3];
    s32 fC;
    u8 rest[0x30];
} Type1;

extern u8 draw_camera;
extern u8 D_003AB1A0[];
extern void effect_pieces_randomize_motion(u8 *, void *, s32, u8 *, s32);

/* Registers both entries of the pair table and fills their two keys. */
void func_L01_004C8878(Type1 *entry, const s32 *first, const s32 *second)
{
    s32 remaining;

    effect_pieces_randomize_motion(&draw_camera, entry, 2, D_003AB1A0, 1);
    for (remaining = 1; remaining >= 0; remaining--) {
        entry->f8 = 0;
        entry->fC = 0;
        entry->f0 = *first++;
        entry->f4 = *second++;
        entry++;
    }
}
