#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Address;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    Address address;
    u8 pad24[0x80];
    void (*fA4)(void);
    s32 fA8;
    s32 fAC;
    s32 fB0;
    void (*fB4)(void);
    s32 fB8;
    s32 fBC;
    s32 fC0;
    s32 fC4;
    s32 fC8;
    s32 fCC;
    s32 fD0;
    u8 voice_params[0x88];
    s32 f15C;
    s32 f160;
} OpenRequest;

typedef struct {
    s32 f0;
    void (*f4)(void);
    u8 pad8[0xC];
    s32 f14;
    s32 f18;
    s32 f1C;
    u8 pad20[0xC];
    s32 f2C;
    u8 voice_params[0x90];
} ListenRequest;

typedef struct {
    s32 f0;
    s32 f4;
    s32 connection;
    s32 fC;
} Reply;

typedef struct {
    s32 connection_stage;
    u8 pad4[4];
    s32 connection;
    u8 padC[0x24C];
    s32 local_match;
    u8 pad25C[0x1425];
    u8 f1681;
} Connection;

extern void libc_memset(void *, s32, s32);
extern void net_run_wait_begin_callback(void);
extern void net_run_wait_update_callback(void);
extern void func_0015B298(void);
extern void func_0015B2B8(void);
extern void voice_stream_params_init(void *);
extern s32 dme_connect(OpenRequest *, Reply *);
extern s32 dme_open_session(ListenRequest *, Reply *);
extern s32 dme_connect_status(s32 *, s32);
extern s32 dme_update(void);
extern s32 dme_default_connect_settings(OpenRequest *);
extern s32 dme_default_host_options(ListenRequest *);

extern Connection online_session_state;

/* Opens the connection to the given address, or waits for one when there is none, and runs the network until it is up:
 * returns 0 with the state 7, or 1 with the state 8 when it failed. */
s32 net_open_connection(const Address *address) {
    OpenRequest open;
    ListenRequest listen;
    Reply opened;
    Reply listened;
    s32 state;
    s32 waits;
    s32 error;

    online_session_state.f1681 = 0;
    if (online_session_state.local_match == 1) {
        online_session_state.connection = 0;
        online_session_state.connection_stage = 7;
        return 0;
    }
    if (online_session_state.connection_stage >= 10) {
        return 0;
    }
    waits = address == NULL;
    if (!waits) {
        libc_memset(&open, 0, sizeof(open));
        dme_default_connect_settings(&open);
        open.address = *address;
        open.f8 = 2;
        open.fA4 = func_0015B298;
        open.fAC = 0;
        open.fB4 = func_0015B2B8;
        open.f4 = 0x10;
        open.fBC = 0;
        open.fC4 = 0;
        open.fC8 = 0;
        open.f15C = 0x8000;
        open.f160 = 0x8000;
        voice_stream_params_init(open.voice_params);
    }
    if (waits) {
        libc_memset(&listen, 0, sizeof(listen));
        dme_default_host_options(&listen);
        listen.f2C = 0x10;
        listen.f4 = func_0015B298;
        listen.f14 = 0;
        listen.f1C = 0;
        voice_stream_params_init(listen.voice_params);
        error = dme_open_session(&listen, &listened);
    } else {
        error = dme_connect(&open, &opened);
    }
    if (error != 0) {
        return 1;
    }
    online_session_state.connection = waits ? listened.connection : opened.connection;
    net_run_wait_begin_callback();
    state = 2;
    online_session_state.connection_stage = 6;
    do {
        net_run_wait_update_callback();
        error = dme_update();
        if (error != 0 && error != 12) {
            online_session_state.connection_stage = 8;
            return 1;
        }
        if (dme_connect_status(&state, online_session_state.connection) != 0) {
            online_session_state.connection_stage = 8;
            return 1;
        }
    } while (state == 2);
    if (state != 1) {
        online_session_state.connection_stage = 8;
        return 1;
    }
    online_session_state.connection_stage = 7;
    return 0;
}
