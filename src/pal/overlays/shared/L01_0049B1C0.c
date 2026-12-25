#include "common.h"
#include "names/pal/game.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Type3 {
    u8 pad0[0x24];
    f32 f24;
} Type3;

typedef struct Type2 {
    u128 f0;
    u8 pad10[0x10];
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    u8 pad30[0x8];
    f32 f38;
    f32 f3C;
    u8 f40;
} Type2;

typedef struct Type1 {
    u8 pad0[0x10];
    u128 f10;
    u8 pad20[0x3];
    u8 f23;
    Type3 *f24;
    u8 pad28[0x8];
    u8 f30;
    u8 f31;
    u16 f32;
    u8 pad34[0x3C];
    f32 f70;
    u8 pad74[0x38];
    Type2 *fAC;
    u8 padB0[0x8];
    s32 fB8;
    u8 padBC[0x3C];
    f32 fF8;
} Type1;

extern Type1 *func_0046C1F0(s32 classId, s32 privateSize);
extern f32 rand_angle(void);
extern void func_00479580(void *arg0, s32 arg1);
extern void moby_set_state(void *object, u8 state, s32 type);
extern void moby_update_bounds(void *object);

/* Creates a class 0x268A object with 0x50 bytes of private state, sets its owner, position, colour and scale,
   fills the state block, then calls the state setter and the object init. */
Type1 *func_L01_0049B1C0(s32 owner, u128 pos, u128 dir, u8 kind, f32 scale, f32 f2C, f32 f3C)
{
    Type1 *moby;
    Type2 *vars;

    moby = func_0046C1F0(0x268A, 0x50);
    if (moby != NULL) {
        moby->fB8 = owner;
        moby->f10 = pos;
        moby->fF8 = rand_angle();
        moby->f30 = 0xFF;
        moby->f31 = 1;
        moby->f23 = moby->f32 = 0x40;
        moby->f70 = moby->f24->f24 * scale;
        func_00479580(moby, 0x80808080);
        vars = moby->fAC;
        vars->f0 = dir;
        vars->f38 = scale;
        vars->f2C = f2C;
        vars->f3C = f3C;
        vars->f20 = 1.0f;
        vars->f24 = 1.0f;
        vars->f28 = 1.0f;
        vars->f40 = kind;
        moby_set_state(moby, 0, -1);
        moby_update_bounds(moby);
    }
    return moby;
}
