/* cflags: -O2 -G8 */
#include "vu0.h"
#include "common.h"
#include "names/levels.h"

/* R, G, B and alpha occupy consecutive bytes in EE memory. */
static __inline__ u32 ee_rgb(u8 red, u8 green, u8 blue) {
    return (u32)red | ((u32)green << 8) | ((u32)blue << 16);
}

static __inline__ u32 ee_alpha(u8 alpha) {
    return (u32)alpha << 24;
}

typedef struct { f32 x, y, z, w; } Vec;
typedef struct { u32 word; u32 color; u8 age; u8 pad[3]; f32 life; vu0_q pos; Vec velocity; } Effect;
typedef struct { u8 pad[0x30]; Effect *items[8]; u8 rest[3]; u8 mode; } State;
typedef struct { u8 pad[0xAC]; State *state; } Obj;
extern Effect *particle_type_62_spawn(vu0_q *, s32, s32, s32);

/* Creates the glow in slot i of the moby's eight at the point, or moves an existing one there
   and advances its age. */
void moby_update_glow_slot(Obj *moby, vu0_q *point, s32 slot_index)
{
    State *s = moby->state;
    Effect **items = s->items;
    Effect **slot = items + slot_index;
    if (!*slot) {
        *slot = particle_type_62_spawn(point, 0, 1, 0);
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
        (*slot)->pos = *point;
        (*slot)->age += 4;
    }
}
