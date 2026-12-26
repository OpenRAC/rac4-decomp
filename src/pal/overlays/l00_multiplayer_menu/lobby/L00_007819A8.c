#include "request_status.h"

#include "pal/global_002234A4.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/net.h"

typedef struct {
    u16 x00;
    u8 pad02[0x13];
    char x15[0x11];
    u8 x26[16];
} Request;

typedef struct {
    u8 pad00[0x64];
    char *x64;
} Context;

extern u16 D_00221A18[];
extern void net_forward_player_mask_change_reply(void);
extern char *libc_strcpy(char *, char *);
extern s32 net_send_request_4_25(void *, void (*callback)(void), s32);

static inline void prepare_request(Request *request)
{
    Context *context = mp_session_pal;
    char *name = context->x64;
    request->x00 = D_00221A18[0];
    libc_strcpy(request->x15, name);
}

/* Submit the set request once and mark it active. */
s32 func_L00_007819A8(u8 *object)
{
    Request request;
    s32 i;
    s32 result = 0;

    if (object[0x2F5C] == 0) {
        prepare_request(&request);
        {
            u8 *byte;
            i = 15;
            byte = (u8 *)&request + sizeof(request) - 1;
            do {
                *byte-- = 0xFF;
            } while (--i >= 0);
        }
        net_set_last_result(net_send_request_4_25(&request, net_forward_player_mask_change_reply, 0));
        object[0x2F5C] = 1;
        result = 1;
    }
    return result;
}

/* Submit the clear request when the flag is active. */
s32 func_L00_00781A48(u8 *object)
{
    Request request;
    s32 i;
    s32 result = 0;

    if (object[0x2F5C] != 0) {
        prepare_request(&request);
        {
            u8 *byte;
            i = 15;
            byte = (u8 *)&request + sizeof(request) - 1;
            do {
                *byte-- = 0;
            } while (--i >= 0);
        }
        net_set_last_result(net_send_request_4_25(&request, net_forward_player_mask_change_reply, 0));
        object[0x2F5C] = 0;
        result = 1;
    }
    return result;
}
