#include "common.h"
#include "pal/profile_001721E0.h"
#include "pal/global_002234A4.h"
#include "pal/dialog_71d890.h"
#include "pal/multiplayer_menu.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Widget Widget;
typedef struct {
    char pad0[0xA8];
    s32 (*selected)(Widget *);
    char padAC[0xD8 - 0xAC];
    s32 (*value)(Widget *);
} WidgetMethods;
struct Widget {
    char pad0[0x58];
    WidgetMethods *methods;
};
typedef struct {
    char pad0[0xBC];
    Widget *wBC, *wC0, *wC4, *wC8, *wCC, *wD0, *wD4, *wD8, *wDC, *wE0, *wE4, *wE8, *wEC, *wF0, *wF4, *wF8, *wFC;
    Widget *w100, *w104, *w108, *w10C, *w110, *w114, *w118, *w11C, *w120, *w124, *w128, *w12C, *w130, *w134;
    char pad138[0x260 - 0x138];
    char name[0x40];
    u8 usePassword;
    char pad2A1[0x734 - 0x2A1];
    u8 weapons[0x14];
    u8 vehicles[4];
} Menu;

/* Match settings; the same bytes are read signed and unsigned below. */
typedef struct {
    s8 b[0x3C];
    s32 weapons;
} Settings;

typedef struct {
    char name[0x10];
    char detail[0x130];
    u8 password[0x20];
    s32 time;
    s32 players;
    s32 state;
    s32 tail[11];
} Request;

typedef struct {
    u8 pad00[0x34];
    s32 *account;
    u8 pad38[4];
    s32 *clan;
} Session;

/* The parts of the player profile that describe the game; Type4 keeps this region opaque. */
typedef struct {
    char pad0[0x38];
    s32 skill;
    char pad3C[0xB8 - 0x3C];
    u8 clanGame;
    char padB9[0x1DC - 0xB9];
    char password[0x20];
} GameProfile;

typedef struct {
    u8 pad00[0x100];
    void *input;
} Ui;

extern Settings net_game_settings_short;
extern u8 D_L00_00220B10;
extern char D_L00_00221028[];
extern char *libc_strcpy(char *, const char *);
extern s32 libc_strlen(const char *);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 func_00146D10(void);
extern void net_game_settings_apply_preset(s32);
extern s32 func_L00_005CB210(s32);
extern s32 mp_game_host_with_dialogs(Request *);
extern void mp_game_settings_construct(void *);
extern void mp_game_settings_destructor(void *, s32);
extern s32 mp_game_setting_index_pal(s32);
extern void mp_game_setting_value_set(void *, s32, s32);
extern void mp_game_settings_pack_all(void *, Request *);
extern void mp_text_entry_set_keyboard_type(void *, s32);
extern s32 mp_text_entry_adopt_keyboard_pal(void *);
extern s32 func_L00_00731668(Menu *, s32);
extern s16 mp_map_level_by_index(s32);
extern s32 mp_eight_toggle_screen_option_count(void);
extern s32 mp_eight_toggle_screen_flag_index_pal(s32);
extern s32 *func_L00_00769E58(s32);

#define PROFILE ((GameProfile *)&D_001721E0)
#define GA8(o) ((o)->methods->selected(o))
#define GD8(o) ((o)->methods->value(o))
/* One setting, read signed or unsigned as each use needs. */
#define B(n) D_00173868.b[n]
#define UB(n) ((u8)D_00173868.b[n])

static inline void setGame(Request *request, s32 players, s32 state)
{
    request->state = state;
    request->players = players;
}

static inline s32 weaponEnabled(Menu *menu, s32 weapon)
{
    s32 enabled = 0;

    if (func_L00_00731668(menu, weapon)) enabled = 1;
    return enabled;
}

static inline void setStat(void *record, s32 key, s32 value)
{
    mp_game_setting_value_set(record, mp_game_setting_index_pal(key), value);
}

/* Build the match settings from the menu widgets, describe them in a record and create the game. */
s32 create_game_menu_create_game(Menu *a)
{
    s32 mode;
    s32 v;
    s16 level;
    s32 *p;
    s32 i;
    s32 found;
    s32 flags;
    s32 j;
    s32 k;
    s32 m;
    s32 n;
    u8 on[4];
    s32 c;
    s32 *t;
    u8 record[0x470];
    Request request;
    s32 pos;
    u8 locked;
    s32 result;
    Ui *ui = (Ui *)mp_menu_manager;
    s32 *account = ((Session *)mp_session_pal)->account;

    mode = 2;
    if (GA8(a->wBC) == 0) {
        net_game_settings_apply_preset(0);
        mode = 0;
        B(0x29) = GD8(a->wE4);
        B(0x1B) = GD8(a->wE8) / 10;
        B(0x26) = GD8(a->wEC);
        B(0x24) = GD8(a->wF0);
        B(0x2A) = GA8(a->wF4) != 1;
        B(0x16) = GA8(a->wF8) != 0;
        B(0x23) = GA8(a->wF8) == 1;
        B(0xA) = GA8(a->wF8) == 2;
        B(0x18) = 0;
    } else if (GA8(a->wBC) == 1) {
        net_game_settings_apply_preset(3);
        mode = 3;
        B(0x1D) = GD8(a->w118) / 30;
        B(0x2C) = GD8(a->w11C);
        B(0x22) = GA8(a->w120);
        B(0x2D) = GA8(a->w124);
        B(0x2E) = GD8(a->w128);
        B(0x18) = GD8(a->wC8);
    } else if (GA8(a->wBC) == 2) {
        net_game_settings_apply_preset(4);
        B(0x19) = GD8(a->w12C);
        B(0x18) = GD8(a->wC8);
        switch (GA8(a->w130)) {
        case 0:
            B(0x34) = 0;
            B(0x35) = 0;
            break;
        case 1:
            B(0x34) = 1;
            B(0x35) = 1;
            break;
        case 2:
            B(0x34) = 1;
            B(0x35) = 0;
            break;
        }
        switch (GA8(a->w134)) {
        case 0:
            B(0x33) = 0;
            break;
        case 1:
            B(0x33) = 2;
            break;
        case 2:
            B(0x33) = 4;
            break;
        case 3:
            B(0x33) = 6;
            break;
        }
        mode = 4;
    } else if (GA8(a->wBC) == 3) {
        net_game_settings_apply_preset(1);
        mode = 1;
        B(0x1A) = GD8(a->w108);
        B(0x37) = GA8(a->w10C) == 0;
        B(0x39) = GA8(a->w110);
        B(0x3A) = GA8(a->w114);
        B(0x18) = GD8(a->wC8);
    } else if (GA8(a->wBC) == 4) {
        net_game_settings_apply_preset(2);
        v = GA8(a->w100);
        if (v == 1) {
            B(0x24) = -1;
            B(0x1E) = v;
            B(0x19) = 0;
        } else {
            v = GD8(a->wFC);
            B(0x24) = 6;
            B(0x19) = v;
            B(0x1E) = 0;
        }
        mode = 2;
        B(0x22) = GA8(a->w104);
        B(0x18) = GD8(a->wC8);
    }

    level = mp_map_level_by_index(GA8(a->wC0));
    m = GA8(a->wCC);
    if (m == 0) {
        B(0x31) = 0;
    } else if (m == 1) {
        B(0x31) = m;
    } else if (m == 2) {
        B(0x31) = m;
    }
    B(0x2F) = GA8(a->wD4) != 0;
    B(0x30) = GA8(a->wD4) == 2;
    B(0x1F) = GA8(a->wD8) == 1;
    B(0x21) = GA8(a->wDC) != 0;
    B(0x20) = GA8(a->wE0) != 0;

    t = func_L00_00769E58(GA8(a->wC0));
    for (c = 0; c < 4; c++) {
        on[c] = a->vehicles[c];
    }
    p = t;
    for (i = 0; i < 4; i++, p++) {
        if (*p == 0 || GA8(a->wD0) == 0) {
            on[i] = 0;
        }
    }
    found = 0;
    for (j = 0; j < 4; j++) {
        if (on[j] == 1) {
            found = 1;
        }
    }
    B(0xD) = found;
    B(0x2) = on[0];
    B(0x0) = on[1];
    B(0x1) = on[2];
    B(0x3) = on[3];
    B(0x4) = GA8(a->wD0);
    B(0x5) = GA8(a->wD0);
    flags = 0x46002;
    if (GA8(a->wD8) != 2) {
        flags = 0x66002;
    }
    for (k = 0; k < mp_eight_toggle_screen_option_count(); k++) {
        n = mp_eight_toggle_screen_flag_index_pal(k);
        flags |= a->weapons[n] << n;
    }
    net_game_settings_short.weapons = flags;

    mp_game_settings_construct(record);
    setStat(record, 0x1, 0);
    setStat(record, 0x2, 10);
    setStat(record, 0x3, level);
    setStat(record, 0x4, 0);
    setStat(record, 0x5, mode);
    setStat(record, 0x8, 0);
    setStat(record, 0x9, 0);
    setStat(record, 0xA, 0);
    setStat(record, 0xB, B(0));
    setStat(record, 0xC, B(1));
    setStat(record, 0xD, B(2));
    setStat(record, 0xE, B(3));
    setStat(record, 0xF, B(4));
    setStat(record, 0x10, B(5));
    setStat(record, 0x11, weaponEnabled(a, 0x1));
    setStat(record, 0x12, weaponEnabled(a, 0x2));
    setStat(record, 0x13, weaponEnabled(a, 0x3));
    setStat(record, 0x14, weaponEnabled(a, 0x4));
    setStat(record, 0x15, weaponEnabled(a, 0x5));
    setStat(record, 0x16, weaponEnabled(a, 0x6));
    setStat(record, 0x17, weaponEnabled(a, 0x7));
    setStat(record, 0x18, weaponEnabled(a, 0x8));
    setStat(record, 0x19, weaponEnabled(a, 0xB));
    setStat(record, 0x1A, weaponEnabled(a, 0xC));
    setStat(record, 0x1B, weaponEnabled(a, 0xD));
    setStat(record, 0x1C, weaponEnabled(a, 0xE));
    setStat(record, 0x1D, weaponEnabled(a, 0xF));
    setStat(record, 0x1F, weaponEnabled(a, 0x10));
    setStat(record, 0x20, weaponEnabled(a, 0x11));
    setStat(record, 0x21, weaponEnabled(a, 0x12));
    setStat(record, 0x22, weaponEnabled(a, 0x13));
    setStat(record, 0x24, B(0x6));
    setStat(record, 0x25, B(0x7));
    setStat(record, 0x26, B(0x8));
    setStat(record, 0x27, B(0x9));
    setStat(record, 0x28, B(0xB));
    setStat(record, 0x29, B(0xC));
    setStat(record, 0x2A, B(0xD));
    setStat(record, 0x2B, B(0x27));
    setStat(record, 0x2C, B(0xF));
    setStat(record, 0x2D, B(0x10));
    setStat(record, 0x2E, B(0x11));
    setStat(record, 0x2F, B(0x12));
    setStat(record, 0x30, B(0x13));
    setStat(record, 0x31, B(0x16));
    setStat(record, 0x32, B(0x1E));
    setStat(record, 0x33, B(0x1F));
    setStat(record, 0x34, B(0x20));
    setStat(record, 0x35, B(0x21));
    setStat(record, 0x36, B(0x22));
    setStat(record, 0x37, B(0x23));
    setStat(record, 0x38, B(0x28));
    setStat(record, 0x39, B(0x2D));
    setStat(record, 0x3B, B(0x2F));
    setStat(record, 0x3C, B(0x30));
    setStat(record, 0x3D, B(0x2A));
    setStat(record, 0x3E, B(0x3A));
    setStat(record, 0x42, B(0x31));
    setStat(record, 0x43, (u32)B(0x18) / 5);
    if (mode == 0) {
        setStat(record, 0x8, UB(0x1B) * 10);
        setStat(record, 0x9, UB(0x26));
        setStat(record, 0xA, UB(0x24));
        if (UB(0x29) == 5) {
            setStat(record, 0x40, 0);
        } else if (UB(0x29) == 10) {
            setStat(record, 0x40, 1);
        } else {
            setStat(record, 0x40, 2);
        }
    } else if (mode == 3) {
        setStat(record, 0x8, B(0x1D) * 30);
        setStat(record, 0x9, UB(0x2C));
        setStat(record, 0xA, UB(0x2E));
    } else if (mode == 4) {
        setStat(record, 0x8, UB(0x19));
        setStat(record, 0x9, B(0x33));
        setStat(record, 0x3F, GA8(a->w130));
    } else if (mode == 1) {
        setStat(record, 0x8, UB(0x1A));
        setStat(record, 0x9, B(0x37));
        setStat(record, 0xA, B(0x39));
    } else if (mode == 2) {
        setStat(record, 0x8, UB(0x19));
        setStat(record, 0x9, B(0x2F));
        setStat(record, 0xA, B(0x22));
    }
    if (D_L00_00220B10) {
        PROFILE->clanGame = 1;
        setStat(record, 0x3A, 1);
        setStat(record, 0x45, *((Session *)mp_session_pal)->clan);
    } else {
        PROFILE->clanGame = 0;
        setStat(record, 0x3A, 0);
        setStat(record, 0x45, *account);
    }

    request.time = func_00146D10();
    setGame(&request, 10, 1);
    request.tail[0] = 0;
    request.tail[1] = 0;
    request.tail[2] = 0;
    request.tail[3] = 0;
    request.tail[4] = 0;
    request.tail[5] = 0;
    request.tail[6] = 0;
    request.tail[7] = 0;
    request.tail[8] = 0;
    request.tail[9] = 0;
    request.tail[10] = 0;
    request.name[0] = 0;
    request.password[0] = 0;
    libc_strcpy(request.name, a->name);
    for (pos = libc_strlen(request.name) + 1; pos < 16; pos++) {
        request.name[pos] = ' ';
    }
    libc_sprintf(request.detail, D_L00_00221028, PROFILE->skill);
    result = 1;
    locked = GA8(a->wC4) == 1;
    if (a->usePassword) {
        if (request.password[0]) {
            locked = 1;
            libc_strcpy((char *)request.password, PROFILE->password);
        }
    } else {
        request.password[0] = 0;
        if (locked) {
            s32 done;
            void *input;
            s32 state;
            s32 answer;
            do {
                done = 1;
                input = ((Ui *)mp_menu_manager)->input;
                state = mp_text_entry_adopt_keyboard_pal(input);
                answer = mp_menu_show_text_entry((struct Context *)ui, (const char *)func_L00_005CB210(0xF5D), (char *)request.password, 0, 14, 1, 0, 0, 1);
                mp_text_entry_set_keyboard_type(input, state);
                if (answer == 2 || libc_strlen((char *)request.password) == 0) {
                    s32 title = func_L00_005CB210(0x351C);
                    if (mp_menu_show_message_box_pal(ui, title, func_L00_005CB210(0x1B9E), 0x14, 0, 0, 0.6f, 0) == 4) {
                        done = 0;
                    } else {
                        result = 0;
                    }
                }
            } while (!done);
        }
    }
    setStat(record, 0x41, locked == 1);
    mp_game_settings_pack_all(record, &request);
    if (result) result = mp_game_host_with_dialogs(&request);
    mp_game_settings_destructor(record, 2);
    return result;
}
