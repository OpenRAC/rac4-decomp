#include "common.h"
#include "pal/global_002234A4.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Blob {
    s32 w[0x40];
} Blob;

typedef struct PlayerEntry {
    char name[0x20];
    s32 player_id;
    Blob data;
} PlayerEntry;

typedef struct PlayerList {
    PlayerEntry e[10];
} PlayerList;

typedef struct MpGamePlayerList {
    u8 pad0[0x11];
    u8 players_ready;
    u8 players_pending;
    u8 pad13[0x18 - 0x13];
    s32 x18;
    s32 x1C;
    u8 pad20[0x428 - 0x20];
    s32 savedCount;
    PlayerList saved;
    s32 count;
    PlayerList cur;
} MpGamePlayerList;

typedef struct Lobby {
    u8 pad0[0x10];
    s32 error;
    s32 first_error;
    u8 pad18[0x48 - 0x18];
    MpGamePlayerList *state;
} Lobby;

typedef struct MpGamePlayerReply {
    u8 pad0[0x18];
    s32 status;
    s32 player_id;
    char name[0x20];
    Blob data;
    s32 x140;
    u8 last;
} MpGamePlayerReply;

extern void text_to_utf8_n_mp(s32, s32, s32);

// Network reply callback on `mp_session_pal`->state: status 0 appends an entry (count +0xF94, entries +0xF98) and, when the flag at +0x144 is 1, copies the list to +0x42C; status 1 sets +0x11, copies +0x1C to +0x18 and clears the saved count; -0x3DF/-0x3D1 store result 0x3F, other negative statuses 0x39.
void mp_game_receive_player(MpGamePlayerReply *reply) {
    Lobby *lobby = mp_session_pal;
    MpGamePlayerList *game = lobby->state;
    s32 status = reply->status;
    PlayerEntry *player;

    if (status == 0) {
        player = &game->cur.e[game->count++];
        player->player_id = reply->player_id;
        text_to_utf8_n_mp((s32)player, (s32)reply->name, 0x20);
        player->data = reply->data;
        if (reply->last == 1) {
            game->saved = game->cur;
            game->players_ready = 1;
            game->savedCount = game->count;
            game->x18 = game->x1C;
            game->players_pending = 0;
        }
    } else if (status == 1) {
        game->players_ready = 1;
        game->x18 = game->x1C;
        game->players_pending = 0;
        game->savedCount = 0;
    } else {
        if (status == -0x3DF || status == -0x3D1) {
            game->players_ready = 0;
            status = 0x3F;
        } else if (status < 0) {
            game->players_ready = 0;
            status = 0x39;
        } else {
            return;
        }
        game->players_pending = 0;
        game->savedCount = 0;
        lobby->error = status;
        if (lobby->first_error == 0) {
            lobby->first_error = status;
        }
    }
}
