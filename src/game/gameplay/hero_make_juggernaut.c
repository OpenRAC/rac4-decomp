#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec;

typedef struct {
    u8 pad0[0x10];
    Vec f10;
    u8 pad20[3];
    u8 alpha;
    u8 pad24[0x10];
    u16 mode_flags;
    u16 f36;
    u8 pad38[0x86];
    u8 fBE;
} Moby;

typedef struct {
    s32 pad0;
    s32 *f4;
} Holder;

typedef struct {
    u8 pad0[0x408];
    s16 shield_timer;
    s16 damage_boost_timer;
    u8 pad40C[4];
    s16 reveal_timer;
    u8 pad412[0x1FCA - 0x412];
    u16 f1FCA;
    u8 pad1FCC[0x22F0 - 0x1FCC];
    s32 weapon_moby;
    u8 pad22F4[0x2318 - 0x22F4];
    s32 weapon_id;
    u8 pad231C[0x266D - 0x231C];
    u8 is_local;
    u8 pad266E[0x26E4 - 0x266E];
    s32 inventory;
    u8 pad26E8[0x2E20 - 0x26E8];
    f32 health;
    u8 pad2E24[0x2EF0 - 0x2E24];
    Moby *moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 player_index;
    s32 team;
    u8 pad2F18[0x2F24 - 0x2F18];
    f32 max_health;
    Holder *net_player;
    u8 pad2F2C[0x2FB0 - 0x2F2C];
    f32 damage_multiplier;
    s32 f2FB4;
} Hero;

typedef struct Player Player;

typedef struct {
    u8 pad0[0x4C];
    void *(*f4C)(Player *);
} PlayerVt;

struct Player {
    u8 pad0[0x14];
    PlayerVt *vt;
    u8 pad18[0x31F0 - 0x18];
};

typedef struct {
    u8 pad0[0xFA];
    u8 fFA[1];
} Account;

typedef struct {
    u8 pad0[0x34];
    s8 f34;
} Mode;

extern Hero *hero_list[];
extern char juggernaut_text_placeholder[];
extern char juggernaut_message_format[];
extern char juggernaut_message_text[];
typedef struct {
    s32 v;
} Accounts;

extern Accounts match_setup;
extern s32 *hero_count_ptr;
extern Player local_heroes[];
typedef struct {
    Moby *moby;
} Marker;

Marker juggernaut_announce_moby = { 0 };
extern Mode *match_rules;

extern void hero_end_juggernaut(Hero *);
extern const char *text_get(s32);
extern s32 libc_strstr(const char *, const char *);
extern void libc_sprintf(char *, const char *, ...);
extern void hud_popup_show_message_forward(void *, char *);

extern void sound_play_moby(s32, s32, Moby *);
extern void inventory_remove_all_mods(s32, s32);
extern s32 weapon_is_owned(s32, s32);
extern void weapon_set_level(s32, s32, s32);
extern void weapon_unlock(s32, s32, s32);
extern void voice_set_team_channel(s32);

/* Takes the hero over: puts every hero down, names it, and hands it its weapons back. */
void hero_make_juggernaut(Hero *hero) {
    s32 index = -1;
    s32 i;
    Hero *other;
    Player *player;

    for (i = 0; other = hero_list[i], i < 10; i++) {
        if (other != 0) {
            if (hero == other) {
                index = i;
            }
            hero_end_juggernaut(other);
        }
    }
    if (libc_strstr(text_get(0x3399), juggernaut_text_placeholder) != 0) {
        libc_sprintf(juggernaut_message_text, text_get(0x3399), match_setup.v + hero->player_index * 16);
    } else {
        libc_sprintf(juggernaut_message_text, juggernaut_message_format, match_setup.v + hero->player_index * 16, text_get(0x3399));
    }
    for (i = 0, player = local_heroes; i < *hero_count_ptr; i++, player = &local_heroes[i]) {
        hud_popup_show_message_forward(player->vt->f4C(player), juggernaut_message_text);
    }
    if (juggernaut_announce_moby.moby != 0) {
        juggernaut_announce_moby.moby->f10 = hero->moby->f10;
        sound_play_moby(0, 0, juggernaut_announce_moby.moby);
    }
    hero->max_health = 200.0f;
    hero->health = 100.0f;
    inventory_remove_all_mods(hero->inventory, 1);
    for (i = 2; i < 20; i++) {
        if (weapon_is_owned(hero->inventory, i) & 0xFF) {
            weapon_set_level(hero->inventory, i, 0);
            weapon_unlock(hero->inventory, i, hero->weapon_id == i ? hero->weapon_moby : 0);
        }
    }
    hero->team = 1;
    *(u8 *)(match_setup.v + index + 0xFA) = 1;
    if (hero->team == 0) {
        hero->moby->fBE |= 0x10;
        hero->moby->fBE &= 0xF7;
    } else if (hero->team == 1) {
        hero->moby->fBE |= 8;
        hero->moby->fBE &= 0xEF;
    } else {
        hero->moby->fBE &= 0xF7;
        hero->moby->fBE &= 0xEF;
    }
    hero->f1FCA = hero->team;
    if (hero->net_player != 0 && hero->net_player->f4 != 0) {
        hero->net_player->f4[0x10] = hero->team;
    }
    if (hero->is_local != 0) {
        voice_set_team_channel(0);
    }
    hero->damage_multiplier = 1.0f;
    hero->shield_timer = 0;
    hero->f2FB4 = 0;
    hero->damage_boost_timer = 0;
    hero->moby->alpha = 0x80;
    if (match_rules->f34 != 0 && hero->moby->alpha > 0x80) {
        hero->moby->f36 |= 8;
    }
    hero->reveal_timer = 0xB4;
}
