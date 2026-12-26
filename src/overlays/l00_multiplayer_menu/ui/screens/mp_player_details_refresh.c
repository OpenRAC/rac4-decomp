/* cflags: -O2 -G8 -fopt-stack @divpad */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct DetailsWidget DetailsWidget;
typedef struct DetailsWidgetVtable {
    u8 _p0[0x20];
    void (*set_state)(DetailsWidget *, s32, s32);
    void (*set_state4)(DetailsWidget *, s32, s32);
    u8 _p28[0xE4 - 0x28];
    void (*xE4)(DetailsWidget *);
    void (*set_text)(DetailsWidget *, const char *);
    u8 _pEC[0x110 - 0xEC];
    void (*set_image)(DetailsWidget *, s32);
} DetailsWidgetVtable;

struct DetailsWidget {
    u8 _p0[0x58];
    DetailsWidgetVtable *vt;
};

typedef struct PlayerDetailsScreen {
    u8 _p0[0xBC];
    DetailsWidget *xBC;
    DetailsWidget *xC0;
    DetailsWidget *xC4;
    DetailsWidget *xC8;
    DetailsWidget *clan_name_item;
    DetailsWidget *xD0;
    DetailsWidget *xD4;
    DetailsWidget *xD8;
    DetailsWidget *xDC;
    DetailsWidget *xE0;
    DetailsWidget *xE4;
    u8 _pE8[0xEC - 0xE8];
    DetailsWidget *xEC;
    u8 _pF0[0xF4 - 0xF0];
    DetailsWidget *xF4;
    DetailsWidget *xF8;
    u8 _pFC[0x240 - 0xFC];
    s32 x240;
    u8 _p244[0x260 - 0x244];
    s32 account_id;
    s32 presence;
    s32 world_id;
    u8 _p26C[0x26D - 0x26C];
    u8 request_stats;
    u8 request_account;
    char name[0xE];
    u8 x27D;
    u8 _p27E[0x284 - 0x27E];
    u8 x284;
    u8 _p285[0x28D - 0x285];
    u8 has_clan;
} PlayerDetailsScreen;

typedef struct LocalAccount {
    s32 account_id;
} LocalAccount;

typedef struct State {
    u8 _p0[8];
    u8 x8;
} State;

typedef struct MpClanState {
    u8 _p0[0x3D8];
    u8 x3D8;
    u8 _p3D9[0x448 - 0x3D9];
    u8 x448;
} MpClanState;

typedef struct PlayerDetailsSession {
    u8 _p0[0x34];
    LocalAccount *account;
    u8 _p38[0x3C - 0x38];
    MpClanState *clan;
    u8 _p40[0x48 - 0x40];
    u8 *game;
    State *x4C;
    void *ladder;
    u8 _p54[0x5C - 0x54];
    void *player_lookup;
} PlayerDetailsSession;

typedef struct Rec {
    s32 x[13];
} Rec;

typedef struct AccountInfoRecord {
    u8 _p0[0x1C];
    char name[0x24];
    s32 presence;
    s32 world_id;
    Rec x48;
} AccountInfoRecord;

typedef struct Stat {
    u8 _p0[0x1C];
    s32 x1C;
} Stat;

typedef struct Widget {
    s32 x[0x11C];
} Widget;

extern PlayerDetailsSession *mp_session;
extern char mp_player_details_empty_label[];
extern char mp_player_details_ratio_format[];
extern char mp_player_details_percent_format[];
extern char mp_player_details_number_format[];
extern char mp_player_details_name_text[];
char mp_player_details_clan_text[8] = {0};

extern s32 mp_ladder_read_stats(void *, s32, s32, s32 *);
extern Stat *mp_ladder_get_position(void *, s32, s32, s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern AccountInfoRecord *mp_player_lookup_find_by_id(void *, s32);
extern AccountInfoRecord *mp_player_lookup_account_info(void *, s32);
extern u8 *mp_clan_find_by_id(void *, s32, s32);
extern s32 libc_strlen(char *);
extern char *libc_strncpy(char *, const char *, s32);
extern void text_from_utf8_n_mp(char *, u8 *, s32);
extern void mp_widget_set_fitted_text_unflagged(f32, char *, s32, s32, DetailsWidget *);
extern const char *text_get(s32);
extern s32 mp_skill_level(f32);
extern u8 *mp_game_get_info(u8 *, s32);
extern void mp_game_settings_construct(void *);
extern void mp_game_settings_load_from_game_info(void *, u8 *);
extern s32 mp_game_setting_index(s32);
extern s32 mp_game_setting_value_get(void *, s32);
extern void mp_game_settings_destructor(void *, s32);
extern s32 mp_player_details_can_join(PlayerDetailsScreen *);

#define SETTEXT(it, s) (it)->vt->set_text((it), (s))
#define SETLABEL(it, id) (it)->vt->set_text((it), func_0045E038(id))


/* Refreshes the player details screen for the chosen player: name, clan tag, ladder numbers, position,
 * online status and location texts, and which buttons are active. ready never becomes 1 here, yet the disc tests it
 * twice: rac3's version of this screen has the same line, with more in front of it that could set it. */
void mp_player_details_refresh(PlayerDetailsScreen *screen)
{
    PlayerDetailsSession *services;
    void *lookup;
    void *ladder;
    AccountInfoRecord *account;
    AccountInfoRecord *presence_info;
    u8 *p;
    char *name;
    s32 v;

    services = mp_session;
    lookup = services->player_lookup;
    ladder = services->ladder;
    if (services->x4C->x8) {
        return;
    }
    if (services->clan->x448) {
        return;
    }
    if (services->clan->x3D8) {
        return;
    }
    if (!screen->request_account) {
        if (!screen->request_stats) {
            return;
        }
    }
    {
        screen->request_account = 0;
        account = mp_player_lookup_account_info(lookup, screen->account_id);
        if (account != 0) {
            Rec rec;
            s32 stats[100] __attribute__((aligned(16)));
            char text[0x100];

            libc_strncpy(screen->name, account->name, 0xE);
            name = screen->name;
            screen->x27D = 0;
            screen->presence = account->presence;
            rec = account->x48;
            p = 0;
            if (rec.x[9] != -1) {
                p = mp_clan_find_by_id(services->clan, screen->account_id, rec.x[9]);
            }
            if (p != 0) {
                p += 0x20;
                screen->has_clan = 1;
                text_from_utf8_n_mp(mp_player_details_clan_text, p, libc_strlen((char *)p));
                mp_widget_set_fitted_text_unflagged(0.75f, mp_player_details_clan_text, 0, screen->x240 | 0x11, screen->clan_name_item);
            } else {
                screen->has_clan = 0;
                screen->clan_name_item->vt->xE4(screen->clan_name_item);
            }
            if (screen->request_stats && mp_ladder_read_stats(ladder, screen->account_id, 0, stats)) {
                screen->request_stats = 0;
                libc_sprintf(text, mp_player_details_ratio_format, stats[3], stats[4]);
                SETTEXT(screen->xDC, text);
                libc_sprintf(text, mp_player_details_ratio_format, stats[6], stats[7]);
                SETTEXT(screen->xE0, text);
                {
                    f32 part = (f32)stats[9] / (f32)(stats[8] > 0 ? stats[8] : 1);
                    libc_sprintf(text, mp_player_details_percent_format, stats[9], (s32)(part * 100.0f + 0.5f));
                }
                SETTEXT(screen->xE4, text);
                libc_sprintf(text, mp_player_details_number_format, 0);
                SETTEXT(screen->xEC, text);
                libc_sprintf(text, mp_player_details_number_format, stats[8]);
                SETTEXT(screen->xD8, text);
                {
                    Stat *st = mp_ladder_get_position(ladder, screen->account_id, 2, 0);

                    if (st != 0) {
                        libc_sprintf(text, mp_player_details_number_format, st->x1C);
                    } else {
                        text[0] = 0;
                    }
                    SETTEXT(screen->xD0, text);
                }
                v = mp_skill_level((f32)stats[2]) + 0x7570;
                if (v <= 0x7570) {
                    v = 0x7571;
                }
                SETTEXT(screen->xD4, mp_player_details_empty_label);
                screen->xBC->vt->set_state(screen->xBC, 2, 0);
                screen->xBC->vt->set_image(screen->xBC, v);
            }
        } else {
            screen->presence = 0;
            name = screen->name;
        }
        presence_info = mp_player_lookup_find_by_id(lookup, screen->account_id);
        if (presence_info != 0) {
            libc_strncpy(name, account->name, 0xE);
            screen->x27D = 0;
            screen->world_id = presence_info->world_id;
            if (presence_info->presence == 0) {
                screen->presence = 3;
            } else if (presence_info->presence == 1) {
                screen->presence = 2;
            }
        } else {
            screen->world_id = -1;
        }
        text_from_utf8_n_mp(mp_player_details_name_text, (u8 *)name, libc_strlen(name));
        mp_widget_set_fitted_text_unflagged(0.95f, mp_player_details_name_text, 0, screen->x240 | 0x11, screen->xC0);
        if (mp_session->account->account_id == screen->account_id) {
            SETLABEL(screen->xC4, 0xFAE);
            SETLABEL(screen->xC8, 0xFAC);
            screen->xF4->vt->set_state4(screen->xF4, 3, 0);
            screen->xF8->vt->set_state4(screen->xF8, 3, 0);
        } else if (screen->presence == 0) {
            SETLABEL(screen->xC4, 0xFAD);
            SETLABEL(screen->xC8, 0xFAD);
            screen->xF4->vt->set_state4(screen->xF4, 3, 0);
            screen->xF8->vt->set_state4(screen->xF8, 3, 0);
        } else if (screen->presence == 1) {
            SETLABEL(screen->xC4, 0xFAE);
            SETLABEL(screen->xC8, 0xF76);
            screen->xF4->vt->set_state4(screen->xF4, 3, 0);
            screen->xF8->vt->set_state4(screen->xF8, 3, 0);
        } else if (screen->presence == 2) {
            SETLABEL(screen->xC4, 0xFAE);
            SETLABEL(screen->xC8, 0xFAF);
            screen->xF8->vt->set_state4(screen->xF8, screen->x284 ? 3 : 4, 0);
        } else if (screen->presence == 3) {
            s32 ready = 0;

            if (screen->world_id >= 0) {
                u8 *game = mp_game_get_info(services->game, screen->world_id);
                if (game != 0) {
                    Widget settings;
                    mp_game_settings_construct(&settings);
                    mp_game_settings_load_from_game_info(&settings, game);
                    ready = mp_game_setting_value_get(&settings, mp_game_setting_index(0x44)) ? ready : 0;
                    if (!ready) {
                        mp_player_details_can_join(screen);
                    }
                    mp_game_settings_destructor(&settings, 2);
                }
            }
            if (ready) {
                SETLABEL(screen->xC4, 0xFAE);
                SETLABEL(screen->xC8, 0xFB0);
                screen->xF8->vt->set_state4(screen->xF8, 3, 0);
            } else {
                SETLABEL(screen->xC4, 0xFAE);
                SETLABEL(screen->xC8, 0xFB1);
                screen->xF8->vt->set_state4(screen->xF8, 3, 0);
            }
        }
    }
}
