/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { u8 f0[0x20]; } Entry;

typedef struct {
    Entry entries[8];
    s32 f100;
    s32 f104;
    u8 f108[8];
} Type1;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x2F10 - 0xB0];
    s32 f2F10;
} Hero46B5B8;

extern Type1 respawn_history[];
extern u8 D_00222010[8];
extern s32 int_wrap_range(void *, s32, s32, s32);
extern s32 func_0046B6D8(Entry *);

/* Walks a player's eight-entry ring backwards and returns the first usable entry away from the player. */
s32 func_0046B5B8(Entry **result, Hero46B5B8 *hero, Type1 *table) {
    s32 i;
    Entry *e;

    if (table == 0) {
        table = respawn_history;
        if (hero) {
            table += hero->f2F10;
        }
    }
    if (table->f104 > 0) {
        for (i = 0; i < table->f104; i++) {
            e = &table->entries[int_wrap_range(D_00222010, table->f100 - i, 0, 7)];
            if (hero) {
                vu0_q offset[1];
                offset[0] = vu0_sum_xy(vu0_square(vu0_sub_xyz(hero->position, *(vu0_q *)e)));
                if (vu0_read_x(offset[0]) < 4.0f) {
                    continue;
                }
            }
            if (func_0046B6D8(e)) {
                *result = e;
                return 1;
            }
        }
    }
    return 0;
}
