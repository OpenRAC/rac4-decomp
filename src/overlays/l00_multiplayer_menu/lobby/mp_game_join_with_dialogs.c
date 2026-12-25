#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 id;
    u8 name[0x20];
} Player;

typedef struct {
    u8 pad00[0x18];
    s32 f18;
} Status;

typedef struct {
    u8 pad00[0x28];
    Status status;
} Server;

typedef struct {
    u8 pad00[0x14];
    s32 f14;
    u8 pad18[0x34 - 0x18];
    Player *player;
    u8 pad38[4];
    Player *owner;
    u8 pad40[8];
    Server *f48;
    u8 pad4C[0x60 - 0x4C];
    s32 *room;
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
    u8 pad000[0xB8];
    u8 fB8;
    u8 padB9[0x263 - 0xB9];
    u8 f263;
    u8 pad264[0x638 - 0x264];
    s32 f638;
} Config;

typedef struct {
    u8 v;
} Flag;

extern s32 libc_strlen(char *);
extern char *libc_strcpy(char *, char *);
extern char *text_get(s32);
extern s32 mp_lobby_slot_find(s32);
extern int *func_L00_0070C368(int *);
extern void func_L00_0070C3E0(int *, int);
extern s32 func_L00_0070C410(s32);
extern s32 func_L00_0070C538(int *, s32);
extern void func_L00_0070C8C0(int *, void *);
extern s32 func_L00_0070D508(void);
extern void mp_lobby_set_game_destination(s32, s32, s32, char *);
extern s32 mp_menu_show_message_box(Ui *, char *, char *, s32, s32, s32, s32, f32);
extern s32 func_L00_00719B80(Ui *, char *, char *, s32, s32, s32, s32, s32, s32);
extern void func_L00_007647B0(s32);
extern s32 func_L00_0076EAE8(Server *, s32, char *, s32, s32, s32, s32);
extern void *func_L00_0076F548(Server *);
extern s32 func_L00_007777A8(s32 *, s32, const char *, s32);

extern u8 mp_chat_log_wrapped;
extern s32 mp_chat_log_next;
extern char D_00220AB0[];
extern Ui *mp_menu_manager;
extern Session *mp_session;
extern Local mp_lobby_slots[];
extern Config online_session_state;
s32 D_00220A94 __attribute__((weak)) = -1;
s32 D_00220A98 __attribute__((weak)) = -1;

static inline u8 is_local(s32 id)
{
    Flag r;

    r.v = id != -1 && id == mp_lobby_slots[0].id;
    return r.v;
}

static inline s32 is_valid(s32 id)
{
    s32 valid = 0;

    if (id != -1) {
        valid = 1;
    }
    return valid;
}

static inline u8 is_known(s32 id)
{
    s32 known;

    if (id == -1) {
        known = is_valid(mp_lobby_slots[0].id);
    } else {
        known = is_valid(mp_lobby_slot_find(id));
    }
    return known;
}

static inline Config *config(void)
{
    return &online_session_state;
}

static inline s32 setting(int *object, s32 key)
{
    return func_L00_0070C538(object, func_L00_0070C410(key));
}

/* Joins the game at the given channel and game id, asking for a password when the game needs one
   (a known password can be passed, and no_prompts forbids questions), reporting each refusal. Returns
   whether the game was entered. */
/* Join the game channel_id at place game_id: ask for its password when it needs one (password is a password already
 * known, no_prompts forbids questions), report every refusal, and return whether the game was entered.
 * The do { } while (0) round the last retry ends in front of the store of the game's number: the disc has
 * a barrier of the scheduler there, and the loop's own label is where its alignment falls on the disc. */
s32 mp_game_join_with_dialogs(s32 channel_id, s32 game_id, char *password, s32 no_prompts)
{
    int object[0x119];
    char text[0x10];
    Ui *ui = mp_menu_manager;
    Session *session = mp_session;
    Server *server = session->f48;
    Player *player = session->player;
    s32 *room = session->room;
    Status *status;
    void *request = func_L00_0076F548(server);
    s32 result;
    s32 done;
    s32 friends;
    s32 locked;
    s32 owner;
    s32 time;
    s32 sel;
    s32 guest;
    s32 mode;
    s32 count;
    Flag mine;
    s32 none;

    if (request == 0) {
        mp_menu_show_message_box(ui, D_00220AB0, text_get(0x131F), 4, 0, 0, 0, 0.6f);
        return 0;
    }
    func_L00_0070C368(object);
    func_L00_0070C8C0(object, request);
    if (setting(object, 0x44) == 1) {
        mp_menu_show_message_box(ui, D_00220AB0, text_get(0x12F4), 4, 0, 0, 0, 0.6f);
        func_L00_0070C3E0(object, 2);
        return 0;
    }
    result = 1;
    friends = setting(object, 0x3A) == 1;
    time = 0;
    sel = -1;
    owner = setting(object, 0x45);
    locked = setting(object, 0x41) == 1;
    count = ui->f60;
    if (is_local(mp_session->player->id)) {
        time = func_L00_0070D508() - count;
        sel = player->id;
    } else if (is_known(player->id)) {
        sel = mp_lobby_slots[0].id;
    }
    guest = 0;
    if (friends) {
        guest = mp_session->owner->id != owner;
    }
    mode = 4;
    if (config()->f263 == 0) {
        mode = 0;
    }
    text[0] = 0;
    if (locked) {
        if (no_prompts) {
            mp_menu_show_message_box(ui, D_00220AB0, text_get(0x1FCF), 0x18, 0, 0, 0, 0.6f);
            func_L00_0070C3E0(object, 2);
            return 0;
        }
        if (password != 0) {
            libc_strcpy(text, password);
        } else {
            do {
                s32 answer;

                done = 1;
                answer = func_L00_00719B80(ui, text_get(0x1183), text, 0, 0xE, 0, 0, 0, 1);
                if (answer == 2 || libc_strlen(text) == 0) {
                    char *title = text_get(0x351C);

                    if (mp_menu_show_message_box(ui, title, text_get(0x351D), 0x14, 0, 0, 0, 0.6f) == 4) {
                        done = 0;
                    } else {
                        result = 0;
                    }
                }
            } while (!done);
        }
    }
    if (result != 0) {
        if (channel_id != *room) {
            mp_chat_log_wrapped = 0;
            mp_chat_log_next = 0;
            do {
                result = func_L00_007777A8(room, channel_id, D_00220AB0, 0);
                done = 1;
                if (result == 0) {
                    char *title = text_get(0x2ED6);

                    if (mp_menu_show_message_box(ui, title, text_get(0x1305), 0x18, 0, 0, 0, 0.6f) == 8) {
                        done = 0;
                    }
                }
            } while (!done);
        }
        if (result != 0) {
            status = &server->status;
            do {
            retry:
                done = 1;
                result = func_L00_0076EAE8(server, game_id, text, guest, mode, time, sel);
                if (result == 0) {
                    s32 answer;

                    if (no_prompts == 0 && config()->f638 == 2) {
                        if (mp_menu_show_message_box(ui, D_00220AB0, text_get(0x12F5), 4, 0, 0, 0, 0.6f) == 8) {
                            done = 0;
                        }
                    } else if (no_prompts == 0 && config()->f638 == 4) {
                        if (mp_menu_show_message_box(ui, D_00220AB0, text_get(0x12F6), 4, 0, 0, 0, 0.6f) == 8) {
                            done = 0;
                        }
                    } else if (no_prompts == 0 && config()->f638 == 7) {
                        if (mp_menu_show_message_box(ui, D_00220AB0, text_get(0x1600), 4, 0, 0, 0, 0.6f) == 8) {
                            done = 0;
                        }
                    } else if (no_prompts == 0 && (session->f14 == 0xA ? (session->f14 = 0, 1) : (session->f14 = 0, 0))) {
                        if (mp_menu_show_message_box(ui, D_00220AB0, text_get(0x12D0), 4, 0, 0, 0, 0.6f) == 8) {
                            done = 0;
                        }
                    } else if (no_prompts == 0 && config()->f638 == 5) {
                        if (mp_menu_show_message_box(ui, D_00220AB0, text_get(0x12F4), 4, 0, 0, 0, 0.6f) == 8) {
                            done = 0;
                        }
                    } else if (status->f18 == -0x3D1) {
                        if (friends) {
                            if (mp_menu_show_message_box(ui, D_00220AB0, text_get(0x1733), 4, 0, 0, 0, 0.6f) == 8) {
                                done = 0;
                            }
                        } else {
                            if (mp_menu_show_message_box(ui, D_00220AB0, text_get(0x131F), 4, 0, 0, 0, 0.6f) == 8) {
                                done = 0;
                            }
                        }
                    } else {
                        if (no_prompts) {
                            answer = mp_menu_show_message_box(ui, D_00220AB0, text_get(0x1FCF), 0x10, 0, 0, 0, 0.6f);
                        } else {
                            answer = mp_menu_show_message_box(ui, D_00220AB0, text_get(0x1FCF), 0x18, 0, 0, 0, 0.6f);
                        }
                        if (answer == 8) {
                            done = 0;
                        }
                    }
                }
                if (!done) {
                    goto retry;
                }
                if (result != 0) {
                    D_00220A98 = game_id;
                    config()->fB8 = friends;
                    mine.v = 0;
                    none = -1;
                }
            } while (0);
            if (result != 0) {
                D_00220A94 = channel_id;
                if (mp_session->player->id != none && mp_session->player->id == mp_lobby_slots[0].id) {
                    mine.v = 1;
                }
                if (mine.v) {
                    mp_lobby_set_game_destination(channel_id, game_id, locked, text);
                }
                func_L00_007647B0(0x33);
                ui->f118 = 0x21;
            }
        }
    }
    func_L00_0070C3E0(object, 2);
    return result;
}
