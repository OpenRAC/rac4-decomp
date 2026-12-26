#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"
/* PAL level 00 pointer; the pointed-to layout remains unclassified. */
extern void *mp_session;
/* The byte member is an object-representation view of the existing opaque region. */
union Type4Region20 {
    u8 bytes[0x208];
    struct {
        u8 opaque20[8];
        s32 f28;
        u8 opaque2C[8];
        s32 f34;
        u8 opaque38[0xA0];
        s32 fD8;
        u8 fDC;
        u8 opaqueDD[0x20];
        u8 fFD, fFE;
        u8 opaqueFF[0x1D];
        s32 f11C;
        u8 f120;
        u8 opaque121[3];
        s32 f124, f128;
        u8 opaque12c[0xEC];
        u32 f218;
        u8 opaque21c[0xC];
    } words;
};
typedef struct Type4 {
    s32 f0;
    u8 opaque04[8];
    u32 fC;
    s32 f10, f14;
    u8 opaque18[4];
    s32 f1C;
    union Type4Region20 region20;
    s32 f228;
    u8 pad22C[0x258 - 0x22C];
    s32 f258, f25C;
    u8 f260;
    u8 pad261[0x2D5 - 0x261];
    u8 f2D5, f2D6;
    u8 pad2D7[0x6A0 - 0x2D7];
    s32 f6A0[10];
    u8 pad6C8;
    u8 f6C9[16];
    u8 pad6D9[0x120];
    u8 slotState[10];
    u8 slotNames[10][16];
    u8 slotTeams[10];
} Type4;
typedef char Type4RegionSizeCheck[(sizeof(union Type4Region20) == 0x208) ? 1 : -1];
typedef char Type4ViewSizeCheck[(sizeof(Type4) == 0x8B0) ? 1 : -1];
extern Type4 online_session_state;

typedef struct MpIgnoreAddLobby {
    u8 busy;
    u8 pad1[7];
    s32 request_time;
    u8 padC[4];
    s32 error;
    s32 first_error;
    u8 pad18[4];
    u8 in_wait_update;
    u8 pad1D[0x47];
    char *connection;
} MpIgnoreAddLobby;

typedef struct MpIgnoreAddRequest {
    u16 header;
    u8 pad2[0x13];
    char session_key[0x13];
    s32 account_id;
    u8 pad2C[4];
} MpIgnoreAddRequest;

extern u16 mp_ignore_message_header[];
extern u8 mp_ignore_add_callback[];

char *libc_strcpy(void *, void *);
s64 timer_get_ticks(void);
long func_0012FEB0(s64, long);
s32 net_send_request_1_c2(void *, void *, s32);
void net_set_last_result(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback(void);
s32 net_request_check_timeout(MpIgnoreAddLobby *c, s32 a);
s32 mp_ignore_wait_request(u8 *st);
s32 mp_ignore_request(u8 *st);

/* Asks the server to add account id to the ignore list, waits for the reply, then refreshes the
   list. Returns 0 on failure and records error 0x42. */
s32 mp_ignore_add(u8 *ignore, s32 account_id) {
    MpIgnoreAddRequest request;
    char *name;
    MpIgnoreAddLobby *lobby;
    u8 *g;
    s32 ok;
    s32 status;

    lobby = mp_session;
    name = lobby->connection;
    request.header = mp_ignore_message_header[0];
    libc_strcpy(request.session_key, name);
    request.account_id = account_id;
    ignore[0x1C] = 1;
    lobby->busy = 1;
    lobby->request_time = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_c2(&request, mp_ignore_add_callback, 0));
    g = (u8 *)&online_session_state;
    ok = 1;
    while (ignore[0x1C] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            lobby->error = 0x42;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x42;
            }
            ok = 0;
            break;
        }
        lobby->in_wait_update = 1;
        net_run_wait_update_callback();
        lobby->in_wait_update = 0;
        if (net_request_check_timeout(lobby, 1) == 0) {
            ok = 0;
            break;
        }
    }
    lobby->busy = 0;
    ignore[0x1C] = 0;
    if (ok != 0) {
        status = *(s32 *)(ignore + 0x20);
        if (status == -0x3DD) {
            ok = 0;
        } else if (status == -0x3DC) {
            lobby->error = 0x42;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x42;
            }
        }
        if (ok != 0) {
            ok = mp_ignore_wait_request(ignore);
            if (ok != 0) {
                ok = mp_ignore_request(ignore);
            }
        }
    }
    return ok;
}
