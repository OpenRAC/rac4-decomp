#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 f0[0x100];
    s32 f100;
    s32 f104;
    u8 f108[8];
} Type1;

extern s32 func_0046B5B8(void **, void *, Type1 *);
extern void *local_hero_get(s32 arg0);
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern Type1 respawn_history[];

/* Returns a safe point to put a player back at: an entry of the position history of this or
   another player that passes the checks, else the player's newest entry, else 0. */
void *func_0046B4E0(u8 *hero) {
    void *out;
    void *other;
    Type1 *history;

    other = 0;
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        other = local_hero_get(*(s32 *)(hero + 0x2F10) == 0);
    }
    if (other != 0 && func_0046B5B8(&out, other, 0) != 0) {
        return out;
    }
    if (func_0046B5B8(&out, other, &respawn_history[*(s32 *)(hero + 0x2F10)]) != 0) {
        return out;
    }
    history = &respawn_history[*(s32 *)(hero + 0x2F10)];
    if (history->f104 > 0) {
        return history->f0 + (history->f100 << 5);
    }
    return 0;
}
