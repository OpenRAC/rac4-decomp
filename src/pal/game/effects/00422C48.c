/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/pal/game.h"

typedef int vu0_q __attribute__((mode(TI)));

typedef struct {
    vu0_q velocity;
    f32 angle0, angle1;
    s16 life0, life1;
    s16 size0, size1;
    u32 colors[4];
    s32 type;
    s32 owner;
    s32 target;
    s16 f3C, f3E;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[3];
    u8 alpha;
    u8 pad24[0xC];
    u8 f30;
    u8 f31;
    s16 f32;
    u8 pad34[0x2C];
    void *f60;
    u8 pad64[0xC];
    f32 scale;
    u8 pad74[0x38];
    Vars *vars;
} Moby;

extern u8 *func_0046C1F0(s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void func_00470990(void *, s32, s32, s32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E40(s32);
extern void moby_update_bounds(void *);

Moby *func_00422C48(vu0_q *pos, vu0_q *vel, s32 life, s32 type, s32 owner, void *callback, const u32 *colors, s32 target, f32 scale, f32 size, s16 a9, s16 a10) STACK_ARGS;

/* Spawns a particle moby with random spin, the given colours and lifetime. */
Moby *func_00422C48(vu0_q *pos, vu0_q *vel, s32 life, s32 type, s32 owner, void *callback,
                    const u32 *colors, s32 target, f32 scale, f32 size, s16 a9, s16 a10)
{
    Moby *moby = (Moby *)func_0046C1F0(0x1A50, 0x80);
    Vars *vars;
    s32 start, end;

    if (moby != 0) {
        vars = moby->vars;
        moby->f30 = 0xFF;
        moby->f32 = 0xFF;
        moby->f31 = 1;
        moby->alpha = 0x80;
        vars->owner = owner;
        vars->target = target;
        moby->scale *= scale;
        vars->f3C = a9;
        vars->f3E = a10;
        if (colors != 0) {
            copy_aligned(vars->colors, colors, 0x10);
        } else {
            vars->colors[0] = 0x2FFFFFFF;
            vars->colors[1] = 0x2F808080;
            vars->colors[2] = 0x2FC0C0C0;
            vars->colors[3] = 0x2F404040;
        }
        func_00470990(moby, 0x7F, 0x7F, 0x7F);
        moby->position = *pos;
        vars->velocity = *vel;
        vars->angle0 = func_00472EB8(0.12566371f, 0.25132743f);
        vars->angle1 = func_00472EB8(0.12566371f, 0.25132743f);
        vars->life0 = life;
        vars->life1 = life;
        vars->type = type;
        if (type == 3) {
            vars->type = func_00472E40(3);
        }
        start = moby->scale * 128.0f;
        end = size * 128.0f;
        vars->size1 = end;
        vars->size0 = start;
        moby->f60 = callback;
        moby_update_bounds(moby);
    }
    return moby;
}
