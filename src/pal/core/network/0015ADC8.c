#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game_data.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern void func_0015A0A8(void *);
extern void func_0015AC60();
extern void func_0015ADA0(void);
extern void net_set_last_result(s32 val);
extern s32 func_0015B558(void);
extern s32 func_0015B578(s32 arg0, void *arg1);
extern s32 func_0015B970(s32 value);
extern void func_0015BC70(void *arg0, s32 arg1);
extern void func_0015C730(void);
extern void func_0015F298(void);
extern s32 func_00161128(void);
extern u8 func_00161270(void);
extern s32 func_00161280(void);
extern u8 func_00161320(void);
extern u8 func_00161340(void);
extern void voice_chat_update(void);
extern void func_00162720(void);
extern void func_00162740(void);
extern s32 dme_update(void);
extern s32 dme_get_poll_status(s32 arg0);
extern s32 net_get_session_key(s8 *arg0);
extern s32 func_01ED6098(void);
extern s32 func_01ED6120(void);
extern s32 func_01ED6218__pal(void);
extern s32 net_send_request_1_1b(u8 *obj, s32 arg1, s32 arg2);
extern void func_0015CAF8();
extern s32 D_0010F1E0[];
extern s32 D_001170D0[];
extern s32 D_0021E298;
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 D_0021E074__pal;
extern u8 net_time_request_pending;

struct Ent {
    s32 key;
    s32 val;
};

struct Info {
    s32 size;
    struct Ent e[4];
    s32 last;
};

struct S {
    s32 f0;
    u8 p0[4];
    s32 f8;
    s32 fC;
    u8 p1[0xC];
    s32 f1C;
    u8 p2[0x140];
    u8 f160[0xB8];
    s32 f218;
    s32 f21C;
    u8 p3[5];
    u8 f225;
    u8 p4[0x2A];
    u8 f250;
    u8 p5[3];
    s32 f254;
    s32 f258;
    s32 f25C;
    u8 p6[5];
    u8 f265;
    u8 p7[0x5E];
    s32 f2C4;
    s32 f2C8;
    s32 f2CC;
    s32 f2D0;
    u8 f2D4;
    u8 p8;
    u8 f2D6;
    u8 p9[0x1A9];
    u8 f480;
    u8 p10[3];
    s32 f484;
    u8 f488;
    u8 p11[3];
    s32 f48C;
    u8 p12[0x1B0];
    s32 f640;
    u8 p13[0x5C];
    s32 f6A0[8];
    u8 p14[8];
    u8 f6C8;
    u8 f6C9[0x12B];
    s32 f7F4;
    u8 p15[0xE88];
    u8 f1680;
};
extern struct S online_session_state;

s32 D_0021E024__pal = 0;
s32 D_0021E034__pal = 0;

/* Per-frame network update once the state is 5 or more: pumps the connection, sends due reports,
   advances the millisecond clock at offset 0x218, flags a host silent for over 1200 ms and
   requests a time sync about once a second. Always returns 0. */
s32 func_0015ADC8(void) {
    struct Info info;
    s32 i;
    s32 old_time;
    s32 v1;
    s32 a1;
    s32 frame_count;
    s32 last;

    if (online_session_state.f0 < 5) {
        return 0;
    }
    {
        if (online_session_state.f1680 != 0) {
            func_0015ADA0();
            return 0;
        } else {
            if (D_0021E074__pal != 0) {
                func_0015F298();
            }
            if (D_0021E024__pal != 0) {
                D_0021E024__pal = 0;
            }
            old_time = online_session_state.f218;
            if (online_session_state.f2D4 != 0) {
                func_0015AC60();
                if (online_session_state.f2D6 != 0) {
                    net_set_last_result(func_01ED6120());
                    func_0015B558();
                } else {
                    if (func_00161340() != 0) {
                        net_set_last_result(func_01ED6218__pal());
                    } else {
                        net_set_last_result(func_01ED6098());
                    }
                    func_0015B558();
                }
                if ((func_00161270() != 0) && (func_00161128() != -1)) {
                    if ((online_session_state.f218 >= (online_session_state.f484 + 0x3A98)) || (online_session_state.f480 != 0)) {
                        func_0015B578(online_session_state.f218, online_session_state.f160);
                    }
                    if ((func_00161320() != 0) && (online_session_state.f0 >= 7) && ((online_session_state.f218 >= (online_session_state.f48C + 0x3A98)) || (online_session_state.f488 != 0))) {
                        func_0015B970(online_session_state.f218);
                    }
                } else {
                    if (online_session_state.f480 != 0) {
                        func_0015BC70(online_session_state.f160, 0);
                        online_session_state.f480 = 0;
                    }
                    func_0015C730();
                }
                if (func_00161340() != 0) {
                    func_00162720();
                    func_00161280();
                    online_session_state.f2C4 = 0;
                    info.size = 0x28;
                    dme_get_poll_status((s32)&info);
                    for (i = 0; i < 4; i++) {
                        v1 = info.e[i].val;
                        a1 = info.e[i].key;
                        if (v1 != 0) {
                            if (online_session_state.f8 == a1) {
                                online_session_state.f2C4 = v1;
                                online_session_state.f2CC = v1;
                            } else if (online_session_state.fC == a1) {
                                online_session_state.f2C4 = v1;
                                online_session_state.f2C8 = v1;
                            }
                            online_session_state.f2D0 = online_session_state.f2D0 + 1;
                        }
                    }
                    last = info.last;
                    if (last != 0) {
                        online_session_state.f2C4 = last;
                    }
                    if (online_session_state.f2C4 == 0) {
                        online_session_state.f2D0 = 0;
                    }
                    func_00162740();
                }
            } else {
                func_0015AC60();
                func_00162720();
                if ((is_online_game != 0) || (D_0021EE58 != 0)) {
                    if ((online_session_state.f25C == 0) && ((D_0021E298 <= 0) || ((u32)(D_0021E298 - 0x29) < 0x28) || (D_0021E298 == 0x1A0A) || (D_0021E298 == 0x25EC))) {
                        dme_update();
                    }
                }
                func_00162740();
            }
            if ((online_session_state.f258 == 0) && (online_session_state.f218 <= online_session_state.f21C)) {
                if (online_session_state.f640 < 0xF0) {
                    online_session_state.f640 = online_session_state.f640 + 1;
                }
            } else {
                online_session_state.f640 = online_session_state.f640 - 1;
                if (online_session_state.f640 < 0) {
                    online_session_state.f640 = 0;
                }
            }
            online_session_state.f21C = online_session_state.f218;
            if ((online_session_state.f258 != 0) || (online_session_state.f640 >= 0x79)) {
                frame_count = D_0021E034__pal + 1;
                D_0021E034__pal = frame_count;
                online_session_state.f218 = old_time + 20;
            }
            if (online_session_state.f8 != 0) {
                if (online_session_state.f0 >= 0xA) {
                    if ((online_session_state.f258 == 0) && (online_session_state.f1C >= 2) && (online_session_state.f250 == 0) &&
                        ((online_session_state.f218 - online_session_state.f6A0[*((u8 *)&online_session_state + online_session_state.f254 + 0x6C9)]) >= 0x4B1)) {
                        online_session_state.f6C8 = 1;
                    } else {
                        online_session_state.f6C8 = 0;
                    }
                    if ((online_session_state.f258 == 0) && (online_session_state.f1C >= 2) && (D_0021E298 != 0) &&
                        (online_session_state.f7F4 < (online_session_state.f218 - 0x3E8))) {
                        if (net_time_request_pending == 0) {
                            *(u8 *)&info = 0;
                            net_get_session_key((s8 *)&info + 0x15);
                            if (net_send_request_1_1b((u8 *)&info, (s32)func_0015CAF8, 0) == 0) {
                                net_time_request_pending = 1;
                            }
                        } else {
                            goto blk79;
                        }
                    } else {
blk79:
                        if ((online_session_state.f218 - 0x3E8) < online_session_state.f7F4) {
                            net_time_request_pending = 0;
                        }
                    }
                }
            }
            if (online_session_state.f265 != 0) {
                voice_chat_update();
            }
            if (online_session_state.f225 != 0) {
                func_0015A0A8(D_0010F1E0);
                func_0015A0A8(D_001170D0);
                online_session_state.f225 = 0;
            }
        }
    }
    return 0;
}
