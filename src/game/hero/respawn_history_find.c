/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { u8 f0[0x20]; } RespawnEntry;

typedef struct {
    RespawnEntry entries[8];
    s32 newest_index;
    s32 entry_count;
    u8 f108[8];
} RespawnHistory;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x2F10 - 0xB0];
    s32 player_index;
} Hero;

extern RespawnHistory respawn_history[];
extern u8 D_00222010[8];
extern s32 int_wrap_range(void *, s32, s32, s32);
extern s32 respawn_point_validate(RespawnEntry *);

/* Walks a player's eight-entry ring backwards and returns the first usable entry away from the player. */
s32 respawn_history_find(RespawnEntry **result, Hero *hero, RespawnHistory *table) {
    s32 i;
    RespawnEntry *e;

    if (table == 0) {
        table = respawn_history;
        if (hero) {
            table += hero->player_index;
        }
    }
    if (table->entry_count > 0) {
        for (i = 0; i < table->entry_count; i++) {
            e = &table->entries[int_wrap_range(D_00222010, table->newest_index - i, 0, 7)];
            if (hero) {
                vu0_q offset[1];
                offset[0] = vu0_sum_xy(vu0_square(vu0_sub_xyz(hero->position, *(vu0_q *)e)));
                if (vu0_read_x(offset[0]) < 4.0f) {
                    continue;
                }
            }
            if (respawn_point_validate(e)) {
                *result = e;
                return 1;
            }
        }
    }
    return 0;
}
