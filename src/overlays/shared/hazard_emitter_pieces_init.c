#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
extern u8 draw_camera;
extern u8 hazard_emitter_piece_motion[];
extern void effect_pieces_randomize_motion(u8 *, void *, s32, u8 *, s32);
typedef struct { s32 a; s32 b; u8 d; s32 c; u8 pad[0x30]; } EffectPiece;
/* Calls `effect_pieces_randomize_motion` with a two-entry array, then fills the two entries with x and y values
   from the two input arrays and clears their other fields. */
void hazard_emitter_pieces_init(EffectPiece *entries, s32 *x, s32 *y) {
    s32 i;
    effect_pieces_randomize_motion(&draw_camera, entries, 2, hazard_emitter_piece_motion, 1);
    for (i = 1; i >= 0; i--) {
        entries->d = 0;
        entries->c = 0;
        entries->a = *x++;
        entries->b = *y++;
        entries++;
    }
}
