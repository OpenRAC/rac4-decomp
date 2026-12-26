/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

/* Initializes two render records with their per-record starting values. */
typedef struct {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 pad09[3];
    u32 f0C;
    u8 pad10[0x30];
} BeamRibbonRecord;

typedef struct DrawParameters DrawParameters;
typedef struct DrawContext DrawContext;

extern DrawContext draw_camera;
extern DrawParameters beam_ribbon_params_l01;
extern void effect_pieces_randomize_motion(DrawContext *, BeamRibbonRecord *, s32, const DrawParameters *, s32);

/* Sets up the two ribbon records of a beam, taking the first two words of each from the two
   arrays and clearing the flag byte and the word at +0xC. */
void beam_weapon_init_ribbons(BeamRibbonRecord *records, const u32 *start_values_a, const u32 *start_values_b)
{
    s32 i;

    effect_pieces_randomize_motion(&draw_camera, records, 2, &beam_ribbon_params_l01, 1);
    for (i = 0; i < 2; i++) {
        records[i].f08 = 0;
        records[i].f0C = 0;
        records[i].f00 = start_values_a[i];
        records[i].f04 = start_values_b[i];
    }
}

