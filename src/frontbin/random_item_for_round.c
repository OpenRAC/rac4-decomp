#include "common.h"
#include "names/core.h"
#include "names/frontbin.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x2F10];
    s32 pick;
} PickState;

typedef struct {
    u8 pad0[0x1BC];
    s32 seed;
} SeedState;

extern SeedState *match_setup;
extern void libc_memset(void *, s32, s32);
extern void *random_seed_set(s32);
extern s32 func_00471320(s32);

/* Draws items from the list (skipping -1) with a seeded random generator, avoiding repeats until
   all have been used, and returns the pick for round state->pick (rounds 0 to 9). */
s32 random_item_for_round(PickState *state, s32 *items, s32 itemCount)
{
    s32 candidates[64];
    s32 use_counts[64];
    s32 count = 0;
    s32 max_uses;
    s32 round;
    s32 pick;
    s32 tries;
    s32 index;
    s32 n;
    s32 i;

    libc_memset(candidates, -1, sizeof(candidates));
    libc_memset(use_counts, 0, sizeof(use_counts));
    for (n = 0; n < itemCount; n++) {
        if (items[n] != -1) {
            candidates[count++] = items[n];
        }
    }
    max_uses = 0;
    random_seed_set(match_setup->seed);
    for (round = 0; round < 10; round++) {
        pick = -1;
        while (pick == -1) {
            for (tries = 0; tries < 8; tries++) {
                i = func_00471320(count);
                if (use_counts[i] <= max_uses) {
                    pick = candidates[i];
                    use_counts[i]++;
                    break;
                }
            }
            if (pick == -1) {
                index = i;
                for (i++; i < count; i++) {
                    if (use_counts[i] <= max_uses) {
                        pick = candidates[i];
                        use_counts[i]++;
                        break;
                    }
                }
                if (pick == -1) {
                    for (i = 0; i < index; i++) {
                        if (use_counts[i] <= max_uses) {
                            pick = candidates[i];
                            use_counts[i]++;
                            break;
                        }
                    }
                }
            }
            if (pick == -1) {
                max_uses++;
                if (max_uses >= 4) {
                    break;
                }
            }
        }
        if (pick == -1) {
            i = func_00471320(count);
            pick = candidates[i];
            use_counts[i]++;
        }
        if (round == state->pick) {
            break;
        }
    }
    return pick;
}
