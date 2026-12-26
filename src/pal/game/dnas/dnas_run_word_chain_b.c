/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef s32 (*Transform)(u32 *, u32 *, u32 *, s32, const u32 *);
extern Transform dnas_word_chain_b_steps[8];
extern Transform D_L00_004A2FF0[8];
extern u32 dnas_make_chain_schedule_code(s32);

static inline s32 apply_transforms(s32 inverse, u32 *start, u32 *end, u32 *base, s32 operations, s32 limit, const u32 *entries) {
    s32 i = 0;
    s32 code = dnas_make_chain_schedule_code(operations);
    s32 count = (u32)code >> 28;

    for (; i < count; i++) {
        s32 slot = (code >> (i * 4)) & 15;
        if (inverse) {
            dnas_word_chain_b_steps[slot](start, end, base, limit, entries);
        } else {
            D_L00_004A2FF0[slot](start, end, base, limit, entries);
        }
    }
    return 0;
}

/* Normalizes the chain code, then runs the word transforms it names over [start, end): the top
   nibble is how many, and the lower nibbles pick each one from a handler table, lowest first.
   Returns 0. */
s32 dnas_run_word_chain_b(u32 *start, u32 *end, u32 *base, s32 operations, s32 limit, const u32 *entries) {
    return apply_transforms(1, start, end, base, operations, limit, entries);
}
