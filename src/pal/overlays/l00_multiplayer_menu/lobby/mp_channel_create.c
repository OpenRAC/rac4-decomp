#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct PalMenuRequestText {
    char text[0x40];
    char detail[0x20];
    s32 f60;
    s32 kind;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} PalMenuRequestText;

typedef struct MpChannelCreateLobby {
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
} MpChannelCreateLobby;

typedef struct MpChannelCreateRequest {
    u16 header;
    u8 pad2[0x13];
    char session_key[0x13];
    s32 x28;
    s32 max_players;
    char name[0x40];
    char password[0x20];
    s32 channel_type;
    s32 x94;
    s32 x98;
    s32 x9C;
    s32 xA0;
} MpChannelCreateRequest;

extern u16 D_00221970[];
extern u8 mp_channel_create_callback[];

void *libc_memset(void *, s32, unsigned int);
char *libc_strcpy(void *, void *);
s32 func_00146D10(void);
void text_to_utf8_n_mp_pal(char *dst, char *src, s32 n);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_4_14(void *, void *, s32);
void net_set_last_result_pal(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback_pal(void);
s32 net_request_check_timeout_pal(MpChannelCreateLobby *c, s32 a);

/* Sends a request to create a channel from the given settings and waits for the reply, returning
   0 and recording a menu error on failure. Stores the new world id, or -1, in out; reply status
   -0x3CE still supplies an id. */
s32 mp_channel_create(u8 *channels, PalMenuRequestText *settings, s32 *world_out) {
    MpChannelCreateRequest r;
    MpChannelCreateLobby *c;
    char *name;
    u8 *g;
    s32 ok;
    s32 v;
    s32 e;

    c = mp_session_pal;
    name = c->connection;
    libc_memset(&r, 0, 0xA4);
    r.header = D_00221970[0];
    libc_strcpy(r.session_key, name);
    r.x28 = func_00146D10();
    r.max_players = settings->f60;
    r.channel_type = settings->kind;
    r.x94 = settings->f68;
    r.x98 = settings->f6C;
    r.x9C = settings->f70;
    r.xA0 = settings->f74;
    text_to_utf8_n_mp_pal(r.name, settings->text, 0x40);
    text_to_utf8_n_mp_pal(r.password, settings->detail, 0x20);
    channels[0xC0] = 1;
    c->busy = 1;
    c->request_time = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result_pal(net_send_request_4_14(&r, mp_channel_create_callback, 0));
    g = (u8 *)&online_session_state_pal;
    ok = 1;
    while (channels[0xC0] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->error = 0x4A;
            if (c->first_error == 0) {
                c->first_error = 0x4A;
            }
            ok = 0;
            break;
        }
        c->in_wait_update = 1;
        net_run_wait_update_callback_pal();
        c->in_wait_update = 0;
        if (net_request_check_timeout_pal(c, 1) == 0) {
            ok = 0;
            break;
        }
    }
    c->busy = 0;
    channels[0xC0] = 0;
    if (ok != 0) {
        v = *(s32 *)(channels + 0xDC);
        if (v == -0x3DD) {
            e = 0x4B;
        } else if (v == 3 || v == 0) {
            goto skip;
        } else {
            if (settings->kind == 6 && v == -0x3CE) {
                goto skip;
            }
            e = 0x4A;
        }
        c->error = e;
        if (c->first_error == 0) {
            c->first_error = e;
        }
        ok = 0;
    }
skip:
    if (world_out != 0) {
        if (ok != 0 || *(s32 *)(channels + 0xDC) == -0x3CE) {
            *world_out = *(s32 *)(channels + 0xE0);
        } else {
            *world_out = -1;
        }
    }
    return ok;
}

extern u32 libc_snprintf(s8 *, u32, s8 *, ...);
extern s8 mp_channel_type_1_name_format[];
extern s8 mp_channel_type_2_name_format[];
extern s8 mp_channel_type_4_name_format[];
extern s8 mp_channel_type_6_name_format[];

/* Format the request text and set its type-specific fields. Kind 1 uses an ID of at least 40. */
PalMenuRequestText *mp_channel_settings_init(PalMenuRequestText *obj, s32 kind, s32 id, s32 extra) {
    obj->f60 = 0xE0;
    obj->detail[0] = 0;

    if (kind == 1) {
        id = (s32)((u32)id - 40U);
        obj->kind = kind;

        if (id < 32) {
            obj->f68 = (s32)(1UL << id);
            obj->f6C = 0;
            obj->f70 = 0;
        } else if (id < 64) {
            obj->f68 = 0;
            obj->f6C = (s32)(1UL << (id - 32));
            obj->f70 = 0;
        }

        libc_snprintf((s8 *)obj->text, 0x40, mp_channel_type_1_name_format, (u32)id, (u32)extra);
    } else if (kind == 2) {
        obj->kind = kind;
        obj->f68 = id;
        obj->f6C = extra;
        obj->f70 = 0;
        libc_snprintf((s8 *)obj->text, 0x40, mp_channel_type_2_name_format, (u32)id, (u32)extra);
    } else if (kind == 4) {
        obj->kind = kind;
        obj->f68 = id;
        obj->f6C = 0;
        obj->f70 = 0;
        libc_snprintf((s8 *)obj->text, 0x40, mp_channel_type_4_name_format, (u32)id);
    } else if (kind == 6) {
        obj->kind = kind;
        obj->f68 = 0;
        obj->f6C = 0;
        obj->f70 = 0;
        libc_snprintf((s8 *)obj->text, 0x40, mp_channel_type_6_name_format, (u32)id);
    }

    obj->f74 = 0x20;
    return obj;
}
