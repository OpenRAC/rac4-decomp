#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern char *libc_strncpy(char *, char *, s32);
extern void func_0015A028(void);
extern void func_0015A050(void);
extern void func_0015B2C8(s32 *arg0);
extern void func_0015B4A8(void);
extern void func_0015C2E8(void);
extern void func_0015C6B0(u8 *o);
extern s32 func_0015DA28(void);
extern s32 dme_set_timeouts(s32 arg0, s32 arg1, s32 arg2);
extern s32 dme_default_join_options(void *arg0);
extern s32 dme_update(void);
extern s32 dme_configure_voice(s32 arg0, s32 arg1);
extern s32 dme_join(s32 arg0, s32 arg1);
extern s32 current_level;
/* Keep the retail gp-relative store. The strong definition is in src/core/network/0015A8B0.c. */
s8 net_time_request_pending __attribute__((weak)) = 0;

struct S {
    s32 f0;
    u8 p0[4];
    s32 f8;
    u8 p1[4];
    s32 f10;
    u8 p2[0xEA];
    u8 fFE[0x15A];
    s32 f258;
    u8 p3[4];
    u8 f260;
    u8 p4;
    u8 f262;
    u8 p5[2];
    u8 f265;
    u8 p6[0x43A];
    s32 f6A0[10];
    u8 f6C8;
    u8 p7[0x103];
    s32 f7CC[10];
    s32 f7F4;
    u8 f7F8;
};
extern struct S D_001721E0;

/* Resets the peer tracking fields and connects to the game session, running the wait callbacks
   while the state is 9 (connecting). Returns 0 on success, 1 on failure. */
s32 func_0015AA88(void) {
    s32 frame[24];
    s32 i;
    s32 r;
    s32 a;
    s32 b;
    s32 v;

    if (D_001721E0.f0 >= 10) {
        return 0;
    }
    D_001721E0.f7F8 = 0;
    D_001721E0.f6C8 = 0;
    for (i = 0; i < 10; i++) {
        D_001721E0.f6A0[i] = 0;
        D_001721E0.f7CC[i] = 0;
    }
    net_time_request_pending = 0;
    D_001721E0.f7F4 = 0;
    v = D_001721E0.f258;
    if (v == 1) {
        D_001721E0.f0 = 10;
        if (current_level == 0) {
            D_001721E0.f265 = v;
        }
        D_001721E0.f10 = 0;
        func_0015B4A8();
        return 0;
    }
    dme_configure_voice(D_001721E0.f8, 0);
    D_001721E0.f0 = 9;
    if (dme_default_join_options(frame) != 0) {
        return 1;
    }
    frame[1] = D_001721E0.f8;
    libc_strncpy((char *)(frame + 2), (char *)D_001721E0.fFE, 0xC);
    frame[5] = 3;
    frame[7] = 2;
    frame[8] = (s32)func_0015B2C8;
    frame[10] = (s32)func_0015C2E8;
    frame[12] = (s32)func_0015C6B0;
    frame[6] = 0;
    if (dme_join((s32)frame, (s32)(frame + 0x14)) != 0) {
        return 1;
    }
    func_0015A028();
    do {
        func_0015A050();
        r = dme_update();
        if (r != 0 && r != 0xC) {
            func_0015DA28();
            return 1;
        }
    } while (D_001721E0.f0 == 9);
    if (D_001721E0.f0 != 10) {
        return 1;
    }
    func_0015B4A8();
    if (D_001721E0.f262) {
        a = 0;
        b = 0;
    } else if (D_001721E0.f260) {
        a = 0x5A;
        b = 0x5A;
    } else {
        a = 0;
        b = 0x1E;
    }
    return dme_set_timeouts(D_001721E0.f8, a, b) != 0;
}
