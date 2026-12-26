#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void *challenge_def_get(s32 arg0);
extern s32 challenge_set_count(s32 arg0);
extern s32 level_get_challenge_set(s32 arg0);
extern s32 challenge_id_get(s32 arg0, s32 arg1);
extern unsigned int tip_seen_bits[];
extern s32 current_level;
extern s16 D_1DFC4A[];
extern u8 level_progress_short[];

/* Returns the index of the challenge to play next on the current level: the first unlocked
   type-0 one never completed, or -1. On levels 1 and 21 it instead returns one of the first
   eight, and for three special challenges also sets flags in `tip_seen_bits` and counts them as
   completed. */
s32 challenge_pick_next(void) {
    s32 i;
    s32 result;
    s32 count;
    s32 count_left;
    s32 special;
    u8 *progress;
    u8 *level_record;
    u8 *record;
    s32 f;

    if (current_level == 1) {
        goto L_ACC4;
    }
    if (current_level != 0x15) {
        goto L_AF70;
    }
L_ACC4:
    if (D_1DFC4A[0] == 0) {
        goto L_AF70;
    }
    level_record = (u8 *)(((current_level - 1) % 20) * 0x304 + (s32)level_progress_short);
    if (level_record[0x69] == 0) {
        goto L_AF70;
    }
    special = -1;
    i = 0;
    count = challenge_set_count(level_get_challenge_set(current_level));
    if (count > 0) {
        do {
            if (((s32 *)challenge_def_get(challenge_id_get(current_level, i)))[5] == 0) {
                progress = (u8 *)(((current_level - 1) % 20) * 0x304 + i * 0xC + (s32)level_progress_short);
                f = progress[8];
                if ((f >> 1) & 1) {
                    special = (progress[9] == 0) ? i : special;
                }
            }
            i += 1;
        } while (i < count);
    }
    if (special == 0x29) {
        goto L_ADC4;
    }
    if (special == 0x2B) {
        goto L_AE10;
    }
    if (special != 0x2C) {
        goto L_AEE8;
    }
L_ADC4:
    if (special == 0x2B) {
        goto L_AE10;
    }
    if (special >= 0x2C) {
        goto L_ADE8;
    }
    if (special == 0x29) {
        goto L_ADF8;
    }
    goto L_AEA8;
L_ADE8:
    if (special == 0x2C) {
        goto L_AE58;
    }
    goto L_AEA8;
L_ADF8:
    tip_seen_bits[4] = tip_seen_bits[4] | 0x4002;
    goto L_AE9C;
L_AE10:
    tip_seen_bits[4] = (tip_seen_bits[4] & 0xFFFEFFFF) | 0x10004;
    tip_seen_bits[3] = (tip_seen_bits[3] & 0xFBFFFFFF) | 0x04000000;
    goto L_AE9C;
L_AE58:
    tip_seen_bits[4] = (tip_seen_bits[4] & 0xFFFDFFFF) | 0x20080;
    tip_seen_bits[0] = (tip_seen_bits[0] & 0xFFF7FFFF) | 0x80000;
L_AE9C:
L_AEA8:
    progress = (u8 *)(special * 0xC + ((current_level - 1) % 20) * 0x304 + (s32)level_progress_short);
    if (progress[9] < 0xFF) {
        progress[9] += 1;
    }
L_AEE8:
    result = 0;
    i = 0;
    do {
        record = (u8 *)(((current_level - 1) % 20) * 0x304 + i * 0xC + (s32)level_progress_short);
        f = record[8];
        if ((f >> 1) & 1) {
            result = (((s32 *)challenge_def_get(challenge_id_get(1, i)))[5] == 0) ? i : result;
        }
        i += 1;
    } while (i < 8);
    return result;
L_AF70:
    i = 0;
    count_left = challenge_set_count(level_get_challenge_set(current_level));
    if (count_left > 0) {
        do {
            if (((s32 *)challenge_def_get(challenge_id_get(current_level, i)))[5] == 0) {
                progress = (u8 *)(((current_level - 1) % 20) * 0x304 + i * 0xC + (s32)level_progress_short);
                f = progress[8];
                if ((f >> 1) & 1) {
                    if (progress[9] == 0) {
                        return i;
                    }
                }
            }
            i += 1;
        } while (i < count_left);
    }
    return -1;
}
