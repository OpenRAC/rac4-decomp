#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 entries[0x100];
    s32 newest_index;
    s32 entry_count;
    u8 f108[8];
} RespawnHistory;

extern s32 respawn_history_find(void **, void *, RespawnHistory *);
extern void *local_hero_get(s32 arg0);
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern RespawnHistory respawn_history[];

/* Returns a safe point to put a player back at: an entry of the position history of this or
   another player that passes the checks, else the player's newest entry, else 0. */
void *respawn_point_get(u8 *hero) {
    void *out;
    void *other;
    RespawnHistory *history;

    other = 0;
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        other = local_hero_get(*(s32 *)(hero + 0x2F10) == 0);
    }
    if (other != 0 && respawn_history_find(&out, other, 0) != 0) {
        return out;
    }
    if (respawn_history_find(&out, other, &respawn_history[*(s32 *)(hero + 0x2F10)]) != 0) {
        return out;
    }
    history = &respawn_history[*(s32 *)(hero + 0x2F10)];
    if (history->entry_count > 0) {
        return history->entries + (history->newest_index << 5);
    }
    return 0;
}
