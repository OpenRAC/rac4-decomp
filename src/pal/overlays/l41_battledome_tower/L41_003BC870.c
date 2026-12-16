#include "vu0.h"
#include "ee_color.h"
typedef struct { f32 x, y, z, w; } Vec;
typedef struct { u32 word; u32 color; u8 age; u8 pad[3]; f32 life; vu0_q pos; Vec velocity; } Effect;
typedef struct { u8 pad[0x30]; Effect *items[8]; u8 rest[3]; u8 mode; } State;
typedef struct { u8 pad[0xAC]; State *state; } Obj;
extern Effect *func_L01_005CE9C0(vu0_q *, s32, s32, s32);

void func_L41_003BC870(Obj *o, vu0_q *pos, s32 i)
{
    State *s = o->state;
    Effect **items = s->items;
    Effect **slot = items + i;
    if (!*slot) {
        *slot = func_L01_005CE9C0(pos, 0, 1, 0);
        if (*slot) {
            Vec *v = &(*slot)->velocity;
            v->w = 0.0f;
            v->z = 0.25f;
            (*slot)->life = 60000.0f;
            if (s->mode)
                (*slot)->color = (ee_alpha(0x40) | ee_rgb(128, 128, 128));
            else
                (*slot)->color = (ee_alpha(0x40) | ee_rgb(128, 128, 128));
        }
    } else {
        (*slot)->pos = *pos;
        (*slot)->age += 4;
    }
}
