#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Type3 {
    u8 pad0[0x24];
    f32 scale;
} Type3;

typedef struct Type2 {
    u128 direction;
    u8 pad10[0x10];
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    u8 pad30[0x8];
    f32 scale;
    f32 f3C;
    u8 kind;
} Type2;

typedef struct Type1 {
    u8 pad0[0x10];
    u128 position;
    u8 pad20[0x3];
    u8 f23;
    Type3 *model_class;
    u8 pad28[0x8];
    u8 f30;
    u8 f31;
    u16 f32;
    u8 pad34[0x3C];
    f32 scale;
    u8 pad74[0x38];
    Type2 *pvars;
    u8 padB0[0x8];
    s32 owner;
    u8 padBC[0x3C];
    f32 roll;
} Type1;

extern Type1 *moby_spawn_pal(s32 classId, s32 privateSize);
extern f32 rand_angle(void);
extern void moby_set_rgb_packed_ntsc(void *arg0, s32 arg1);
extern void moby_set_state(void *object, u8 state, s32 type);
extern void moby_update_bounds(void *object);

/* Creates a class 0x268A object with 0x50 bytes of private state, sets its owner, position, colour and scale,
   fills the state block, then calls the state setter and the object init. */
Type1 *combat_bot_shot_spawn(s32 owner, u128 pos, u128 dir, u8 kind, f32 scale, f32 f2C, f32 f3C)
{
    Type1 *moby;
    Type2 *vars;

    moby = moby_spawn_pal(0x268A, 0x50);
    if (moby != NULL) {
        moby->owner = owner;
        moby->position = pos;
        moby->roll = rand_angle();
        moby->f30 = 0xFF;
        moby->f31 = 1;
        moby->f23 = moby->f32 = 0x40;
        moby->scale = moby->model_class->scale * scale;
        moby_set_rgb_packed_ntsc(moby, 0x80808080);
        vars = moby->pvars;
        vars->direction = dir;
        vars->scale = scale;
        vars->f2C = f2C;
        vars->f3C = f3C;
        vars->f20 = 1.0f;
        vars->f24 = 1.0f;
        vars->f28 = 1.0f;
        vars->kind = kind;
        moby_set_state(moby, 0, -1);
        moby_update_bounds(moby);
    }
    return moby;
}
