/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 client_index;
    u8 pad14[0x250 - 0x14];
    u8 active;
    u8 pad251[7];
    s32 mode;
    u8 pad25C[0x1606 - 0x25C];
    s16 limitA, limitB;
} Profile;

typedef struct {
    u8 pad0[4];
    void *record;
} State;

typedef struct {
    u8 pad0[0x2F28];
    State *state;
    u8 pad2F2C[0x34];
    f32 timerB, timerA;
    u8 pad2F68[0x288];
} Player;

typedef struct { u8 bytes[0xC0]; } Record;

extern s32 *hero_count_ptr;
extern Player local_heroes[];
extern Profile online_session_state_pal[];
extern s32 net_idle_timeout_reached;
extern u8 D_00171DBD[];
extern Record local_player_create_requests[];
extern u8 *D_L00_0021E070;
extern u8 local_match_setup[];
extern s32 hero_net_is_responsive(void *);
extern Player *local_hero_get_pal(s32);
extern void copy_aligned(void *, const void *, s32);
extern void net_retained_client_set(s32);
extern void net_leave_game(void);
extern s32 dme_update(void);
extern u8 net_retained_client_clear(void);

/* Update the two inactivity timers and preserve the player records across a mode change. */
void net_update_idle_timeout(void)
{
    Player *p = local_heroes;
    Player *player;
    s32 i;

    if (*hero_count_ptr <= 0)
        return;
    do {
        if (!hero_net_is_responsive(p)) {
            p->timerA += 0.02f;
            p->timerB += 0.02f;
        } else {
            p->timerA -= 0.002f;
            p->timerB -= 0.018f;
            p->timerA = p->timerA > 0.0f ? p->timerA : 0.0f;
            p->timerB = p->timerB > 0.0f ? p->timerB : 0.0f;
        }
        if (p->timerA > online_session_state_pal[0].limitA || p->timerB > online_session_state_pal[0].limitB) {
            p->timerA = 0.0f;
            p->timerB = 0.0f;
            net_idle_timeout_reached = 1;
            D_00171DBD[0] = 0;
            for (i = 0; i < *hero_count_ptr; i++) {
                player = local_hero_get_pal(i);
                if (player && player->state && player->state->record)
                    copy_aligned(&local_player_create_requests[i], player->state->record, sizeof(Record));
            }
            copy_aligned(local_match_setup, D_L00_0021E070, 0x1C4);
            D_L00_0021E070 = local_match_setup;
            net_retained_client_set(online_session_state_pal[0].client_index);
            net_leave_game();
            dme_update();
            net_retained_client_clear();
            online_session_state_pal[0].active = online_session_state_pal[0].mode = 1;
            for (i = 0; i < *hero_count_ptr; i++) {
                player = local_hero_get_pal(i);
                if (player && player->state)
                    player->state->record = &local_player_create_requests[i];
            }
        }
    } while (0);
}
