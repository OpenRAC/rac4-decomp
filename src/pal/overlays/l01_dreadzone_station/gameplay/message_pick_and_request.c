#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 message_id;
    s32 record_index;
    u8 kind;
    u8 x9;
    u8 padA[2];
    s32 required_challenge;
    s32 blocking_challenge;
} MessageCandidate;

typedef struct {
    u16 f0;
    u8 pad2[10];
} MessageRecord;

typedef struct {
    u8 pad0[9];
    u8 x9;
    u8 padA[2];
} Slot;

extern MessageCandidate message_candidates[];
extern MessageRecord message_records[];
extern u8 level_progress[];

extern s32 challenge_id_get_set_index(s32 id, s32 *out);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern s32 message_request_pal(s16, s16, s16, s32, f32, f32, f32, f32);
extern s32 message_request_once_after_delay(s16 arg0, s16 arg1, u32 arg2, s32 arg3);

#define SLOT(idx, o) ((Slot *)&D_001F8878[((o) - 1) % 20 * 0x304 + (idx) * 12])

/* Filters six message candidates by the progress flags they require, requests the first eligible
   one of kinds 0 to 3 in that order, or else a random one of kind 4 after a delay. In the random
   case the second argument is read from list[k] rather than random_pool[k]. */
void message_pick_and_request(void *object)
{
    s32 eligible[8];
    s32 random_pool[8];
    s32 o0;
    s32 o1;
    s32 o2;
    s32 o3;
    s32 i;
    s32 j;
    s32 k;
    s32 eligible_count;
    s32 pool_count;
    s32 m;
    s32 ok;
    s32 found;
    s32 idx;
    s32 type;

    eligible_count = 0;
    for (i = 0; i < 6; i++) {
        if (message_candidates[i].message_id == -1) continue;
        ok = 1;
        switch (message_candidates[i].kind) {
        case 0:
            if (message_records[message_candidates[i].record_index].f0 != 0) ok = 0;
            if (message_candidates[i].required_challenge == -1) {
                ok = 0;
            } else if (message_candidates[i].required_challenge != 0) {
                idx = challenge_id_get_set_index(message_candidates[i].required_challenge, &o0);
                if (SLOT(idx, o0)->x9 == 0) ok = 0;
            }
            if (message_candidates[i].blocking_challenge != 0) {
                idx = challenge_id_get_set_index(message_candidates[i].blocking_challenge, &o1);
                if (SLOT(idx, o1)->x9 != 0) ok = 0;
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            type = message_candidates[i].kind;
            if (type != 4) {
                if (message_records[message_candidates[i].record_index].f0 != 0) ok = 0;
            }
            if (type == 3) {
                if (rand_range_pal(0.0f, 1.0f) > 0.95f) ok = 0;
            }
            if (message_candidates[i].required_challenge != 0) {
                idx = challenge_id_get_set_index(message_candidates[i].required_challenge, &o2);
                if (SLOT(idx, o2)->x9 == 0) ok = 0;
            }
            if (message_candidates[i].blocking_challenge != 0) {
                idx = challenge_id_get_set_index(message_candidates[i].blocking_challenge, &o3);
                if (SLOT(idx, o3)->x9 != 0) ok = 0;
            }
            break;
        }
        if (ok) {
            eligible[eligible_count++] = i;
        }
    }

    found = 0;
    for (k = 0; k < 4; k++) {
        for (j = 0; j < eligible_count; j++) {
            if (message_candidates[eligible[j]].kind == k) {
                message_request_pal(message_candidates[eligible[j]].message_id, message_candidates[eligible[j]].record_index, 3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                found = 1;
                break;
            }
        }
    }
    if (found) return;

    pool_count = 0;
    for (m = 0; m < eligible_count; m++) {
        if (message_candidates[eligible[m]].kind == 4) {
            random_pool[pool_count++] = eligible[m];
        }
    }
    if (pool_count != 0) {
        k = rand_below_pal(pool_count);
        message_request_once_after_delay(message_candidates[random_pool[k]].message_id, message_candidates[eligible[k]].record_index, 3, 2);
    }
}
