#include "common.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct Manager Manager;
struct Manager { u8 pad0[8]; s32 (*filter)(void *); u8 padC[8]; void (*destroy)(void *); };
typedef struct { u8 pad0[0x30]; u64 flags; u8 pad38[0x60]; s32 active; u8 pad9C[0x20]; s16 type; } Entity;
extern Entity *class_2628_mobys_l41[64];
extern Manager *class_vtable_get(s32, s32, s32);

/* Destroy every live object of class 0x2628 that the manager's filter does not give to arg0. */
void class_2628_mobys_destroy_others(s32 arg0) {
    Manager *manager = class_vtable_get(0x2628, 0, 0x20);
    s32 i;
    if (manager != 0 && manager->filter != 0) {
        for (i = 0; i < 64; i++) {
            Entity *e = class_2628_mobys_l41[i];
            if (e != 0 && (((e->flags & ((u64)0x8208 << 29)) != ((u64)0x8200 << 23)) || e->active != 0) && e->type == 0x2628 && (arg0 == -1 || manager->filter(e) != arg0)) {
                manager->destroy(e);
            }
        }
    }
}
