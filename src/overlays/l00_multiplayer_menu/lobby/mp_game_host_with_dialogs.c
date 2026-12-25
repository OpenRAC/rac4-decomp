#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 pad000[0x50];
    u8 f140;
    u8 pad141[0x57];
} Request;

typedef struct {
    char text[0x40];
    char detail[0x20];
    s32 length;
    s32 kind;
    s32 tail[4];
} MenuRequestText;

typedef struct {
    s32 id;
    u8 name[0x20];
} Player;

typedef struct {
    u8 pad00[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0x34 - 0x18];
    Player *player;
    u8 pad38[0x48 - 0x38];
    s32 f48;
    u8 pad4C[0x60 - 0x4C];
    u8 *flags;
    u8 pad64[4];
    u8 *server;
} Session;

typedef struct {
    u8 pad000[0x60];
    s32 f60;
    u8 pad064[0x118 - 0x64];
    s32 f118;
} Ui;

typedef struct {
    s32 id;
} Local;

typedef struct {
    u8 pad00[0xFA];
    u8 team[8];
} Slots;

typedef struct {
    u8 pad000[0x30];
    s32 f30;
    u8 pad034[0x182 - 0x34];
    u8 f182;
    u8 pad183[0x260 - 0x183];
    u8 f260;
} Config;

typedef struct {
    u8 v;
} Flag;

extern s32 libc_strlen(u8 *);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015B568(void);
extern s32 func_00161128(void);
extern s32 func_0070C410(s32);
extern s32 func_L00_005C9F50(s32 arg0);
extern void func_L00_0070AFF0(s32 arg0, s32 arg1);
extern int *func_L00_0070C368(int *arg0);
extern void func_L00_0070C3E0(int *arg0, int arg1);
extern void func_L00_0070C528(s32 *a0, s32 a1, s32 a2);
extern void func_L00_0070C9F8(s32, s32, s32);
extern s32 func_L00_0070D508(void);
extern void mp_lobby_set_game_destination(s32, s32, s32, u8 *);
extern s32 mp_menu_show_message_box(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7);
extern s32 func_L00_0076EDD8(u8 *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 func_L00_007700A8(s32 arg0, s32 arg1, char *arg2, s32 arg3, s32 arg4, s32 arg5, char *arg6);
extern s32 func_L00_00777520(u8 *st, MenuRequestText *info, s32 *out);
extern s32 func_L00_007777A8(u8 *, s32, const char *, s32);
extern s32 mp_news_check_text(u8 *arg0, u8 *arg1, s32 arg2);

extern u8 mp_chat_log_wrapped;
extern s32 mp_chat_log_next;
extern char D_00220AA0[];
extern char D_00220AB0[];
extern char D_00220AB8[];
extern char D_00220AC0[];
extern u8 D_00220A60;
extern Ui *mp_menu_manager;
extern Session *mp_session;
extern Slots *match_setup;
extern Local mp_lobby_slots[];
extern Config D_172160;
s32 D_00220A94 = -1;
s32 D_00220A98 = -1;

static inline u8 is_local(s32 id) {
    Flag r;

    r.v = id != -1 && id == mp_lobby_slots[0].id;
    return r.v;
}

static inline Config *config(void) {
    return &D_172160;
}

static inline void request_text_init(MenuRequestText *t) {
    t->length = 0xE0;
    t->kind = 8;
}

/* Creates and hosts an online game from the request: creates and joins the chat channel, creates
   the game, registers the extra local players, then answers any pending clan challenge and moves
   the party into the game. Returns whether it succeeded. */
/* Runs the request dialogs for a copied request, then registers the players and returns whether it succeeded. */
s32 mp_game_host_with_dialogs(Request *request_in) {
    Ui *ui = mp_menu_manager;
    Request request = *request_in;
    MenuRequestText info;
    int object[0x119];
    char name[0x20];
    Session *session = mp_session;
    Player *player = session->player;
    s32 server = session->f48;
    u8 *flags = session->flags;
    u8 *link = session->server;
    s32 count = ui->f60;
    s32 time = 0;
    s32 sel = -1;
    s32 result;
    s32 done;
    s32 i;
    int *obj;

    if (is_local(player->id)) {
        time = func_L00_0070D508() - count;
        sel = player->id;
    }
    info.detail[0] = 0;
    config()->f260 = 0;
    request_text_init(&info);
    info.length = 0x14;
    i = player->id;
    libc_sprintf((s8 *)info.text, (s8 *)D_00220AA0, i, (s32)func_0012FEB0(timer_get_ticks(), 0x24000));
    result = mp_news_check_text(link, (u8 *)&request, 0);
    if (result == 0) {
        s32 e = mp_session->f10;

        mp_session->f10 = 0;
        if (e == 3) {
            s32 title = func_L00_005C9F50(0x3114);
            mp_menu_show_message_box(ui, title, func_L00_005C9F50(0x3115), 4, 0, 0, 0, 0.6f);
        } else {
            s32 title = func_L00_005C9F50(0x2ED6);
            mp_menu_show_message_box(ui, title, func_L00_005C9F50(0x1189), 4, 0, 0, 0, 0.6f);
        }
    }
    if (result != 0) {
        i = 0;
        do {
            result = func_L00_00777520(flags, &info, &D_00220A94);
            if (result != 0 || D_00220A94 != -1) {
                result = 1;
                i = 1;
            } else {
                s32 title = func_L00_005C9F50(0x2ED6);
                if (mp_menu_show_message_box(ui, title, func_L00_005C9F50(0x1303), 0x18, 0, 0, 0, 0.6f) == 0x10) {
                    i = 1;
                }
            }
        } while (!i);
        if (result != 0) {
            flags[0x168] = 0;
            mp_chat_log_wrapped = 0;
            mp_chat_log_next = 0;
            do {
                result = func_L00_007777A8(flags, D_00220A94, D_00220AB0, 0);
                i = 1;
                if (result == 0) {
                    s32 title = func_L00_005C9F50(0x2ED6);
                    if (mp_menu_show_message_box(ui, title, func_L00_005C9F50(0x1305), 0x18, 0, 0, 0, 0.6f) == 8) {
                        i = 0;
                    }
                }
            } while (!i);
            if (result != 0) {
                obj = object;
                /* do-while(0): keeps the clear before the call's argument, as retail has it. */
                do {
                    done = 0;
                } while (0);
                func_L00_0070C368(obj);
                {
                    s32 handle = D_00220A94;
                    func_L00_0070C528(obj, func_0070C410(7), handle);
                }
                func_L00_0070C9F8((s32)obj, 7, (s32)&request);
                do {
                    result = func_L00_0076EDD8((u8 *)server, &request, 0, time, sel);
                    if (result != 0) {
                        D_00220A98 = func_00161128();
                        for (i = 1; i < count; i++) {
                            if ((u32)libc_strlen(player->name) < 10) {
                                libc_sprintf((s8 *)name, (s8 *)D_00220AB8, player->name, i + 1);
                            } else {
                                libc_sprintf((s8 *)name, (s8 *)D_00220AC0, player->name, i + 1);
                            }
                            func_L00_007700A8(server, i, name, config()->f30, match_setup->team[i], 0, 0);
                        }
                        config()->f182 = count >= 2;
                        done = 1;
                        func_0015B568();
                    } else {
                        s32 e = session->f14;

                        session->f14 = 0;
                        if (e == 0x35) {
                            s32 title;
                            done = 1;
                            title = func_L00_005C9F50(0x12F0);
                            mp_menu_show_message_box(ui, title, func_L00_005C9F50(0x1857), 4, 0, 0, 0, 0.6f);
                        } else {
                            s32 title = func_L00_005C9F50(0x2ED6);
                            if (mp_menu_show_message_box(ui, title, func_L00_005C9F50(0x12F0), 0x18, 0, 0, 0, 0.6f) == 0x10) {
                                done = 1;
                            }
                        }
                    }
                } while (!done);
                func_L00_0070C3E0(object, 2);
                if (result != 0) {
                    if (D_00220A60 != 0) {
                        func_L00_0070AFF0(D_00220A94, D_00220A98);
                    }
                    if (is_local(mp_session->player->id)) {
                        if (request.f140 == 0) {
                            mp_lobby_set_game_destination(D_00220A94, D_00220A98, 0, 0);
                        } else {
                            mp_lobby_set_game_destination(D_00220A94, D_00220A98, 1, &request.f140);
                        }
                    }
                    mp_menu_manager->f118 = 0x21;
                }
            }
        }
    }
    return result;
}
