#include "common.h"
#include "pal/mask_state.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad000[0x690];
    s16 f690[10];
    s16 f6A4[10];
    u8 pad6B8[0x3C];
    s16 f6F4[10];
    s16 f708[10];
    u8 pad71C[0xA];
    u8 f726[10];
    u8 f730[10];
} RosterStats;

typedef struct {
    u8 pad0[0x44];
    s8 f44;
    s8 f45;
    s8 f46;
    s8 f47;
    s8 f48;
    s8 f49;
} WeightedScore;

extern struct Roster match_results;

/* Returns a slot's weighted score: each of five stat counts times its weight byte, plus the rest
   of the slot's total times a sixth weight. */
s32 mp_player_weighted_score(void *unused, s32 slot)
{
    const RosterStats *stats = (const RosterStats *)&match_results;
    s32 count_a = stats->f690[slot];
    s32 count_b = stats->f726[slot];
    s32 count_c = stats->f6F4[slot];
    s32 count_d = stats->f730[slot];
    s32 count_e = stats->f708[slot];
    s32 remainder = stats->f6A4[slot] - count_a - count_b - count_c - count_d - count_e;
    const WeightedScore *weight = match_rules;
    return remainder * weight->f44 + count_a * weight->f49 + count_b * weight->f48 +
           count_c * weight->f47 + count_d * weight->f46 + count_e * weight->f45;
}
