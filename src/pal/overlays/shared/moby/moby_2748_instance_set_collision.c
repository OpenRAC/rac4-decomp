#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad00[0x10];
    u32 value;
} ObjectData;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[3];
    ObjectData *data;
    u8 pad28[0x70];
    u32 value;
    u8 pad9C[0x20];
    s16 id;
} Object;

Object *D_0021EAA0 = NULL;

void moby_2748_instance_set_collision(s32 enabled)
{
    Object *obj = D_0021EAA0;

    if (!obj || obj->state == 0xFE || obj->state == 0xFD || obj->id != 0x2748)
        return;

    if (enabled)
        obj->value = obj->data->value;
    else
        obj->value = 0;
}
