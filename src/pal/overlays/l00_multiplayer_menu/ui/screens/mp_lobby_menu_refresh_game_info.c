#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Item Item;

typedef struct VTable {
    u8 _p0[0xE8];
    void (*fE8)(Item *, void *);
} VTable;

struct Item {
    u8 _p0[0x58];
    VTable *vt;
};

typedef struct Self {
    u8 _p0[0xB0];
    Item *items[0x60];
    u8 _p230[0x261 - 0x230];
    u8 x261;
    u8 x262;
    u8 x263;
    s32 x264;
    u8 _p268[0x298 - 0x268];
    u8 x298;
    u8 x299;
} Self;

typedef struct Rec {
    s32 x0[6];
    s32 x18;
    u8 _p1C[0x134 - 0x1C];
    char name[0x1A0 - 0x134];
} Rec;

typedef struct Prof {
    u8 _p0[0x124];
    s32 x124;
    u8 _p128[0x250 - 0x128];
    u8 x250;
    u8 _p251[0x2E0 - 0x251];
    Rec x2E0;
    u8 _p480[0x490 - 0x480];
    u8 x490[8];
    char x498[0x10];
} Prof;

typedef struct Flag {
    u8 _p0[0x30];
    u8 x30;
} Flag;

typedef struct Net {
    u8 _p0[0x3C];
    Flag *x3C;
    u8 _p40[8];
    u8 *x48;
} Net;

extern u8 *D_L00_0021E070;
extern Prof online_session_state_pal;
extern Net *mp_session_pal;
extern char mp_current_game_name[];
extern char mp_lobby_screen_empty_label[];

extern void mp_game_settings_construct(void *);
extern void mp_game_settings_load_from_game_info(void *, void *);
extern void mp_game_settings_load_from_record(void *, void *);
extern s32 mp_game_setting_index_pal(s32);
extern s32 mp_game_setting_value_get_pal(void *, s32);
extern void mp_game_settings_destructor(void *, s32);
extern u8 *mp_game_get_info(u8 *, s32);
extern void net_game_report_set_from_info(void *);
extern void *libc_strncpy(void *, const void *, unsigned int);
extern s32 libc_strlen(char *);
extern char *libc_strcpy(void *, void *);
extern void text_from_utf8_n_mp(s32, s32, s32);
extern void *mp_map_name_for_level(s32);
extern void *mp_game_type_name(s32);

/* Refreshes the lobby's game info from the host's game settings: map, mode, the team and option
   flags and the game name. Blanks the three texts when the settings are not available. */
void mp_lobby_menu_refresh_game_info(Self *s) {
    u8 buf[0x470];
    u8 name[0x10];
    char text[0x20];
    Rec *p;
    s32 ok;
    s32 v;
    u8 *e;

    if (s->x261 == 0 && D_L00_0021E070 == 0) {
        return;
    }
    mp_game_settings_construct(buf);
    ok = 0;
    if (online_session_state_pal.x250 == 0) {
        s->x261 = 1;
        p = (Rec *)mp_game_get_info(mp_session_pal->x48, online_session_state_pal.x124);
        if (p != 0 && p->x18 == 0) {
            online_session_state_pal.x2E0 = *p;
            if (online_session_state_pal.x250 == 0) {
                net_game_report_set_from_info(&online_session_state_pal.x2E0);
            }
            libc_strncpy(name, p->name, 0x10);
            ok = 1;
            name[15] = 0;
            mp_game_settings_load_from_game_info(buf, p);
        }
        s->x261 = 0;
    } else {
        mp_game_settings_load_from_record(buf, online_session_state_pal.x490);
        ok = 1;
        libc_strncpy(name, online_session_state_pal.x498, 0x10);
        name[15] = 0;
    }
    if (ok) {
        v = mp_game_setting_value_get_pal(buf, mp_game_setting_index_pal(3));
        s->items[3]->vt->fE8(s->items[3], mp_map_name_for_level(v));
        v = mp_game_setting_value_get_pal(buf, mp_game_setting_index_pal(5));
        s->x264 = v;
        s->items[4]->vt->fE8(s->items[4], mp_game_type_name(v));
        s->x298 = mp_game_setting_value_get_pal(buf, mp_game_setting_index_pal(0x3A)) == 1;
        if (s->x298 && mp_session_pal->x3C->x30 != 0) {
            s->x299 = 1;
        }
        if (mp_game_setting_value_get_pal(buf, mp_game_setting_index_pal(0x36)) != 0) {
            s->x263 = 1;
        }
        for (e = name + (libc_strlen((char *)name) - 1); name < e && *e == ' '; e--) {
        }
        e[1] = 0;
        text_from_utf8_n_mp((s32)text, (s32)name, libc_strlen((char *)name));
        s->items[2]->vt->fE8(s->items[2], text);
        libc_strcpy(mp_current_game_name, name);
        s->x262 = 1;
    } else {
        s->items[2]->vt->fE8(s->items[2], mp_lobby_screen_empty_label);
        s->items[3]->vt->fE8(s->items[3], mp_lobby_screen_empty_label);
        s->items[4]->vt->fE8(s->items[4], mp_lobby_screen_empty_label);
    }
    mp_game_settings_destructor(buf, 2);
}
