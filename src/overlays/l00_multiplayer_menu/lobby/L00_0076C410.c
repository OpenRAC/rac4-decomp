#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

typedef struct {
    u8 f0;
    u8 pad1[7];
    s32 f8;
    u8 padC[0x10];
    u8 f1C;
} Type1;

typedef struct {
    u8 f0[4];
} Type2;

typedef struct {
    u16 f0;
    u8 pad2[0x16];
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[4];
    union {
        Type2 bytes;
        s32 word;
    } f2C;
    u8 pad30[4];
} Type3;

extern Type1 *mp_session;
extern u16 D_002217E0[];
typedef struct {
    u8 pad0[0x2C4];
    s32 f2C4;
} Type4;

extern Type4 D_172160[];
extern s32 D_1722A4[];

extern s32 libc_strlen(u8 *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern void func_0015CD90(void);
extern s32 net_send_request_4_28(u8 *obj, s32 arg1, s32 arg2);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);

/* Sends a clan tag request, by the given tag or, when it is empty, by the stored id, and waits
   for the reply. Returns the record at clan+0xD4 even on failure. */
u8 *func_L00_0076C410(u8 *clan, s32 clan_id, u8 *tag) {
    Type3 request;
    Type1 *menu;
    Type4 *profile;
    u8 *result;
    s32 ok;

    menu = mp_session;
    request.f20 = clan_id;
    request.f0 = D_002217E0[0];
    request.f1C = 5;
    if (tag != NULL && libc_strlen(tag) != 0) {
        if (libc_strlen((u8 *)D_1722A4) != 0) {
            request.f18 = 2;
            request.f24 = D_1722A4[0];
        } else {
            request.f18 = 1;
        }
        request.f2C.bytes = *(Type2 *)tag;
    } else {
        request.f18 = 3;
        request.f2C.word = D_1722A4[0];
    }
    clan[0xD0] = 1;
    menu->f0 = 1;
    menu->f8 = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_4_28((u8 *)&request, (s32)func_0015CD90, 0));
    profile = D_172160;
    ok = 1;
    result = clan + 0xD4;
    while (clan[0xD0] != 0) {
        if (net_get_last_result() != 0 || profile->f2C4 != 0) {
            ok = 0;
            break;
        }
        menu->f1C = 1;
        func_0015A050();
        menu->f1C = 0;
        if (net_request_check_timeout((u8 *)menu, 1) == 0) {
            ok = 0;
            break;
        }
    }
    menu->f0 = 0;
    clan[0xD0] = 0;
    /* The record's status word (+0x18) also clears the flag, which this function never returns. */
    if (ok != 0 && *(s32 *)(clan + 0xEC) != 0) {
        ok = 0;
    }
    return result;
}
