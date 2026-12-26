#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x250 - 0x14];
    u8 x250;
    u8 pad251[0x258 - 0x251];
    s32 x258;
} OnlineSessionState;

typedef struct {
    s32 x0;
    void *x4;
} Link;

typedef struct {
    u8 pad0[0x2F28];
    Link *net_player;
} Player;

typedef struct {
    u8 b[0xC0];
} Rec;

extern OnlineSessionState online_session_state_pal;
extern s32 *hero_count_ptr;
extern u8 *D_L00_0021E070;
extern s32 D_0021E7B4;
extern u8 game_settings[];
extern Rec local_player_create_requests[];
extern u8 local_match_setup[];

extern void copy_aligned(void *, const void *, s32);
extern Player *local_hero_get_pal(s32);
extern void net_retained_client_set(s32);
extern void net_leave_game(void);
extern void dme_update(void);
extern void net_retained_client_clear(void);

/* If the message names the local client (`online_session_state_pal` +0x10), copies each player record and the
   session settings into local buffers, runs a short sequence of network calls and points the
   players at the copies. Returns 1. Probably a host change. */
s32 func_L00_00707320(s32 a0, s32 a1, s32 a2, void *message) {
    u8 buf[16];
    u8 t;
    s32 client_index;
    s32 i;
    s32 j;
    Player *p;
    Link *l;

    copy_aligned(buf, message, 1);
    t = buf[0];
    if (t == 0xFF) {
        client_index = -1;
    } else {
        client_index = t & 0xF;
    }
    if (client_index == online_session_state_pal.f10) {
        D_0021E7B4 = 1;
        game_settings[5] = 0;
        for (j = 0; j < *hero_count_ptr; j++) {
            p = local_hero_get_pal(j);
            if (p != 0 && (l = p->net_player) != 0 && l->x4 != 0) {
                copy_aligned(&local_player_create_requests[j], l->x4, 0xC0);
            }
        }
        copy_aligned(local_match_setup, D_L00_0021E070, 0x1C4);
        D_L00_0021E070 = local_match_setup;
        net_retained_client_set(online_session_state_pal.f10);
        net_leave_game();
        dme_update();
        net_retained_client_clear();
        online_session_state_pal.x250 = online_session_state_pal.x258 = 1;
        for (i = 0; i < *hero_count_ptr; i++) {
            p = local_hero_get_pal(i);
            if (p != 0 && (l = p->net_player) != 0) {
                l->x4 = &local_player_create_requests[i];
            }
        }
    }
    return 1;
}
