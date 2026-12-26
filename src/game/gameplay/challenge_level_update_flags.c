#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[8];
    u8 flags;
    u8 is_completed;
    u8 padA[2];
} ChallengeRecord;

typedef struct {
    ChallengeRecord challenges[64];
    u8 flags;
    u8 pad301[3];
} LevelChallengeProgress;

typedef struct {
    u8 pad0[0x14];
    s32 type;
    s32 f18;
} ChallengeDef;

extern u8 level_progress_short[];
extern void challenge_update_state(s32 arg0, s32 arg1);
extern void *challenge_def_get(s32 arg0);
extern s32 challenge_set_count(s32 arg0);
extern s32 level_get_challenge_set(s32 arg0);
extern s32 challenge_id_get(s32 arg0, s32 arg1);
extern s32 challenge_set_requirement_met(s32 arg0);
extern s32 challenge_set_is_available(s32 arg0);

/* Recomputes the flag byte of level arg0: known, unlocked, and whether all its challenges of
   each of two types have been completed. Then updates the state of each challenge of an unlocked
   level. */
void challenge_level_update_flags(s32 level) {
    LevelChallengeProgress *e;
    s32 f;

    if ((u8)challenge_set_requirement_met(level_get_challenge_set(level))) {
        ((LevelChallengeProgress *)((level - 1) % 20 * 0x304 + (s32)level_progress_short))->flags |= 1;
    }
    e = ((LevelChallengeProgress *)((level - 1) % 20 * 0x304 + (s32)level_progress_short));
    f = e->flags;
    if (!((f >> 1) & 1)) {
        if ((u8)challenge_set_is_available(level_get_challenge_set(level))) {
            e->flags |= 2;
        }
    } else if (level == 1 || level == 0x15) {
        s32 all_type0_done = 1;
        s32 all_type1_done = 1;

        s32 i = 0;
        do {
            ChallengeDef *p = challenge_def_get(challenge_id_get(level, i));
            ChallengeRecord *q = ((ChallengeRecord *)((level - 1) % 20 * 0x304 + i * 0xC + (s32)level_progress_short));
            s32 f8 = q->flags;
            if (((f8 >> 1) & 1) && p->type == 0 && q->is_completed == 0) {
                all_type0_done = 0;
                break;
            }
        } while (++i < 64);
        for (i = 0; i < 64; i++) {
            ChallengeDef *p;
            ChallengeRecord *q;
            if (!all_type0_done) {
                all_type1_done = 0;
                break;
            }
            p = challenge_def_get(challenge_id_get(level, i));
            q = ((ChallengeRecord *)(i * 0xC + (level - 1) % 20 * 0x304 + (s32)level_progress_short));
            {
                s32 f8 = q->flags;
                if (!((f8 >> 1) & 1)) {
                    continue;
                }
            }
            if (p->type == 1 && p->f18 == 0 && q->is_completed == 0) {
                all_type1_done = 0;
                break;
            }
        }
        if (all_type0_done) {
            ((LevelChallengeProgress *)((level - 1) % 20 * 0x304 + (s32)level_progress_short))->flags |= 8;
        } else {
            ((LevelChallengeProgress *)((level - 1) % 20 * 0x304 + (s32)level_progress_short))->flags &= ~8;
        }
        if (all_type1_done) {
            ((LevelChallengeProgress *)((level - 1) % 20 * 0x304 + (s32)level_progress_short))->flags |= 0x10;
        } else {
            ((LevelChallengeProgress *)((level - 1) % 20 * 0x304 + (s32)level_progress_short))->flags &= ~0x10;
        }
    } else if (!((f >> 3) & 1)) {
        s32 all_done = 1;
        s32 count = challenge_set_count(level_get_challenge_set(level));

        s32 i = 0;
        if (count > 0) {
            do {
                ChallengeDef *p = challenge_def_get(challenge_id_get(level, i));
                if (p->type == 0 && ((ChallengeRecord *)((level - 1) % 20 * 0x304 + i * 0xC + (s32)level_progress_short))->is_completed == 0) {
                    all_done = 0;
                    break;
                }
            } while (++i < count);
        }
        if (all_done) {
            ((LevelChallengeProgress *)((level - 1) % 20 * 0x304 + (s32)level_progress_short))->flags |= 8;
        }
    } else if (!((f >> 4) & 1)) {
        s32 all_done = 1;
        s32 count = challenge_set_count(level_get_challenge_set(level));

        s32 i = 0;
        if (count > 0) {
            do {
                ChallengeDef *p = challenge_def_get(challenge_id_get(level, i));
                if (p->type == 1 && p->f18 == 0 && ((ChallengeRecord *)((level - 1) % 20 * 0x304 + i * 0xC + (s32)level_progress_short))->is_completed == 0) {
                    all_done = 0;
                    break;
                }
            } while (++i < count);
        }
        if (all_done) {
            ((LevelChallengeProgress *)((level - 1) % 20 * 0x304 + (s32)level_progress_short))->flags |= 0x10;
        }
    }
    {
        s32 g = ((LevelChallengeProgress *)((level - 1) % 20 * 0x304 + (s32)level_progress_short))->flags;
        if ((g >> 1) & 1) {
        s32 count = challenge_set_count(level_get_challenge_set(level));
        s32 i;

        for (i = 0; i < count; i++) {
            challenge_update_state(level, i);
        }
        }
    }
}
