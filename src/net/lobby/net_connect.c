/* cflags: @ee296 -O2 -G0 */
#include "net_transfer.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 base_params[0x9C];
    void (*status_callback)(void);
    u8 unkA8[0xC];
    s32 unkB4;
    u8 unkB8[4];
    s32 unkBC;
    u8 unkC0[0x14];
    u8 settings_block[0x70];
    u8 unk144[0x10];
    s32 unk154;
    s32 unk158;
    u8 unk15C[0x14];
    u8 connection_out[8];
    s32 connection_id;
} ConnectConfig;

typedef struct {
    u8 pad0[0x9C];
    u8 buf9C[0x70];
    s32 unk10C;
    s32 connection_callback;
    s32 unk114;
    s32 unk118;
} ConnectParams;

extern s32 net_lobby_state[];
extern s32 net_lobby_connection[];
extern s32 net_transport_error[];
extern s32 libc_memcpy(u8 *, u8 *, s32);
extern s32 dme_connect(void *, void *);
extern void net_on_connection_status(void);
extern void net_set_connection_callback(s32, s32);
extern void net_clear_connection_callback(s32, s32);

/* Starts a server connection from the given parameters, with the connection callback when one is
   set. Returns 23 without a callback, -15 when the library is not ready, -17 when already
   connected and -2 when the connect fails; the result pair receives the connection id and error. */
s32 net_connect(ConnectParams *params, s32 *result, s32 user_data)
{
    ConnectConfig config;
    s32 error;

    if (params->connection_callback == 0) {
        return 0x17;
    }
    if (net_lobby_state[0] != 1) {
        result[0] = 0;
        result[1] = -0xF;
        return -0xF;
    }
    if (net_lobby_connection[0] != 0) {
        result[0] = 0;
        result[1] = -0x11;
        return -0x11;
    }
    dme_default_connect_settings((u8 *)&config);
    libc_memcpy(config.base_params, (u8 *)params, 0x9C);
    config.unk4 = params->unk10C;
    if (params->connection_callback != 0) {
        net_set_connection_callback(params->connection_callback, user_data);
        config.status_callback = net_on_connection_status;
    } else {
        net_set_connection_callback(0, 0);
    }
    config.unkB4 = params->unk114;
    config.unkBC = params->unk118;
    libc_memcpy(config.settings_block, params->buf9C, 0x70);
    config.unk158 = 0;
    config.unk154 = 0;
    error = dme_connect(&config, config.connection_out);
    if (error != 0) {
        net_transport_error[0] = error;
        result[0] = config.connection_id;
        result[1] = -2;
        net_clear_connection_callback(-2, error);
        return -2;
    }
    result[1] = 0;
    result[0] = config.connection_id;
    return error;
}
