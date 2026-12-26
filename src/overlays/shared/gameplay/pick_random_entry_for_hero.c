#include "common.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 libc_memset(void *, s32, s32);
extern void random_seed_set();
extern s32 func_L00_005E60A0(s32);
extern void *match_setup;

/* Picks a random valid entry from entries, preferring the least-used ones */
s32 pick_random_entry_for_hero(void *hero, s32 *entries, s32 entry_count) {
    s32 candidates[64];
    s32 use_counts[64];
    s32 candidate_count;
    s32 i;
    s32 idx;
    s32 tries;
    s32 max_uses;
    s32 result;
    s32 attempt;
    s32 start;

    candidate_count = 0;
    libc_memset(candidates, -1, 0x100);
    libc_memset(use_counts, 0, 0x100);
    for (i = 0; i < entry_count; i++) {
        if (entries[i] != -1) {
            candidates[candidate_count] = entries[i];
            candidate_count++;
        }
    }
    max_uses = 0;
    random_seed_set(*(s32 *)((u8 *)match_setup + 0x1BC));
    for (tries = 0; tries < 10; tries++) {
        result = -1;
        attempt = 0;
        for (;;) {
            do {
                idx = func_L00_005E60A0(candidate_count);
                if (use_counts[idx] <= max_uses) {
                    goto found;
                }
            } while (++attempt < 8);
        check:
            start = idx;
            if (result == -1) {
                for (idx = start + 1; idx < candidate_count; idx++) {
                    if (use_counts[idx] <= max_uses) {
                        result = candidates[idx];
                        use_counts[idx]++;
                        break;
                    }
                }
            }
            if (result == -1) {
                for (idx = 0; idx < start; idx++) {
                    if (use_counts[idx] <= max_uses) {
                        result = candidates[idx];
                        use_counts[idx]++;
                        break;
                    }
                }
            }
            if (result != -1) {
                goto done;
            }
            max_uses++;
            attempt = 0;
            if (max_uses >= 4) {
                break;
            }
            continue;
        found:
            result = candidates[idx];
            use_counts[idx]++;
            goto check;
        }

        idx = func_L00_005E60A0(candidate_count);
        result = candidates[idx];
        use_counts[idx]++;
    done:
        if (tries == *(s32 *)((u8 *)hero + 0x2F10)) {
            break;
        }
    }
    return result;
}
