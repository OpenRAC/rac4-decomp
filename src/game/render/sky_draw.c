#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[6];
    s16 shell_count;
    s16 mode;
    s16 star_count;
    u8 padC[2];
    s16 unkE;
} SkyHeader;

void sky_generate_stars(s32, s32);
void sky_twinkle_stars(void);
void sky_rotate_shell(s32, s32);
void sky_draw_shell(s32 arg0);
void sky_draw_sprites(void);

extern s32 game_state;
extern s32 game_frame_count;
extern SkyHeader *sprite_state;
extern s32 sky_last_draw_frame;

/* Draws the sky: updates the stars, rotates and draws each shell, and draws the stars with the
   chosen shell. */
void sky_draw(void) {
    s32 has_stars;
    s32 star_shell;
    s32 frames;
    s32 i;

    has_stars = 0;
    if (sprite_state->star_count != 0) {
        has_stars = sprite_state->unkE >= 2;
    }
    star_shell = 0;
    if (has_stars) {
        if (sprite_state->mode == 0) {
            sky_generate_stars(sprite_state->star_count, 0);
        } else {
            sky_twinkle_stars();
        }
        star_shell = game_state == 6;
    }
    frames = game_frame_count - sky_last_draw_frame;
    if (frames >= 3) {
        frames = 2;
    }
    for (i = 0; i < sprite_state->shell_count; i++) {
        sky_rotate_shell(i, frames);
        sky_draw_shell(i);
        if (has_stars && i == star_shell) {
            sky_draw_sprites();
        }
    }
    sky_last_draw_frame = game_frame_count;
}
