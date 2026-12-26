#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x3C];
    u8 *moby;
} Target;

extern Target damage_queue[];

extern void func_0056D8F8(u8 *, u8 *);
extern s32 func_005340D0(s16 *);
extern u8 *func_0056AF78(u8 *, s32, s32);
extern void func_0056D6D0(u8 *, s32, s32, s32);
extern void func_005FD288(s32, s32, u8 *);
extern void func_00568B98(u8 *, s32, s32);

/* Applies a hit to the health at vars+0x50 with a short invulnerability timer, and sets state 5
   when health runs out. Always returns 0. */
s32 wave_spawner_take_damage(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *hit;
    s32 damage;

    func_0056D8F8(moby, vars + 0xE0);
    func_005340D0((s16 *)(vars + 0x7A));
    if (moby[0x2C] == 0xFF || (&damage_queue[0] + moby[0x2C])->moby != moby) {
        hit = NULL;
    } else {
        hit = func_0056AF78(moby, 0x1800, 0);
    }
    if (hit != NULL && *(s16 *)(vars + 0x7A) == 0) {
        damage = *(f32 *)(hit + 0x2C);
        *(s16 *)(vars + 0x7A) = 0xA;
        *(f32 *)(vars + 0x50) -= damage;
        func_0056D6D0(moby, 1, 0, 0);
        func_005FD288(1, 0, moby);
    }
    moby[0x2C] = 0xFF;
    if (*(f32 *)(vars + 0x50) <= 0.0f) {
        func_00568B98(moby, 5, -1);
    }
    return 0;
}
