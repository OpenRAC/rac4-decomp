#include "common.h"
#include "pal/moby_hit_lookup.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern void moby_set_state(void *object, u8 state, s32 type);
extern s32 sound_play_moby(s32, s32, void *);
extern void moby_break_into_pieces(u8 *, s32, u128, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32,
                          s32, s32, u8 *, s32);
extern void moby_delete(void *);

/* Calls `moby_set_state` when byte +0x20 is 0; then, if the hit record in slot +0x2C of `hit_records` points back at the moby and `moby_damage_get` accepts it, calls `sound_play_moby`, `moby_break_into_pieces` with fixed values and `moby_delete`. */
void explode_on_hit_moby_update(u8 *moby) {
    u8 *hit;

    if (moby[0x20] == 0) {
        moby_set_state(moby, 1, -1);
    }
    if (moby[0x2C] == 0xFF || (&hit_records[0] + moby[0x2C])->moby != moby) {
        hit = NULL;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != NULL) {
        sound_play_moby(0, 0, moby);
        moby_break_into_pieces(moby, -1, 0, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f,
                      0, 3, 0, 0);
        moby_delete(moby);
    }
}
