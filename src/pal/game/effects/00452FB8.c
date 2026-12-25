#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 value;
    u8 pad04[0x3C];
} Type1Segment;

typedef struct {
    u8 pad00[9];
    u8 f09;
    u8 f0A;
    u8 f0B;
    Type1Segment f0C[1];
} Type1;

typedef struct Type2 Type2;
struct Type2 {
    s32 period;
    s32 phase;
    u8 pad08[4];
    s32 (*f0C)(Type2 *state, s32 index);
    Type1 *entries[37];
    s32 count;
    s32 startTime;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    s32 fB8;
    s32 fBC;
};

extern s32 game_frame_count;
extern void func_00451A90(s32, Type1 *, s32, s32, s32);
extern s32 rand_int(s32 a0, s32 a1);
extern void func_00451C90(s32, Type1 *, s32);

/* Start each entry whose phase slot comes round, then call func_00451C90 on entries whose done byte is clear. */
void func_00452FB8(s32 arg0, Type2 *state, s32 arg2)
{
    s32 i;
    s32 step;
    s32 now;
    s32 phase;
    Type1 *entry;
    s32 fire;

    step = state->period / state->count;
    for (i = 0; i < state->count; i++) {
        now = game_frame_count;
        entry = state->entries[i];
        phase = (now + state->phase + i * step) % state->period;
        if (state->fAC != 0) {
            if (entry->f0B != 0) {
                continue;
            }
            if (phase == 0) {
                entry->f0B = 1;
            }
        } else if (phase == 0 || entry->f0B != 0) {
            fire = 1;
            if (now < state->startTime + state->period && phase != 0) {
                fire = 0;
            }
            if (fire) {
                func_00451A90(arg0, entry, entry->f0A, arg2, entry->f09);
                if (state->fB0 != 0 || state->fB4 != 0) {
                    entry->f0C[0].value = rand_int(state->fB0, state->fB4);
                }
                if (state->fB8 != 0 || state->fBC != 0) {
                    (entry->f0C + entry->f0A - 1)->value = rand_int(state->fB8, state->fBC);
                }
                if (state->f0C != NULL && state->f0C(state, i) == 0) {
                    entry->f0B = 1;
                }
            }
        }
        if (entry->f0B == 0) {
            func_00451C90(arg0, entry, 0);
        }
    }
}
