#include "pal/spawn_slot.h"
#include "pal/station_shape.h"

typedef long long s128;

typedef struct Hero {
    u8 pad0[0xA8];
    f32 fA8;
    u8 padAC[0x2EF0 - 0xAC];
    void *f2EF0;
} Hero;

extern Hero *func_00511CC0(s32);
extern s32 func_L01_00571E30(void *first, void *context, void *second, s128 *output, void *settings);
extern u8 D_003B74B8[];
extern u8 D_0024B080[];

/* Check the arguments, get a position from hero 0's 0x2EF0 object (fetched twice) and owner+0x2A0, pass it to func_L01_0056F3C0, then set up D_24B080 at its x/y and test it against D_0024B080. */
u8 *func_L01_0056F160(SpawnSlot *actor, u8 *target, u8 *owner)
{
    vu0_q pos;
    u8 *result;

    if (actor == NULL || target == NULL || owner == NULL)
        return 0;
    if (actor->f0 <= 0 && actor->f4 == -1)
        return 0;
    if (!func_L01_00571E30(func_00511CC0(0)->f2EF0, owner + 0x2A0, func_00511CC0(0)->f2EF0, (s128 *)&pos, D_003B74B8))
        return 0;
    result = func_L01_0056F3C0(pos, actor, target, owner);
    if (result == 0)
        return 0;
    func_L01_00573B80((Vec3Obj *)D_24B080, vec_x(pos), vec_y(pos), 1.0f);
    func_L01_00572B30(D_24B080, D_0024B080, func_00511CC0(0)->fA8, 0);
    return result;
}
