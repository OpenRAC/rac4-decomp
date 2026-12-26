#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xAC];
    u8 *vars;
    u8 pad1[0x100 - 0xB0];
} LinkedTurretMoby;

extern s32 moby_is_class_0cbe(u8 *object);
extern s32 moby_is_class_1a47(u8 *object);
extern LinkedTurretMoby *moby_array_short;
extern u8 *D_38F118[];

// Pick this object's value from the per-kind table of its linked entry, or its own field when unlinked.
s32 node_turret_get_team_color(u8 *obj) {
    s32 r = -1;

    if (*(s32 *)(obj + 0x33C) >= 0) {
        if (moby_is_class_0cbe((u8 *)moby_array_short + (*(s32 *)(obj + 0x33C) << 8)) != 0) {
            r = *(s32 *)((u32)D_38F118[0] + (*(s32 *)(moby_array_short[*(s32 *)(obj + 0x33C)].vars + 0x1C) << 2) + 0x80);
        } else if (moby_is_class_1a47((u8 *)moby_array_short + (*(s32 *)(obj + 0x33C) << 8)) != 0) {
            r = *(s32 *)((u32)D_38F118[0] + (*(s32 *)(moby_array_short[*(s32 *)(obj + 0x33C)].vars + 0x2C) << 2) + 0xA0);
        }
    } else {
        r = *(s32 *)(obj + 0x31C);
    }
    return r;
}
