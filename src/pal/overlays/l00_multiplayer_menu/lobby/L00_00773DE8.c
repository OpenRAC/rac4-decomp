#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "pal/menu_options.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"

typedef struct {
    s32 id, time;
} Timer;

typedef struct {
    u8 pad00[8];
    s32 handle;
    u8 pad0C[8];
    s32 f14;
    u8 pad18[8];
    s32 current, value, f28, mode;
    u8 pad30[12];
    s32 count;
    Timer timers[10];
    s32 id;
    u8 pad94[0x104];
    s32 option;
    u8 pad19C[0x40];
    char label[0x84];
    u8 f260;
    u8 pad261[2];
    u8 f263;
} Profile;

extern Profile D_001721E0;

typedef struct {
    u8 active;
    u8 pad01[7];
    s32 time;
    u8 pad0C[4];
    s32 error, previous;
    u8 pad18[4];
    u8 pumping;
    u8 pad1D[0x47];
    char *service;
} Session;

typedef struct {
    u16 code;
    u8 pad02[0x13];
    char service[0x13];
    s32 stamp, kind, value, option;
    u8 name[64], label[64];
    s32 fields[10];
    s32 mode;
    u8 padE4[4];
} Request;

extern u16 D_L00_002218C8[];
extern u8 *D_0021E070;
s32 D_0021DC40 = 0;
extern s32 func_L00_00774F28(u8 *);
extern void func_0015F3F0(void);
extern s32 func_L00_0070C410(s32);
extern s32 func_L00_00710610(s32, const MenuOptionValues *);
extern void *libc_memset(void *, s32, s32);
extern s32 func_00146D10(void);
extern u32 libc_strlen(const char *);
extern void text_to_utf8_n_mp(s32, s32, s32);
extern char *libc_strcpy(char *, const char *);
extern s64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);
extern void mp_game_create_reply(s32);
extern s32 net_send_request_4_2f(Request *, s32, s32);
extern void func_0015A050(void);
extern s32 net_request_check_timeout(u8 *, s32);
extern void func_00161158__pal(s32);
extern s32 func_00161128(void);
extern void func_0015B858(char *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0015B960(void);
extern s32 func_0015AA88(void);
extern s32 dme_get_time(s32, s32 *);
extern s32 func_0015B970(s32);
extern s32 func_L00_00774290(u8 *);
extern void func_00161A98(s32);
extern void func_00162760(s32);

/* Submit the selected profile options and update the menu timers. */
s32 func_L00_00773DE8(u8 *state, MenuOptionValues *values, s32 mode, s32 count, s32 id)
{
    Request req;
    s32 handle;
    Session *session;
    s32 ok, i;
    char *service;

    ok = func_L00_00774F28(state);
    if (!ok) return 0;
    func_0015F3F0();
    state[3] = 0;
    state[0x11] = 0;
    session = D_002234A4;
    service = session->service;
    D_0021DC40 = func_L00_00710610(func_L00_0070C410(5), values);
    libc_memset(&req, 0, sizeof(req));
    req.stamp = func_00146D10();
    req.option = values->f148[9];
    req.mode = D_001721E0.f263 ? 4 : 0;
    text_to_utf8_n_mp((s32)req.name, (s32)values, libc_strlen((char *)values));
    text_to_utf8_n_mp((s32)req.label, (s32)((char *)values + 0x140), libc_strlen((char *)values + 0x140));
    req.fields[2] = values->f148[12];
    req.fields[3] = values->f148[13];
    req.fields[4] = values->f148[14];
    req.fields[5] = values->f148[15];
    req.fields[6] = values->f148[16];
    req.fields[7] = values->f148[17];
    req.fields[8] = values->f148[18];
    req.fields[9] = values->f148[19];
    req.value = values->f148[7];
    req.kind = values->f148[8];
    req.fields[0] = values->f148[10];
    req.fields[1] = values->f148[11];
    libc_strcpy(req.service, service);
    req.code = D_L00_002218C8[0];
    state[1] = 1;
    session->active = 1;
    session->time = func_0012FEB0(timer_get_ticks(), 0x24000);
    if (net_send_request_4_2f(&req, (s32)mp_game_create_reply, 0)) {
        state[1] = 0;
        session->error = 50;
        if (!session->previous) session->previous = 50;
        return 0;
    }
    while (state[1]) {
        session->pumping = 1;
        func_0015A050();
        session->pumping = 0;
        if (!net_request_check_timeout((u8 *)session, 1)) {
            ok = 0;
            break;
        }
    }
    session->active = 0;
    state[1] = 0;
    if (session->error) ok = 0;
    session->error = 0;
    if (ok) {
        func_00161158__pal(1);
        ok = func_L00_00773AF8(state, func_00161128(), (char *)values + 0x140, mode, req.mode, 0, -1);
        if (ok) {
            func_0015B858((char *)values, values->f148[8], values->f148[7], values->f148[9],
                          values->f148[10], values->f148[11], values->f148[12], values->f148[13],
                          values->f148[14], values->f148[15], values->f148[16], values->f148[17],
                          values->f148[18], values->f148[19]);
            func_0015B960();
            D_001721E0.current = D_001721E0.f14;
            D_001721E0.value = values->f148[7];
            D_001721E0.mode = mode;
            D_001721E0.option = func_L00_00710610(func_L00_0070C410(3), values);
            D_001721E0.count = count;
            for (i = 0; i < count; i++) {
                D_001721E0.timers[i].id = id;
                D_001721E0.timers[i].time = (s32)func_0012FEB0(timer_get_ticks(), 0x24000) + 10000;
            }
            D_001721E0.id = id;
            libc_strcpy(D_001721E0.label, (char *)values + 0x140);
            if (D_0021E070) *(u16 *)(D_0021E070 + 0x1A4) = *(u16 *)&D_001721E0.option;
        }
    }
    if (ok && D_001721E0.f260 && func_0015AA88()) ok = 0;
    if (ok) {
        dme_get_time(D_001721E0.handle, &handle);
        ok = func_0015B970(handle);
    }
    if (!ok) func_L00_00774290(state);
    else {
        func_00161A98(6);
        func_00162760(1);
    }
    return ok;
}
