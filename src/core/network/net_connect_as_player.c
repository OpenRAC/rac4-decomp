#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0[0x27];
} Address;

typedef struct {
    s32 f0;
    s32 f4;
    Address address;
    void (*fA4)(void);
    s32 fA8;
    void (*disconnect_callback)(void);
    s32 fB0;
    void (*fB4)(void);
    s32 fB8;
    void (*fBC)(void);
    s32 fC0;
    s32 fC4;
    s32 fC8;
    s32 fCC;
    s32 fD0;
    u8 voice_params[0x74];
    s32 port;
    u8 pad14C[0x10];
    s32 f15C;
    s32 f160;
} OpenRequest;

typedef struct {
    s32 f0;
    s32 f4;
    s32 connection;
} Reply;

typedef struct {
    u8 f0;
    u8 pad1[0xF];
} Entry;

typedef struct {
    s32 connection_stage;
    u8 pad4[4];
    s32 connection;
    u8 padC[0x24C];
    s32 local_match;
    u8 pad25C[4];
    u8 f260;
    u8 pad261[0x3E3];
    s32 f644[10];
    u8 pad66C[0x18D];
    u8 f7F9[10];
    Entry f803[10];
    u8 f8A3[10];
    s32 f8B0[10];
    u8 pad8D8[0xDA9];
    u8 f1681;
} Connection;

extern void *libc_memset(void *, s32, s32);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_begin_callback(void);
extern void net_run_wait_update_callback(void);
extern void func_0015B298(void);
extern void net_on_disconnect_done(void);
extern void func_0015B2B8(void);
extern void func_0015B2C0(void);
extern void net_player_records_reset(void);
extern u8 net_is_game_creator(void);
extern void voice_stream_params_init(void *);
extern void voice_player_set_muted(u32, u32);
extern void random_seed_set(s32);
extern s32 random_next_int(void);
extern s32 dme_connect(OpenRequest *, Reply *);
extern s32 dme_connect_status(s32 *, s32);
extern s32 dme_update(void);
extern s32 dme_default_connect_settings(OpenRequest *);

extern Connection online_session_state;
extern s32 current_level;
extern s32 D_0021DF9C;
extern s32 match_setup;

/* The processor's cycle counter. */
static __inline__ s32 cycles(void) {
    s32 count = CpuGetCount();
    CpuSyncP();
    return count;
}

/* Clears the list of players and opens a connection to the given address from a port chosen at random, then runs the
 * network until it is up: returns 0 with the state 7, or 1 with the state 8 when it failed or took 15 seconds. */
s32 net_connect_as_player(const Address *address) {
    OpenRequest open;
    Reply opened;
    s32 state;
    s32 start;
    s32 error;
    s32 i;
    s32 port;

    online_session_state.f1681 = 0;
    if (online_session_state.connection_stage >= 7) {
        return 0;
    }
    if (current_level == 0) {
        s32 player;

        net_player_records_reset();
        match_setup = 0;
        for (player = 0; player < 10; player++) {
            voice_player_set_muted(player, 1);
        }
    }
    for (i = 0; i < 10; i++) {
        online_session_state.f644[i] = -1;
        online_session_state.f7F9[i] = 0;
        online_session_state.f803[i].f0 = 0;
        online_session_state.f8A3[i] = 0xFF;
        online_session_state.f8B0[i] = -1;
    }
    if (online_session_state.local_match == 1) {
        online_session_state.connection = 0;
        online_session_state.connection_stage = 7;
        return 0;
    }
    if (online_session_state.connection_stage >= 10) {
        return 0;
    }
    D_0021DF9C = 0;
    if (net_is_game_creator() && online_session_state.f260) {
        online_session_state.connection_stage = 7;
        return 0;
    }
    online_session_state.connection_stage = 6;
    libc_memset(&open, 0, sizeof(open));
    libc_memset(&opened, 0, sizeof(opened));
    if (dme_default_connect_settings(&open) != 0) {
        return 1;
    }
    random_seed_set(cycles());
    port = random_next_int() % 500 + 0x1964;
    open.address = *address;
    open.fA4 = func_0015B298;
    open.disconnect_callback = net_on_disconnect_done;
    open.fB4 = func_0015B2B8;
    open.fBC = func_0015B2C0;
    open.f4 = 10;
    open.fC4 = 0;
    open.fC8 = 0;
    open.port = port;
    open.f15C = 0x4000;
    open.f160 = 0x4000;
    voice_stream_params_init(open.voice_params);
    state = 2;
    if (dme_connect(&open, &opened) != 0) {
        return 1;
    }
    start = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_run_wait_begin_callback();
    while (state == 2) {
        net_run_wait_update_callback();
        error = dme_update();
        if ((error != 12 && (error != 0 || (s32)func_0012FEB0(timer_get_ticks(), 0x24000) - start > 15000))
            || dme_connect_status(&state, opened.connection) != 0) {
            goto failed;
        }
    }
    if (state == 1) {
        online_session_state.connection_stage = 7;
        online_session_state.connection = opened.connection;
        return 0;
    }
failed:
    online_session_state.connection_stage = 8;
    return 1;
}
