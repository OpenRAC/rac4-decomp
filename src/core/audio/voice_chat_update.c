#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 state;
    u8 pad4[4];
    s32 primary;
    s32 secondary;
    s32 local;
    u8 pad14[0x225 - 0x14];
    u8 flush;
    u8 pad226[0x250 - 0x226];
    u8 host;
    s32 slot;
    s32 offline;
    u8 pad25C[0x7F8 - 0x25C];
    u8 kind;
} Profile;

typedef struct {
    s32 state;
    s32 active;
    s32 id;
    s32 arg;
    s32 ticks;
    s32 channel;
} Stream;

typedef struct {
    u8 pad[0x104];
    u8 peers[10];
    u8 rest[0x1AC - 0x10E];
    u16 mask;
} Peers;

extern Profile online_session_state;
extern Stream D_002120D0;
extern s32 voice_player_sounds[];
extern u8 D_0021DC00[];
extern s32 D_0021DBDC;
extern Peers *match_setup;
extern s32 D_0021DF60;
extern s32 D_0021E054;
extern s32 voice_playback_queued_us;
extern u8 D_0021B2D0[6][320];

s32 D_0021E098 = 0;
s32 D_0021E09C = 0;
s32 D_0021E0A0 = 6;
void *D_0021E0A4 = NULL;
s32 D_0021E0AC = 0;
s32 *D_0021E0B0 = NULL;
s32 D_0021E0C0 = 0;
s32 D_0021E0C4 = 0;
s32 D_0021E0C8 = 0;
u8 D_0021E0CC = 0;
s32 D_0021E0D0 = -1;
extern s32 D_0021DC10;

extern s32 func_00161448(void);
extern s32 func_001614C0(s32 *);
extern s32 voice_headset_is_open(void);
extern s32 func_00162908(s32);
extern s32 func_00162D60(void);
extern s32 func_00162DC0(void *, u8 *);
extern s32 voice_playback_next_block(void);
extern void func_00163300(void);
extern s32 func_00163290(s32);
extern void func_00161CF0(void);
extern s32 dme_get_stream(s32, s32, s32);
extern s32 dme_get_voice_status(s32, s32);
extern s32 dme_stop_stream(s32, s32);
extern s32 dme_my_index(s32, s32);
extern s32 dme_get_local_time(s32 *);
extern s32 dme_send_app(s32, s32, s32, s32, s32, void *);

extern s32 *hero_count_ptr;

/* Per-frame voice chat update: starts or stops transmission depending on whether anyone else can
   hear, decodes received speech into the playback ring, services the headset and about every 60
   ticks reports whether the headset is open. */
void voice_chat_update(void)
{
    s32 id;
    s32 message;
    s32 status;
    s32 connection;
    s32 primary = 1;
    s32 idx;
    s32 i;
    s32 ready;
    u8 *block;
    void *destination;

    connection = online_session_state.primary;
    if (!connection) {
        connection = online_session_state.secondary;
        primary = 0;
        if (!connection)
            return;
    }
    D_0021E098++;
    D_002120D0.active = 0;
    func_00161448();
    dme_get_stream(connection, D_002120D0.channel, (s32)D_0021DC00);
    dme_get_voice_status(connection, (s32)&D_0021DC10);
    if (!D_0021E0C0)
        func_001614C0(&D_0021E0C0);
    if (primary) {
        s32 found;
        s32 i;
        Peers *peers = match_setup;
        found = 0;
        for (i = 0; !found && i < 10; i++) {
            if (peers && peers->peers[i] != 255 && peers->peers[i] != online_session_state.local)
                found = 1;
        }
        if (!found)
            D_0021E09C = 0;
    } else {
        s32 found;
        s32 i;
        dme_my_index((s32)&id, online_session_state.secondary);
        id = func_00162908(id);
        found = 0;
        for (i = 0; !found && i < D_0021E0AC; i++) {
            if (D_0021E0B0[i] != -1 && D_0021E0B0[i] != id)
                found = 1;
        }
        if (!found)
            D_0021E09C = 0;
    }
    if (D_0021E09C && D_0021E0C0 && voice_headset_is_open())
        ready = 1;
    else
        ready = 0;
    if (!D_0021E0CC) {
        if (ready) {
            if (!D_002120D0.state && D_0021DC10 == 1 && voice_headset_is_open())
                D_002120D0.state = 2;
        } else {
            goto reset;
        }
    } else if (ready) {
        if (D_0021E0C0 == 1 && D_002120D0.state == 2) {
            dme_get_local_time(&D_0021E0C4);
            D_002120D0.state = 1;
        }
    } else if (D_002120D0.state == 1) {
        dme_stop_stream(connection, D_002120D0.id);
        D_002120D0.ticks = 0;
        D_002120D0.state = 0;
        D_0021E0C4 = 0;
    } else if (D_002120D0.state == 2) {
        D_002120D0.ticks = 0;
        D_002120D0.state = 0;
        D_0021E0C4 = 0;
    }
    goto update;
reset:
    if (D_002120D0.state) {
        D_002120D0.ticks = 0;
        D_002120D0.state = 0;
        D_0021E0C4 = 0;
    }
update:
    dme_get_local_time(&D_0021E0C8);
    if (D_0021E098 % 30 == 0 && D_002120D0.state == 1)
        D_002120D0.ticks++;
    D_0021E0CC = ready;
    if ((D_0021E0D0 != D_0021E054 || D_0021DF60 == 30 || *hero_count_ptr >= 2) && voice_playback_queued_us < 120000 && func_00162D60()) {
        block = D_0021B2D0[6 - D_0021E0A0];
        D_0021E0D0 = D_0021E054;
        idx = 1;
        do {
            --idx;
            func_00162DC0(D_0021E0A4, block);
            if (--D_0021E0A0 == 0)
                goto complete;
        } while (idx);
        goto flush;
complete:
        {
            destination = (void *)voice_playback_next_block();
            if (destination) {
                __builtin_memcpy(destination, D_0021B2D0, sizeof(D_0021B2D0));
                D_0021E0A0 = 6;
            }
        }
flush:
        online_session_state.flush = 1;
    }
    func_00163300();
    for (i = 0; i < 10; i++) {
        if (voice_player_sounds[i] != -1 && func_00163290(voice_player_sounds[i]) == 1)
            voice_player_sounds[i] = -1;
    }
    func_00161CF0();
    if (primary && D_0021E054 % 60 == 0) {
        status = voice_headset_is_open();
        if (online_session_state.host) {
            Peers *peers = match_setup;
            if (peers) {
                s32 mask = 1 << online_session_state.slot;
                if (status)
                    peers->mask |= mask;
                else
                    peers->mask &= ~mask;
            }
        } else if (online_session_state.state >= 10) {
            message = status;
            if (online_session_state.offline)
                return;
            dme_send_app(online_session_state.kind | 0x50, connection, online_session_state.slot, D_0021DBDC, 4, &message);
        }
    }
}
