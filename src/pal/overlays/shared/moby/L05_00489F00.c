#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 D_0021E714;
extern s32 D_0021E718;
extern void func_00484A60(u8 *);
extern void func_00489328(u8 *, f32, f32, f32, f32);
extern void func_00489438(u8 *, f32, f32, f32);
extern u8 func_004887D8(s32, s32);
extern s32 moby_pool_release(void *);
extern void moby_set_state(void *, u8, s32);

/* Set movement parameters and enter state 2 with positive starting health. */
s32 func_L05_00489F00(u8 *obj)
{
    u8 *vars = *(u8 **)(obj + 0xAC);
    s32 health;

    if (D_0021E714 == 0 && D_0021E718 == 1)
        obj[0x64] = 0;
    func_00484A60(obj);
    func_00489328(obj, 0.7f, 0.1f, 0.8f, 1.5f);
    func_00489438(obj, 0.010053097f, 0.010053097f, 0.25132743f);
    *(s32 *)(vars + 0x60) = 0x910;
    *(f32 *)(vars + 0x70) = 0.75f;
    *(f32 *)(vars + 0x74) = 1.25f;
    *(s32 *)(vars + 0x84) = 0;
    *(u16 *)(obj + 0x34) &= ~0x100;
    func_004887D8((s32)obj, 0);

    health = *(s32 *)(vars + 0x214) < 1 ? 1 : *(s32 *)(vars + 0x214);
    vars[0x246] = 0;
    *(s32 *)(vars + 0x224) = 0;
    *(s32 *)(vars + 0x214) = health;
    *(f32 *)(vars + 0x210) = (f32)health;
    vars[0x218] = vars[0x218] == 0 ? 5 : vars[0x218];
    *(s32 *)(vars + 0x58) = 4;
    vars[0x50] = 0;
    *(u16 *)(obj + 0x36) |= 0x10;
    *(f32 *)(obj + 0x70) = *(f32 *)(*(u8 **)(obj + 0x24) + 0x24) * 1.5f;
    moby_pool_release(obj);
    moby_set_state(obj, 2, -1);
    return 1;
}
