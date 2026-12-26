/* cflags: -G0 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Vars {
    f32 offset_x;
    f32 offset_y;
    f32 offset_z;
    s32 target;
    f32 angle;
    f32 wobble_angle;
    s16 scale;
    s16 fade_step;
    s16 mode;
} Vars;

extern u8 *trail_piece_particle_textures;

extern u8 *particle_alloc(s32);
extern s32 rand_below(s32);

/* Spawns a particle of type 0x43 at pos with a lifetime, a mode, a color tint and an optional
   offset; mode 0 also gets the alpha step that fades it out over its life. Returns it, or 0. */
u8 *particle_spawn_trail_piece(s32 target, vu0_q *pos, s32 duration, s32 mode, s32 colour, vu0_q *offset, f32 angle, f32 wobble_angle) {
    u8 *particle = particle_alloc(0x43);
    Vars *vars;

    if (particle != NULL) {
        *(vu0_q *)(particle + 0x10) = *pos;
        vars = (Vars *)(particle + 0x20);
        vars->target = target;
        vars->angle = angle;
        vars->wobble_angle = wobble_angle;
        particle[1] = 0;
        *(s32 *)(particle + 4) = colour | 0x409B9B00;
        particle[9] = 0x44;
        particle[3] = 0x48;
        *(f32 *)(particle + 0xC) = 52500.0f;
        particle[8] = rand_below(0xFF);
        vars->mode = mode;
        vars->scale = 0;
        if (mode == 0) {
            particle[2] = trail_piece_particle_textures[0];
        } else {
            particle[2] = trail_piece_particle_textures[1];
        }
        if (mode == 0) {
            vars->fade_step = 127.0f / duration;
        }
        if (offset != NULL) {
            vec_unpack(&vars->offset_x, *offset);
        }
        *(s16 *)(particle + 0xA) = duration;
    }
    return particle;
}
