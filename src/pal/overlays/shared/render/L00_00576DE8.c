/* cflags: -fno-schedule-insns */
#include "pal/render_context.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u32 first_word;
    u32 second_word;
    u8 f08;
    u8 pad09[3];
    u32 f0C;
    u8 pad10[0x30];
} PalDrawRecord;

extern void effect_pieces_randomize_motion(s32, s32 *, s32, s32, s32);
extern PalDrawParameters draw_record_pair_preset;
extern PalDrawParameters D_L01_003A52C8;
extern PalDrawParameters D_003A6458;
/* Level 06 and 13 bind different presets from the existing D_003A96F0 symbol. */
extern PalDrawParameters D_L01_003A96F0;
extern PalDrawParameters D_003AB1A0;
extern PalDrawParameters hazard_emitter_piece_motion;

/* Initialize a pair of render records and apply their per-record settings. */
static inline void init_draw_pair(PalDrawRecord *records, const u32 *first, const u32 *second,
                                 const PalDrawParameters *parameters)
{
    s32 i;

    effect_pieces_randomize_motion((s32)&D_00222C28, (s32 *)records, 2, (s32)parameters, 1);
    for (i = 0; i < 2; i++) {
        records[i].f08 = 0;
        records[i].f0C = 0;
        records[i].first_word = first[i];
        records[i].second_word = second[i];
    }
}

/* Builds a pair of render records from the preset at `draw_record_pair_preset` and stores in each the
   matching word of first and second. */
void func_L00_00576DE8(void *records, void *first_words, void *second_words)
{
    init_draw_pair(records, first_words, second_words, &draw_record_pair_preset);
}

void draw_record_pair_init_pieces(PalDrawRecord *records, const u32 *first, const u32 *second)
{
    init_draw_pair(records, first, second, &D_L01_003A52C8);
}

/* Prepares two records with `effect_pieces_randomize_motion`, then fills each with the next pair of words from the
   two arrays and clears two of its fields. */
void func_L01_0043E780(PalDrawRecord *records, const u32 *first, const u32 *second)
{
    init_draw_pair(records, first, second, &D_003A6458);
}

/* Sets up the two ribbon records of a beam, taking the first two words of each from the two
   arrays and clearing the flag byte and the word at +0xC. */
void beam_weapon_init_ribbons(PalDrawRecord *records, const u32 *start_values_a, const u32 *start_values_b)
{
    init_draw_pair(records, start_values_a, start_values_b, &D_L01_003A96F0);
}

void func_L01_004CA788(PalDrawRecord *records, const u32 *first, const u32 *second)
{
    init_draw_pair(records, first, second, &D_003AB1A0);
}

/* Calls `effect_pieces_randomize_motion` with a two-entry array, then fills the two entries with x and y values
   from the two input arrays and clears their other fields. */
void hazard_emitter_pieces_init(PalDrawRecord *records, const u32 *first, const u32 *second)
{
    init_draw_pair(records, first, second, &hazard_emitter_piece_motion);
}
