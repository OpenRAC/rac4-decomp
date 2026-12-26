#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x64];
    f32 level;
} Type2;

typedef struct {
    u8 pad0[0xAC];
    Type2 *pvars;
} Type1;

u8 *weather_controller_moby = 0;

/* The float at +0x64 of the current object's data, or 1.0 when there is no object. */
f32 weather_get_level(void)
{
    Type1 *obj = (Type1 *)weather_controller_moby;

    if (obj == 0)
        return 1.0f;
    return obj->pvars->level;
}
