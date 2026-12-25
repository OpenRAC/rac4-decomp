#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[6];
    s16 count;
    s16 mode;
    s16 unkA;
    u8 padC[2];
    s16 unkE;
} Type1;

void func_004DE880(s32, s32);
void func_004DEAE0(void);
void func_004DEBA0(s32, s32);
void sky_draw_shell(s32 arg0);
void func_004DF468(void);

extern s32 game_state;
extern s32 game_frame_count;
extern Type1 *sprite_state;
extern s32 D_00221CFC;

/* Draws the sky: updates the stars, rotates and draws each shell, and draws the stars with the
   chosen shell. */
void func_004DEDD8(void) {
    s32 has_stars;
    s32 star_shell;
    s32 frames;
    s32 i;

    has_stars = 0;
    if (sprite_state->unkA != 0) {
        has_stars = sprite_state->unkE >= 2;
    }
    star_shell = 0;
    if (has_stars) {
        if (sprite_state->mode == 0) {
            func_004DE880(sprite_state->unkA, 0);
        } else {
            func_004DEAE0();
        }
        star_shell = game_state == 6;
    }
    frames = game_frame_count - D_00221CFC;
    if (frames >= 3) {
        frames = 2;
    }
    for (i = 0; i < sprite_state->count; i++) {
        func_004DEBA0(i, frames);
        sky_draw_shell(i);
        if (has_stars && i == star_shell) {
            func_004DF468();
        }
    }
    D_00221CFC = game_frame_count;
}
