/* cflags: @divpad */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern u8 *mp_session_pal;
typedef struct OnlineSession {
    u8 pad0[0x34];
    s32 account_id;
    u8 pad38[0x160 - 0x38];
    u8 x160[4];
    s32 x164[5];
    s32 x178;
} OnlineSession;

extern OnlineSession online_session_state_pal;
extern s32 mp_ladder_read_stats(void *, s32, s32, s32 *);
extern s32 mp_stats_mode_block_index(s32);
extern s32 mp_skill_average_rating(s32 *);
extern s32 mp_ladder_write_stats(void *, s32, s32 *);
extern void net_upload_skill_record_pal(void *, s32);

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

    ladder = *(void **)(mp_session_pal + 0x50);
    if (mp_ladder_read_stats(ladder, online_session_state_pal.account_id, 0, stats) == 0) {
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
    stats[2] = mp_skill_average_rating(stats);
    stats[10] = 0;
    written = mp_ladder_write_stats(ladder, 0, stats);
    for (j = 0; j < 5; j++) {
        online_session_state_pal.x164[j] = stats[mp_stats_mode_block_index(j)];
    }
    online_session_state_pal.x178 = stats[2];
    if (written != 0) {
        net_upload_skill_record_pal(online_session_state_pal.x160, 1);
    }
}
