#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    u8 pad4[0x10];
    s32 f14;
    s32 f18;
    u8 pad1C[0x38];
} Type1;

typedef struct {
    u8 pad0[0x25CC];
    s32 f25CC;
    u8 pad25D0[0x850];
    f32 f2E20;
} Type2;

extern void *local_hero_get(s32 arg0);
extern s32 func_0053F550(void *object);
extern s32 pending_game_state;
extern s32 is_online_game;
extern Type1 D_2F32B8[];

/* Returns whether a player may use the menu: a global state must be -2, and unless owner matches
   the record's allowed owner there must be no lock, with further checks that the hero is alive
   and not in certain states. */
s32 func_00497458(s32 player, s32 owner) {
    Type1 *record = &D_2F32B8[player];
    Type2 *hero = local_hero_get(player);
    s32 state;

    if (pending_game_state != -2) {
        return 0;
    }
    if (owner == 0 || owner != record->f18) {
        if (record->f14 != 0) {
            return 0;
        }
        if (is_online_game != 1 && record->f0 == 1 && hero != 0) {
            if (hero->f2E20 <= 0.0f) {
                return 0;
            }
            state = hero->f25CC;
            if (state == 0x39 || state == 0x68 || state == 0x6A || state == 0x76 ||
                state == 0x7A || state == 0x7B || state == 0x7E || state == 0x7F ||
                state == 0x94 || state == 0x99 || func_0053F550(hero) != 0) {
                return 0;
            }
        }
    }
    return 1;
}
