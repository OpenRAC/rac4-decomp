/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 size;
    s16 type;
    s16 pad;
} BoltDropKind;

extern BoltDropKind bolt_drop_kinds[];
void thrown_piece_spawn(s32, s32, vu0_q);

/* Splits an amount into drops of the listed sizes and returns what is left. */
s32 bolt_drops_spawn(vu0_q *velocity, s32 amount, s32 count) {
    vu0_q v = *velocity;
    s32 i = 0;

    v = vu0_scale_xyz(v, vu0_const_x(0x3A800000));
    while (count != 0 && amount > 0 && i < 10) {
        s32 size = bolt_drop_kinds[i].size;

        if (size < amount || (amount == size && count == 1 && i != 9)) {
            amount -= size;
            thrown_piece_spawn(size, bolt_drop_kinds[i].type, v);
            count--;
        } else {
            i++;
        }
    }
    {
        s32 type = bolt_drop_kinds[9].type;
        s32 size = bolt_drop_kinds[9].size;

        while (count != 0) {
            thrown_piece_spawn(size, type, v);
            amount -= size;
            count--;
        }
    }
    return amount;
}
