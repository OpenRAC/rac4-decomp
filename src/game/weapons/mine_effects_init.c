#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 pad[3];
    s32 fC;
    u8 rest[0x30];
} Type1;

extern u8 D_00221288;
extern u8 mine_link_ribbon_style[];
extern void effect_pieces_randomize_motion(u8 *, void *, s32, u8 *, s32);

/* Registers the two 0x40-byte effect records at entry and gives them their first words from the
   arrays first and second. */
void mine_effects_init(Type1 *records, const s32 *words0, const s32 *words1)
{
    s32 remaining;

    effect_pieces_randomize_motion(&D_00221288, records, 2, mine_link_ribbon_style, 1);
    for (remaining = 1; remaining >= 0; remaining--) {
        records->f8 = 0;
        records->fC = 0;
        records->f0 = *words0++;
        records->f4 = *words1++;
        records++;
    }
}
