/* cflags: @divpad */
#include "common.h"
#include "names/game.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s16 fadeStep;
    u8 unk2;
    u8 unk3;
} ParticleParams;

typedef struct {
    u8 pad0[2];
    u8 unk2;
    u8 unk3;
    s32 color;
    u8 random;
    u8 unk9;
    s16 frames;
    f32 range;
    u128 position;
    ParticleParams params;
} Particle3E;

extern u8 *func_00490968(s32);
extern s32 rand_below(s32);
extern u8 *D_00298A50[];
f32 D_0021EEB4 = 0;

/* Initialize the position, palette and fade step of a type 0x3E particle. */
Particle3E *func_L01_005CA0A0(u128 *src, s32 count, s32 kind, s32 extra)
{
    Particle3E *e = (Particle3E *)func_00490968(0x3E);

    if (e != NULL) {
        ParticleParams *sub;

        e->position = *src;
        e->range = 30000.0f;
        e->color = 0x7F7F4040;
        e->unk9 = 0x44;
        e->unk3 = 0x48;
        sub = &e->params;
        D_0021EEB4 = 30000.0f;
        e->random = rand_below(0xFF);
        sub->unk2 = kind;
        sub->unk3 = extra;
        if (kind >= 2) {
            kind = 0;
        }
        e->unk2 = D_00298A50[0][kind];
        e->frames = count;
        e->params.fadeStep = 127.0f / count;
    }
    return e;
}
