#include "request_status.h"
#include "pal/global_002234A4.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"

typedef struct {
    u8 pad[0x64];
    char *name;
} PalMenuRequestContext;

typedef struct {
    u16 operation;
    u8 pad02[0x13];
    char name[0x13];
    s32 count;
    s32 value;
} PalMenuRequest;

typedef struct {
    u8 active;
    u8 pad01[7];
    u8 pending;
    u8 pad09[3];
    s32 timestamp;
    u8 pad10[4];
    s32 value;
} PalMenuRequestSlot;

typedef struct {
    u8 pad000[0x440];
    PalMenuRequestSlot f440;
    u8 pad458[0x20];
    PalMenuRequestSlot f478;
} PalMenuRequestSlots;

#include "pal/l00_request_template.h"
char *libc_strcpy(char *, char *);
u64 timer_get_ticks(void);
u64 func_0012FEB0(u64, u64);
void net_forward_clan_request_invitations_reply(void);
void net_forward_clan_request_sent_invites_reply(void);
s32 lobby_send_request_64(u8 *, s32, s32);
s32 net_send_request_1_7a(u8 *, s32, s32);

static inline void initialize_menu_request(PalMenuRequest *request) {
    PalMenuRequestContext *context;
    char *name;

    context = mp_session_pal;
    name = context->name;
    request->operation = mp_clan_request_header[0];
    libc_strcpy(request->name, name);
}

s32 mp_clan_request_sent_invites(u8 *state) {
    PalMenuRequestSlots *slots = (PalMenuRequestSlots *)state;
    PalMenuRequest request;
    s32 ok;

    ok = 1;
    if (slots->f440.active != 0) {
        initialize_menu_request(&request);
        slots->f440.pending = 1;
        request.count = 1;
        request.value = slots->f440.value;
        slots->f440.timestamp = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
        net_set_last_result(net_send_request_1_7a((u8 *)&request, (s32)net_forward_clan_request_sent_invites_reply, 0));
        if (net_set_last_result_pal() != 0) {
            ok = 0;
        }
    }
    return ok;
}

s32 mp_clan_request_invitations(u8 *state) {
    PalMenuRequestSlots *slots = (PalMenuRequestSlots *)state;
    PalMenuRequest request;
    s32 ok;

    ok = 1;
    if (slots->f478.active != 0) {
        initialize_menu_request(&request);
        slots->f478.pending = 1;
        request.count = 1;
        request.value = slots->f478.value;
        slots->f478.timestamp = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
        net_set_last_result(lobby_send_request_64((u8 *)&request, (s32)net_forward_clan_request_invitations_reply, 0));
        if (net_set_last_result_pal() != 0) {
            ok = 0;
        }
    }
    return ok;
}
