#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/net.h"

typedef struct Ctx {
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
    void *x68;
} Ctx;

typedef struct Req {
    u16 x0;
    u8 pad2[0x13];
    char x15[0x13];
    s32 x28;
    char x2C[0x20];
    char x4C[0x20];
    u8 pad6C[0x4];
} Req;

extern u16 mp_account_message_id[];
extern u8 D_0015CB98[];

s32 func_L00_00780F40(void *, char *, s32);
char *libc_strcpy(void *, void *);
void func_L00_005C2930(char *dst, char *src, s32 n);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_09(void *, void *, s32);
void func_0015B558(s32);
s32 net_get_last_result(void);
void func_0015A080(void);
s32 func_L00_00779A28(Ctx *c, s32 a);

/* Checks the name and password characters (error 3 if bad), sends an account request with both
   and pumps the network until the reply; returns 1 on success, otherwise sets the lobby error
   (0xC, or 0xE for status -999). */
s32 func_L00_0076A2C0(u8 *account, char *username, char *password) {
    Req request;
    Ctx *lobby;
    void *p;
    u8 *net;
    s32 success;
    s32 status;
    s32 e;

    lobby = D_002234A4;
    p = lobby->x68;
    if (func_L00_00780F40(p, username, 0) == 0 || func_L00_00780F40(p, password, 0) == 0) {
        lobby->x10 = 3;
        if (lobby->x14 == 0) {
            lobby->x14 = 3;
        }
        return 0;
    }
    request.x0 = mp_account_message_id[0];
    libc_strcpy(request.x15, lobby->x64);
    request.x28 = 1;
    func_L00_005C2930(request.x2C, username, 0x20);
    func_L00_005C2930(request.x4C, password, 0x20);
    account[0x29] = 1;
    lobby->x0 = 1;
    lobby->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    func_0015B558(net_send_request_1_09(&request, D_0015CB98, 0));
    net = (u8 *)&D_001721E0;
    success = 1;
    while (account[0x29] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(net + 0x2C4) != 0) {
            lobby->x10 = 0xC;
            if (lobby->x14 == 0) {
                lobby->x14 = 0xC;
            }
            success = 0;
            break;
        }
        lobby->x1C = 1;
        func_0015A080();
        lobby->x1C = 0;
        if (func_L00_00779A28(lobby, 1) == 0) {
            success = 0;
            break;
        }
    }
    lobby->x0 = 0;
    account[0x29] = 0;
    if (success != 0) {
        status = *(s32 *)(account + 0x48);
        if (status != 0) {
            if (status == -0x3E7) {
                lobby->x10 = 0xE;
                if (lobby->x14 == 0) {
                    lobby->x14 = 0xE;
                }
            } else {
                lobby->x10 = 0xC;
                if (lobby->x14 == 0) {
                    lobby->x14 = 0xC;
                }
            }
            success = 0;
        }
    }
    if (success != 0) {
        lobby->x10 = 0;
        lobby->x14 = 0;
    }
    return success;
}
