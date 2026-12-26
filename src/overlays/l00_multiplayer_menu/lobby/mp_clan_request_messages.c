#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

extern char *libc_strcpy(char *, char *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_1_6c(u8 *obj, s32 arg1, s32 arg2);
extern s32 func_1ED5220(void *, void *, s32);
extern void net_forward_clan_request_messages_reply(void);
extern void net_forward_clan_request_messages_second_reply(void);
extern u16 mp_clan_request_header[];
extern u8 *mp_session;

typedef struct {
    u16 message_id;
    u8 pad2[0x13];
    char f15[0x13];
    s32 f28;
    s32 capacity;
} Type1;

typedef struct {
    u16 message_id;
    u8 pad2[0x13];
    char f15[0x13];
    s32 f28;
    s32 f2C;
    s32 capacity;
} Type2;

typedef struct {
    s32 f0;
    u8 pad4[0x2C];
    u8 f30;
    u8 pad31[0x3D7];
    u8 is_enabled;
    u8 pad409[7];
    u8 is_requesting;
    u8 pad411[3];
    s32 request_time;
    u8 pad418[4];
    s32 capacity;
} Type3;

/* Requests the clan message list when that list is enabled; a leader and a member send different
   requests. Returns 0 if the request could not be sent. C adapted from rac3-decomp's func_L39_006D0DD0. */
s32 mp_clan_request_messages(u8 *clan)
{
    Type3 *list = (Type3 *)clan;
    s32 ok = 1;
    Type1 leader_request;
    Type2 member_request;

    if (list->is_enabled != 0) {
        char *name = *(char **)(mp_session + 0x64);

        list->is_requesting = 1;
        if (list->f30 != 0) {
            leader_request.message_id = mp_clan_request_header[0];
            libc_strcpy(leader_request.f15, name);
            leader_request.f28 = 1;
            leader_request.capacity = list->capacity;
            list->request_time = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
            net_set_last_result(func_1ED5220(&leader_request, net_forward_clan_request_messages_reply, 0));
            if (net_get_last_result() != 0) {
                ok = 0;
            }
        } else {
            member_request.message_id = mp_clan_request_header[0];
            libc_strcpy(member_request.f15, name);
            member_request.f2C = 1;
            member_request.f28 = list->f0;
            member_request.capacity = list->capacity;
            list->request_time = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
            net_set_last_result(net_send_request_1_6c((u8 *)&member_request, (s32)net_forward_clan_request_messages_second_reply, 0));
            if (net_get_last_result() != 0) {
                ok = 0;
            }
        }
    }

    return ok;
}
