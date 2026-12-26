#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    struct Vars *vars;
} Moby;

struct Vars {
    u8 pad00[0x1A];
    u16 spawned;
};

typedef struct {
    u8 pad00[2];
    u8 frame;
} Texture;

typedef struct {
    u8 pad00[2];
    u8 frame;
    u8 size;
    u8 pad04[5];
    u8 glow;
} Particle;

extern Texture *particle_texture_table[];
extern s32 rand_int(s32, s32);
extern Particle *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* Spawns one bright flash at the moby and three smoke puffs that shrink as they go. */
void surface_mark_spawn_flash(Moby *moby)
{
    vu0_q v[2];
    struct Vars *vars = moby->vars;
    Particle *particle, *puff;
    f32 size;
    f32 width;
    s32 i;

    v[0] = moby->position;
    qzero_r(&v[1]);
    particle = particle_spawn_size_color_blend(&v[0], &v[1], 0x32, rand_int(-1, 1), 0xFF000000, 0, 315000.0f, 525000.0f, 0.0f, 0);
    if (particle != 0) {
        particle->glow = 0xF2;
        particle->frame = particle_texture_table[0x5C]->frame;
        particle->size = 0x44;
        vars->spawned++;
    }
    size = 2.0f;
    width = 3.7f;
    for (i = 0; i < 3; i++) {
        puff = particle_spawn_size_color_blend(&v[0], &v[1], 0xF, rand_int(-2, 2), 0xFFBBBBBB, 0x00BBBBBB,
                                 size * 210000.0f, width * 210000.0f, 0.0f, 0);
        size -= 0.4f;
        width -= 0.4f;
        if (puff != 0) {
            puff->glow = 0xF2;
            puff->frame = particle_texture_table[0x5C]->frame;
            puff->size = 0x44;
            vars->spawned++;
        }
    }
}
