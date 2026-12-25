/* cflags: @divpad */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 *mp_session;
typedef struct Prof {
    u8 pad0[0x34];
    s32 x34;
    u8 pad38[0x160 - 0x38];
    u8 x160[4];
    s32 x164[5];
    s32 x178;
} Prof;

extern Prof online_session_state;
extern s32 func_L00_00772630(void *, s32, s32, s32 *);
extern s32 mp_stats_mode_block_index(s32);
extern s32 func_L00_0077AD90(s32 *);
extern s32 func_L00_00772480(void *, s32, s32 *);
extern void func_0015BC70(void *, s32);

/* If the stats hold a marker for a match that was never finished (mode + 0x100), counts it as a
   loss and a disconnect, scales the rating down by 0.2% to 10% according to the disconnect
   percentage, and writes the stats back. */
void mp_skill_apply_disconnect_penalty(void) {
    s32 stats[100];
    void *ladder;
    s32 i;
    s32 j;
    s32 written;
    f32 disconnect_pct;
    f32 rating_scale;

    ladder = *(void **)(mp_session + 0x50);
    if (func_L00_00772630(ladder, online_session_state.x34, 0, stats) == 0) {
        return;
    }
    if (stats[10] < 0x100) {
        return;
    }
    i = mp_stats_mode_block_index(stats[10] - 0x100);
    stats[i + 2]++;
    stats[i + 3]++;
    stats[4]++;
    stats[9]++;
    stats[8]++;
    disconnect_pct = (f32)stats[9] / (f32)stats[8] * 100.0f;
    if (1.0f < disconnect_pct) {
        stats[5] = disconnect_pct;
    } else {
        stats[5] = 0;
    }
    rating_scale = 1.0f;
    if (disconnect_pct < rating_scale) {
        rating_scale = 0.998f;
    } else if (disconnect_pct < 2.0f) {
        rating_scale = 0.996f;
    } else if (disconnect_pct < 4.0f) {
        rating_scale = 0.99f;
    } else if (disconnect_pct < 10.0f) {
        rating_scale = 0.95f;
    } else {
        rating_scale = 0.9f;
    }
    stats[i] = stats[i] * rating_scale;
    stats[2] = func_L00_0077AD90(stats);
    stats[10] = 0;
    written = func_L00_00772480(ladder, 0, stats);
    for (j = 0; j < 5; j++) {
        online_session_state.x164[j] = stats[mp_stats_mode_block_index(j)];
    }
    online_session_state.x178 = stats[2];
    if (written != 0) {
        func_0015BC70(online_session_state.x160, 1);
    }
}
