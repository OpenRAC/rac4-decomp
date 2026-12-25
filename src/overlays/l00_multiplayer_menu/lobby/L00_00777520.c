#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

typedef struct {
    char text[0x40];
    char detail[0x20];
    s32 f60;
    s32 kind;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} MenuRequestText;

typedef struct {
    u8 x0;
    u8 pad1[7];
    s32 x8;
    u8 padC[4];
    s32 x10;
    s32 x14;
    u8 pad18[4];
    u8 x1C;
    u8 pad1D[0x47];
    char *x64;
} Ctx;

typedef struct {
    u16 x0;
    u8 pad2[0x13];
    char x15[0x13];
    s32 x28;
    s32 x2C;
    char x30[0x40];
    char x70[0x20];
    s32 x90;
    s32 x94;
    s32 x98;
    s32 x9C;
    s32 xA0;
} Req;

extern Ctx *mp_session;
extern u16 default_message_header[];
extern u8 D_0015D358[];
extern u8 D_172160[];

void *libc_memset(void *, s32, unsigned int);
char *libc_strcpy(void *, void *);
s32 func_00146D10(void);
void text_to_utf8_n_mp(char *dst, char *src, s32 n);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_4_14(void *, void *, s32);
void net_set_last_result(s32);
s32 net_get_last_result(void);
void func_0015A050(void);
s32 net_request_check_timeout(Ctx *c, s32 a);

/* Sends a request to create a channel from the given settings and waits for the reply, returning
   0 and recording a menu error on failure. Stores the new world id, or -1, in out; reply status
   -0x3CE still supplies an id. */
s32 func_L00_00777520(u8 *channels, MenuRequestText *settings, s32 *world_out) {
    Req request;
    Ctx *lobby;
    char *name;
    u8 *net;
    s32 success;
    s32 status;
    s32 error;

    lobby = mp_session;
    name = lobby->x64;
    libc_memset(&request, 0, 0xA4);
    request.x0 = default_message_header[0];
    libc_strcpy(request.x15, name);
    request.x28 = func_00146D10();
    request.x2C = settings->f60;
    request.x90 = settings->kind;
    request.x94 = settings->f68;
    request.x98 = settings->f6C;
    request.x9C = settings->f70;
    request.xA0 = settings->f74;
    text_to_utf8_n_mp(request.x30, settings->text, 0x40);
    text_to_utf8_n_mp(request.x70, settings->detail, 0x20);
    channels[0xC0] = 1;
    lobby->x0 = 1;
    lobby->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_4_14(&request, D_0015D358, 0));
    net = D_172160;
    success = 1;
    while (channels[0xC0] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(net + 0x2C4) != 0) {
            lobby->x10 = 0x4A;
            if (lobby->x14 == 0) {
                lobby->x14 = 0x4A;
            }
            success = 0;
            break;
        }
        lobby->x1C = 1;
        func_0015A050();
        lobby->x1C = 0;
        if (net_request_check_timeout(lobby, 1) == 0) {
            success = 0;
            break;
        }
    }
    lobby->x0 = 0;
    channels[0xC0] = 0;
    if (success != 0) {
        status = *(s32 *)(channels + 0xDC);
        if (status == -0x3DD) {
            error = 0x4B;
        } else if (status == 3 || status == 0) {
            goto skip;
        } else {
            if (settings->kind == 6 && status == -0x3CE) {
                goto skip;
            }
            error = 0x4A;
        }
        lobby->x10 = error;
        if (lobby->x14 == 0) {
            lobby->x14 = error;
        }
        success = 0;
    }
skip:
    if (world_out != 0) {
        if (success != 0 || *(s32 *)(channels + 0xDC) == -0x3CE) {
            *world_out = *(s32 *)(channels + 0xE0);
        } else {
            *world_out = -1;
        }
    }
    return success;
}
