#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 x0;
    s32 x4;
    u8 x8;
    u8 x9;
    u8 padA[2];
    s32 xC;
    s32 x10;
} Ent;

typedef struct {
    u16 f0;
    u8 pad2[10];
} Entry_1F1480;

typedef struct {
    u8 pad0[9];
    u8 x9;
    u8 padA[2];
} Slot;

extern Ent message_candidates[];
extern Entry_1F1480 message_records[];
extern u8 level_progress[];

extern s32 func_0054C100(s32 id, s32 *out);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E40(s32);
extern s32 func_0045DFC8(s16, s16, s16, s32, f32, f32, f32, f32);
extern s32 message_request_once_after_delay(s16 arg0, s16 arg1, u32 arg2, s32 arg3);

#define SLOT(idx, o) ((Slot *)&D_001F8878[((o) - 1) % 20 * 0x304 + (idx) * 12])

/* Filters six message candidates by the progress flags they require, requests the first eligible
   one of kinds 0 to 3 in that order, or else a random one of kind 4 after a delay. In the random
   case the second argument is read from list[k] rather than random_pool[k]. */
void func_L01_00516F88(void *object)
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
        if (message_candidates[i].x0 == -1) continue;
        ok = 1;
        switch (message_candidates[i].x8) {
        case 0:
            if (message_records[message_candidates[i].x4].f0 != 0) ok = 0;
            if (message_candidates[i].xC == -1) {
                ok = 0;
            } else if (message_candidates[i].xC != 0) {
                idx = func_0054C100(message_candidates[i].xC, &o0);
                if (SLOT(idx, o0)->x9 == 0) ok = 0;
            }
            if (message_candidates[i].x10 != 0) {
                idx = func_0054C100(message_candidates[i].x10, &o1);
                if (SLOT(idx, o1)->x9 != 0) ok = 0;
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            type = message_candidates[i].x8;
            if (type != 4) {
                if (message_records[message_candidates[i].x4].f0 != 0) ok = 0;
            }
            if (type == 3) {
                if (func_00472EB8(0.0f, 1.0f) > 0.95f) ok = 0;
            }
            if (message_candidates[i].xC != 0) {
                idx = func_0054C100(message_candidates[i].xC, &o2);
                if (SLOT(idx, o2)->x9 == 0) ok = 0;
            }
            if (message_candidates[i].x10 != 0) {
                idx = func_0054C100(message_candidates[i].x10, &o3);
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
            if (message_candidates[eligible[j]].x8 == k) {
                func_0045DFC8(message_candidates[eligible[j]].x0, message_candidates[eligible[j]].x4, 3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                found = 1;
                break;
            }
        }
    }
    if (found) return;

    pool_count = 0;
    for (m = 0; m < eligible_count; m++) {
        if (message_candidates[eligible[m]].x8 == 4) {
            random_pool[pool_count++] = eligible[m];
        }
    }
    if (pool_count != 0) {
        k = func_00472E40(pool_count);
        message_request_once_after_delay(message_candidates[random_pool[k]].x0, message_candidates[eligible[k]].x4, 3, 2);
    }
}
