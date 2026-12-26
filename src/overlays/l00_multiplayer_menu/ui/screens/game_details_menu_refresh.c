/* cflags: -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

/* Refreshes the lobby details panel: the selected game's settings, one layout per game mode,
 * then its player list. The caller is `game_details_menu_handle_message`. */
typedef struct Item Item;

typedef struct DetailsWidgetVtable {
    u8 _p0[0x20];
    void (*set_state)(Item *, s32, s32);
    u8 _p24[4];
    void (*set_label)(Item *, s32);
    u8 _p2C[0x64 - 0x2C];
    void (*set_color)(Item *, u32);
    u8 _p68[0x80 - 0x68];
    void (*set_options)(Item *, s32, char **);
    u8 _p84[0xA4 - 0x84];
    void (*set_selected)(Item *, s32);
    s32 (*get_selected)(Item *);
    u8 _pAC[0xE8 - 0xAC];
    void (*set_text)(Item *, s32);
    u8 _pEC[0x110 - 0xEC];
    void (*set_image)(Item *, s32);
} DetailsWidgetVtable;

struct Item {
    u8 _p0[0x58];
    DetailsWidgetVtable *vt;
};

typedef struct MpGameInfo {
    u8 _p0[0x134];
    u8 name[16];
} MpGameInfo;

typedef struct MpGamePlayerInfo {
    s32 x0[8];
    u8 x20[2];
    u8 x22;
    u8 x23;
    s32 x24[4];
} MpGamePlayerInfo;

typedef struct Player {
    char name[0x20];
    s32 id;
    MpGamePlayerInfo info;
    u8 _p58[0x124 - 0x58];
} Player;

typedef struct GameDetailsMenu {
    u8 _p0[0xB0];
    Item *items[0x60];
    s32 x230;
    u8 _p234[0x240 - 0x234];
    s32 x240;
    u8 _p244[0x260 - 0x244];
    s32 game_id;
    s32 x264;
    u8 _p268[4];
    MpGameInfo *game_info;
    s32 player_count;
    s32 x274;
    Player *players;
    s32 x27C;
    s32 last_refresh_time;
    s32 player_order[16];
    u8 _p2C4[0x2E4 - 0x2C4];
    s32 x2E4;
    u8 _p2E8[0x2EE - 0x2E8];
    u8 x2EE[14];
    u8 _p2FC[0x304 - 0x2FC];
    s32 x304;
    s32 x308;
    s32 x30C;
    u8 _p310[4];
    s32 x314;
    s32 x318;
    u8 x31C;
    u8 x31D;
    u8 x31E;
    u8 x31F;
} GameDetailsMenu;

typedef struct GameDetailsGameService {
    u8 _p0[0x48];
    s32 x48;
} GameDetailsGameService;

typedef struct Text2 {
    s32 v[2];
} Text2;

typedef struct Text3 {
    s32 v[3];
} Text3;

typedef struct Text4 {
    s32 v[4];
} Text4;

typedef struct Text8 {
    s32 v[8];
} Text8;

/* The panel's locals: the settings pass and the player list never live at the same time. */
typedef union Work {
    struct {
        s32 stats[0x11C];
        union {
            char buf[16];
            Text2 t2;
            Text3 t3;
        } a;
        union {
            Text2 t2;
            Text3 t3;
            Text4 t4;
        } b;
        union {
            Text2 t2;
            Text3 t3;
            Text4 t4;
        } c;
        union {
            Text3 t3;
            Text4 t4;
        } d;
        Text3 e;
    } set;
    struct {
        s32 stats[0x11C];
        Text8 weapons;
        Text4 vehicles;
    } icons;
    struct {
        char lines[16][22];
        char *rows[16];
        MpGamePlayerInfo info;
        s32 pad[3];
        char text[22];
    } list;
} Work;

typedef struct Handle {
    u8 _p0[0x1C];
    f32 x1C;
} Handle;

typedef struct ProfileRef {
    GameDetailsGameService *p;
} ProfileRef;

extern ProfileRef mp_session_l00;

extern u64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);
extern void *libc_memset(void *, s32, u32);
extern s32 libc_strlen(const char *);
extern s32 libc_sprintf(char *, const char *, ...);
extern void text_from_utf8_n_mp(char *, const char *, s32);
extern s32 text_get(s32);
extern MpGameInfo *mp_game_get_info(s32, s32);
extern Player *mp_game_get_players(s32, s32, s32 *);
extern s32 mp_map_name_for_level(s32);
extern s32 mp_game_type_name(s32);
extern void mp_game_settings_construct(void *);
extern void mp_game_settings_load_from_game_info(void *, MpGameInfo *);
extern s32 mp_game_setting_index(s32);
extern s32 mp_game_setting_value_get(void *, s32);
extern void mp_game_settings_destructor(void *, s32);
extern Handle *gui_element_find_level(s32);
extern f32 gui_element_get_width_level(s32);
extern void text_copy_truncated(char *, const char *, s32, f32, f32, f32);

extern Text8 game_details_weapon_setting_ids;
extern Text4 game_details_vehicle_icon_ids;
extern const char game_details_numbered_name_tagged_format[]; /* "%d %s {2}" */
extern const char game_details_numbered_name_format[]; /* "%d %s" */

#define STAT(id) stat_of(w.set.stats, id)
#define TEXT(id) func_0045E038(id)
#define LABEL(item, id) (item)->vt->set_label((item), TEXT(id))
#define VALUE(item, text) set_value((item), (const char *)(text))
/* The same, with the item read once before the text is looked up. */
#define SET(item, text) { Item *it = (item); it->vt->set_text(it, (s32)(text)); }
#define NUMBER(v) \
    func_0011D920(w.set.a.buf, "%u", v); \
    func_L00_005C17B0(w.set.a.buf, w.set.a.buf, func_0011AB04(w.set.a.buf))
#define CLEAR() func_0011A518(w.set.a.buf, 0, 10)
#define ON_OFF(on) ((on) ? TEXT(0xF3E) : TEXT(0xF3F))
#define TEXTS2(dst, tmp, a, b) \
    tmp.v[0] = TEXT(a); tmp.v[1] = TEXT(b); dst = tmp
#define TEXTS3(dst, tmp, a, b, c) \
    tmp.v[0] = TEXT(a); tmp.v[1] = TEXT(b); tmp.v[2] = TEXT(c); dst = tmp
#define TEXTS4(dst, tmp, a, b, c, d) \
    tmp.v[0] = TEXT(a); tmp.v[1] = TEXT(b); tmp.v[2] = TEXT(c); tmp.v[3] = TEXT(d); dst = tmp

/* Passes a text pointer to the item's method at +0xE8, which sets its value text. */
static inline void set_value(Item *item, const char *text)
{
    s32 value = (s32)text;

    item->vt->set_text(item, value);
}

/* Returns the value of the game attribute with this id from the parsed attribute list. */
static inline s32 stat_of(s32 *stats, s32 id)
{
    s32 key = mp_game_setting_index(id);

    return mp_game_setting_value_get(stats, key);
}

/* Returns the field at +0x260, passed as the key of the game and player list lookups. */
static inline s32 map_id(GameDetailsMenu *s) { return s->game_id; }
/* Returns the selected game's record. */
static inline MpGameInfo *lobby_of(GameDetailsMenu *s) { return s->game_info; }
/* Returns the number of players in the selected game. */
static inline s32 player_count(GameDetailsMenu *s) { return s->player_count; }
/* Returns the field at +0x27C, the value of attribute 3. */
static inline s32 game_slot(GameDetailsMenu *s) { return s->x27C; }

/* Refreshes the game details screen: the selected game's settings, with a different set of rows
   for each game mode, its weapon and vehicle icons and its player list. Unless forced, it does
   so at most once every 5 seconds. */
void game_details_menu_refresh(GameDetailsMenu *menu, s32 force)
{
    Work w;
    s32 profile;
    s32 scratch; /* the timer kind for the settings, then the size of a player line */

    if (force == 0) {
        s32 now = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);

        if (now <= menu->last_refresh_time + 5000) {
            return;
        }
    }
    menu->last_refresh_time = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    profile = mp_session_l00.p->x48;
    menu->game_info = mp_game_get_info(profile, map_id(menu));
    if (menu->game_info != 0) {
        s32 mode;
        s32 n;
        s32 level;
        u8 *p;

        mp_game_settings_construct(w.set.stats);
        mp_game_settings_load_from_game_info(w.set.stats, lobby_of(menu));
        if (STAT(0x44) == 1) {
            menu->items[30]->vt->set_state(menu->items[30], 3, 0);
        } else {
            menu->items[30]->vt->set_state(menu->items[30], 4, 0);
        }
        menu->x27C = STAT(3);
        p = &menu->game_info->name[15];
        *p-- = 0;
        while (p > menu->game_info->name && *p == ' ') {
            *p-- = 0;
        }
        {
            const char *name = (const char *)menu->game_info->name;

            text_from_utf8_n_mp(w.set.a.buf, name, libc_strlen(name));
            VALUE(menu->items[0], w.set.a.buf);
        }
        SET(menu->items[17], mp_map_name_for_level(game_slot(menu)));
        mode = STAT(5);
        SET(menu->items[18], mp_game_type_name(mode));
        menu->x2E4 = level = STAT(4);
        level += 30064;
        if (level <= 30064) {
            level = 30065;
        }
        menu->items[4]->vt->set_state(menu->items[4], 2, 0);
        menu->items[4]->vt->set_image(menu->items[4], level);
        VALUE(menu->items[19], "");
        {
            Item *it = menu->items[19];

            LABEL(it, 0x1607);
        }
        n = 20;
        if (mode != 0) {
            s32 value = STAT(0x43) * 5;

            LABEL(menu->items[n], 0x3516);
            if (value == 0) {
                SET(menu->items[n++], TEXT(0x1328));
            } else {
                CLEAR();
                NUMBER(value);
                SET(menu->items[n++], w.set.a.buf);
            }
        }
        if (n < 30) {
            LABEL(menu->items[n], 0x2EC5);
            if (STAT(0x3B) != 0) {
                if (STAT(0x3C) != 0) {
                    SET(menu->items[n++], TEXT(0x311A));
                } else {
                    SET(menu->items[n++], TEXT(0xF3E));
                }
            } else {
                SET(menu->items[n++], TEXT(0xF3F));
            }
            if (n < 30) {
                s32 which = 2;
                s32 set;

                TEXTS3(w.set.a.t3, w.set.b.t3, 0xF2C, 0x3487, 0x3488);
                set = STAT(0x33);
                if (STAT(0x20)) {
                    which = set;
                }
                LABEL(menu->items[n], 0x3486);
                VALUE(menu->items[n], w.set.a.t3.v[which]);
                n++;
                if (n < 30) {
                    s32 on;

                    TEXTS2(w.set.a.t2, w.set.b.t2, 0xF3F, 0xF3E);
                    on = STAT(0x35);
                    LABEL(menu->items[n], 0x341F);
                    VALUE(menu->items[n], w.set.a.t2.v[on]);
                    n++;
                    if (n < 30) {
                        s32 on;

                        TEXTS2(w.set.a.t2, w.set.b.t2, 0xF3F, 0xF3E);
                        on = STAT(0x34);
                        LABEL(menu->items[n], 0x3420);
                        VALUE(menu->items[n], w.set.a.t2.v[on]);
                        n++;
                    }
                }
            }
        }
        if (mode == 0) {
            scratch = 0;
            if (STAT(0x31) != 0) {
                scratch = STAT(0x37) ? 1 : 2;
            }
            if (scratch != 2) {
                s32 minutes = STAT(0x40) * 5 + 5;

                NUMBER(minutes);
                LABEL(menu->items[n], 0x3421);
                VALUE(menu->items[n], w.set.a.buf);
                n++;
            }
            if (scratch != 1 && scratch != 2 && STAT(0x37) == 0) {
                CLEAR();
                NUMBER(STAT(8));
                LABEL(menu->items[n], 0x2EE2);
                VALUE(menu->items[n], w.set.a.buf);
                n++;
            }
            if (scratch != 2) {
                CLEAR();
                NUMBER(STAT(9));
                LABEL(menu->items[n], 0x2EA4);
                VALUE(menu->items[n], w.set.a.buf);
                n++;
            }
            CLEAR();
            NUMBER(STAT(10));
            LABEL(menu->items[n], 0x2EA5);
            VALUE(menu->items[n], w.set.a.buf);
            n++;
            TEXTS2(w.set.b.t2, w.set.c.t2, 0x311B, 0x311C);
            LABEL(menu->items[n], 0x311D);
            SET(menu->items[n], w.set.b.t2.v[STAT(0x3D) ? 0 : 1]);
            n++;
            TEXTS3(w.set.d.t3, w.set.e, 0x1328, 0x311E, 0x311F);
            LABEL(menu->items[n], 0x3120);
            VALUE(menu->items[n], w.set.d.t3.v[scratch]);
        } else if (mode == 3) {
            CLEAR();
            NUMBER(STAT(8));
            LABEL(menu->items[n], 0x2EC9);
            VALUE(menu->items[n], w.set.a.buf);
            n++;
            CLEAR();
            NUMBER(STAT(9));
            LABEL(menu->items[n], 0x2ECA);
            VALUE(menu->items[n], w.set.a.buf);
            n++;
            LABEL(menu->items[n], 0x2EC6);
            SET(menu->items[n++], ON_OFF(STAT(0x36)));
            LABEL(menu->items[n], 0x3122);
            SET(menu->items[n++], ON_OFF(STAT(0x39)));
            CLEAR();
            NUMBER(STAT(10));
            LABEL(menu->items[n], 0x3123);
            VALUE(menu->items[n], w.set.a.buf);
        } else if (mode == 4) {
            s32 on;

            CLEAR();
            menu->x308 = STAT(8);
            NUMBER(menu->x308);
            LABEL(menu->items[n], 0x2EC4);
            VALUE(menu->items[n], w.set.a.buf);
            n++;
            LABEL(menu->items[n], 0x2ECB);
            TEXTS3(w.set.b.t3, w.set.c.t3, 0x3487, 0x3517, 0x3518);
            on = STAT(0x3F);
            VALUE(menu->items[n], w.set.b.t3.v[on]);
            n++;
            TEXTS4(w.set.c.t4, w.set.d.t4, 0xF3F, 0x3513, 0xF2C, 0x3514);
            LABEL(menu->items[n], 0x3519);
            SET(menu->items[n++], w.set.c.t4.v[STAT(9) / 2]);
        } else if (mode == 1) {
            CLEAR();
            menu->x30C = STAT(8);
            NUMBER(menu->x30C);
            LABEL(menu->items[n], 0x2EC1);
            VALUE(menu->items[n], w.set.a.buf);
            n++;
            LABEL(menu->items[n], 0x2EC2);
            SET(menu->items[n++], STAT(9) ? TEXT(0xF3F) : TEXT(0xF3E));
            LABEL(menu->items[n], 0x2EC3);
            SET(menu->items[n++], ON_OFF(STAT(10)));
            LABEL(menu->items[n], 0x3121);
            SET(menu->items[n++], ON_OFF(STAT(0x3E)));
        } else if (mode == 2) {
            s32 on;

            CLEAR();
            menu->x308 = STAT(8);
            NUMBER(menu->x308);
            LABEL(menu->items[n], 0x2EC4);
            VALUE(menu->items[n], w.set.a.buf);
            n++;
            TEXTS2(w.set.b.t2, w.set.c.t2, 0xF3F, 0xF3E);
            on = STAT(0x32);
            LABEL(menu->items[n], 0x3512);
            VALUE(menu->items[n], w.set.b.t2.v[on]);
            n++;
            menu->x318 = STAT(0x36);
            LABEL(menu->items[n], 0x2EC6);
            SET(menu->items[n++], ON_OFF(menu->x318));
        }
        {
            s32 i;

            w.icons.weapons = game_details_weapon_setting_ids;
            for (i = 0; i < 8; i++) {
                if (STAT(w.icons.weapons.v[i]) != 0) {
                    menu->items[5 + i]->vt->set_color(menu->items[5 + i], 0x70B6AB9E);
                } else {
                    menu->items[5 + i]->vt->set_color(menu->items[5 + i], 0x80404040);
                }
            }
        }
        {
            s32 i;

            w.icons.vehicles = game_details_vehicle_icon_ids;
            for (i = 0; i < 4; i++) {
                if (STAT(w.icons.vehicles.v[i]) != 0) {
                    menu->items[13 + i]->vt->set_color(menu->items[13 + i], 0x70B6AB9E);
                } else {
                    menu->items[13 + i]->vt->set_color(menu->items[13 + i], 0x80404040);
                }
            }
        }
        menu->x304 = 5;
        menu->x314 = STAT(0x31);
        menu->x31E = 0;
        menu->x31C = 0;
        menu->x31D = 0;
        menu->x31F = 0;
        menu->x274 = STAT(2);
        menu->x2EE[0] = STAT(0x12) != 0;
        menu->x2EE[1] = STAT(0x13) != 0;
        menu->x2EE[2] = STAT(0x14) != 0;
        menu->x2EE[3] = STAT(0x15) != 0;
        menu->x2EE[4] = STAT(0x16) != 0;
        menu->x2EE[5] = STAT(0x17) != 0;
        menu->x2EE[6] = STAT(0x18) != 0;
        menu->x2EE[13] = STAT(0x1D) != 0;
        mp_game_settings_destructor(w.set.stats, 2);
    }
    menu->players = mp_game_get_players(profile, map_id(menu), &menu->player_count);
    if (menu->players != 0) {
        s32 i;
        s32 selected;
        s32 current;

        if (menu->player_count > 16) {
            menu->player_count = 16;
        }
        {
            s32 row;

            for (row = 0; row < 16; row++) {
                w.list.rows[row] = w.list.lines[row];
            }
        }
        selected = -1;
        {
            s32 row = menu->items[2]->vt->get_selected(menu->items[2]);

            if (row != -1) {
                selected = menu->player_order[row];
            }
        }
        current = 0;
        for (i = 0; i < menu->player_count; i++) {
            Handle *handle;
            f32 scale;

            w.list.info = menu->players[i].info;
            libc_memset(w.list.text, 0, sizeof(w.list.text));
            scratch = sizeof(w.list.lines[0]);
            if (w.list.info.x22 != 0) {
                libc_sprintf(w.list.text, game_details_numbered_name_tagged_format, i + 1, menu->players[i].name);
            } else {
                libc_sprintf(w.list.text, game_details_numbered_name_format, i + 1, menu->players[i].name);
            }
            scale = 1.0f;
            handle = gui_element_find_level(menu->x240 | 0x5A);
            if (handle != 0) {
                scale = handle->x1C;
            }
            text_copy_truncated(w.list.lines[0] + i * scratch, w.list.text, 0, scale, gui_element_get_width_level(menu->x240 | 0x2A), 0.95f);
            menu->player_order[i] = menu->players[i].id;
            if (menu->player_order[i] == selected) {
                current = i;
            }
        }
        menu->items[2]->vt->set_options(menu->items[2], player_count(menu), w.list.rows);
        menu->items[2]->vt->set_selected(menu->items[2], current);
    }
}
