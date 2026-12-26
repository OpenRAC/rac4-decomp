#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x18];
    s32 a;
    u8 pad1C[0xC];
    s32 b;
    u8 pad2C[0xC];
    s32 c;
    u8 pad3C[0xC];
    s32 d;
    u8 pad4C[0xC];
    s32 e;
    u8 pad5C[0xC];
    s32 f;
    u8 pad6C[0xC];
    s32 g;
    u8 pad7C[0xC];
    s32 h;
    u8 pad8C[0xC];
    s32 i;
    u8 pad9C[0xC];
    u8 j;
    u8 padA9[0xB];
    u8 k;
} Options;

typedef struct {
    s32 a[8];
    s32 b[8];
    s32 c[8];
    s32 d[8];
    s32 e[8];
    s32 f[8];
    s32 g[8];
    s32 h[8];
    s32 i[8];
    u8 j[8];
    u8 k[8];
    s32 l;
    s32 m;
    s32 n;
    s32 o;
} Defaults;

extern Options game_settings;
extern Defaults player_option_slots;

/* Gives all eight players the options of the first one. */
void player_options_copy_from_first(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        player_option_slots.a[i] = game_settings.a;
        player_option_slots.b[i] = game_settings.b;
        player_option_slots.c[i] = game_settings.c;
        player_option_slots.d[i] = game_settings.d;
        player_option_slots.e[i] = game_settings.e;
        player_option_slots.f[i] = game_settings.f;
        player_option_slots.g[i] = game_settings.g;
        player_option_slots.h[i] = game_settings.h;
        player_option_slots.i[i] = game_settings.i;
        player_option_slots.j[i] = game_settings.j;
        player_option_slots.k[i] = game_settings.k;
    }
    player_option_slots.l = -1;
    player_option_slots.m = -1;
    player_option_slots.n = -1;
    player_option_slots.o = -1;
}
