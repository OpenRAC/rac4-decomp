/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s16 fadeStep;
    u8 kind;
    u8 unk3;
} ParticleParams;

typedef struct {
    u8 pad0[2];
    u8 sprite;
    u8 unk3;
    s32 color;
    u8 random;
    u8 unk9;
    s16 frames;
    f32 range;
    u128 position;
    ParticleParams params;
} Particle3E;

extern u8 *particle_alloc(s32);
extern s32 rand_below(s32);
extern u8 *D_L01_00298B50[];
f32 D_L01_0021EF34 = 0;

/* Initialize the position, palette and fade step of a type 0x3E particle. */
Particle3E *particle_type_62_spawn(u128 *src, s32 count, s32 kind, s32 extra)
{
    Particle3E *e = (Particle3E *)particle_alloc(0x3E);

    if (e != NULL) {
        ParticleParams *sub;

        e->position = *src;
        e->range = 30000.0f;
        e->color = 0x7F7F4040;
        e->unk9 = 0x44;
        e->unk3 = 0x48;
        sub = &e->params;
        D_L01_0021EF34 = 30000.0f;
        e->random = rand_below(0xFF);
        sub->kind = kind;
        sub->unk3 = extra;
        if (kind >= 2) {
            kind = 0;
        }
        e->sprite = D_L01_00298B50[0][kind];
        e->frames = count;
        e->params.fadeStep = 127.0f / count;
    }
    return e;
}
