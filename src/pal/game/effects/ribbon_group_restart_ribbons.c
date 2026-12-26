#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 value;
    u8 pad04[0x3C];
} Type1Segment;

typedef struct {
    u8 pad00[9];
    u8 kind;
    u8 point_count;
    u8 finished;
    Type1Segment points[1];
} Ribbon;

typedef struct RibbonGroup RibbonGroup;
struct RibbonGroup {
    s32 period;
    s32 phase;
    u8 pad08[4];
    s32 (*restart_callback)(RibbonGroup *state, s32 index);
    Ribbon *entries[37];
    s32 count;
    s32 startTime;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    s32 fB8;
    s32 fBC;
};

extern s32 game_frame_count;
extern void effect_pieces_randomize_motion(s32, Ribbon *, s32, s32, s32);
extern s32 rand_int(s32 a0, s32 a1);
extern void ribbon_points_spin_handles(s32, Ribbon *, s32);

/* Start each entry whose phase slot comes round, then call `ribbon_points_spin_handles` on entries whose done byte is clear. */
void ribbon_group_restart_ribbons(s32 arg0, RibbonGroup *state, s32 arg2)
{
    s32 i;
    s32 step;
    s32 now;
    s32 phase;
    Ribbon *entry;
    s32 fire;

    step = state->period / state->count;
    for (i = 0; i < state->count; i++) {
        now = game_frame_count;
        entry = state->entries[i];
        phase = (now + state->phase + i * step) % state->period;
        if (state->fAC != 0) {
            if (entry->finished != 0) {
                continue;
            }
            if (phase == 0) {
                entry->finished = 1;
            }
        } else if (phase == 0 || entry->finished != 0) {
            fire = 1;
            if (now < state->startTime + state->period && phase != 0) {
                fire = 0;
            }
            if (fire) {
                effect_pieces_randomize_motion(arg0, entry, entry->point_count, arg2, entry->kind);
                if (state->fB0 != 0 || state->fB4 != 0) {
                    entry->points[0].value = rand_int(state->fB0, state->fB4);
                }
                if (state->fB8 != 0 || state->fBC != 0) {
                    (entry->points + entry->point_count - 1)->value = rand_int(state->fB8, state->fBC);
                }
                if (state->restart_callback != NULL && state->restart_callback(state, i) == 0) {
                    entry->finished = 1;
                }
            }
        }
        if (entry->finished == 0) {
            ribbon_points_spin_handles(arg0, entry, 0);
        }
    }
}
