#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

s32 D_L15_002221F0 = 0;

extern s32 random_next_int(void);
extern void moby_joint_world_position_pal(void *, s32, void *);
extern void *spark_pool_alloc(void);

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 size;
    s32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    s32 color0;
    s32 color1;
    s32 kind;
    f32 f30;
    f32 f34;
    f32 f38;
    s32 f3C;
    u8 pos[0x10];
} Particle;

static inline f32 randf(void) {
    return (f32)(random_next_int() % 0x8000) * (1.0f / 0x8000);
}

/* Spawns a particle for an object with random speed, angle, colours and size. */
void muzzle_spark_spawn(u8 *moby, s32 side) {
    Particle *p = spark_pool_alloc();
    u8 *vars;
    s32 shade;
    s32 c0;
    s32 c1;
    s32 lo;

    if (D_L15_002221F0 == 0 && p != NULL) {
        vars = *(u8 **)(moby + 0xAC);
        shade = random_next_int() % 255;
        p->f0 = randf();
        p->f4 = randf() * 6.2831855f;
        p->f8 = randf() * 0.06283186f + 0.0017453294f;
        p->size = randf() * 0.00006981317f + 0.0000069813173f;
        p->f10 = 0;
        p->f14 = 0.0005f;
        p->f18 = randf() * 0.0125f * *(f32 *)(vars + 0x1B4) + 0.005f;
        p->f1C = randf();
        p->f20 = 0.01f;
        if (moby[0x69] == 3) {
            p->color0 = 0xFF001F;
            p->color1 = (shade << 8) | (shade | -65409LL);
        } else {
            p->color0 = 0xFF0000;
            p->color1 = (shade << 8) | (shade | -65536LL);
        }
        p->kind = side;
        p->f34 = 2.0f * randf() * 3.1415927f;
        p->f30 = randf() * 0.03141593f + 0.00034906587f;
        p->f38 = *(f32 *)(vars + 0x1B4);
        p->f3C = 1;
        if (p->kind != 0) {
            moby_joint_world_position_pal(moby, 3, p->pos);
        } else {
            moby_joint_world_position_pal(moby, 2, p->pos);
        }
    }
}
