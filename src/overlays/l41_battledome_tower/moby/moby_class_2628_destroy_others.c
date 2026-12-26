#include "common.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"
typedef struct ClassMethods ClassMethods;
struct ClassMethods { u8 pad0[8]; s32 (*filter)(void *); u8 padC[0xC]; void (*destroy)(void *); };
typedef struct { u8 pad0[0x30]; u64 flags; u8 pad38[0x60]; s32 active; u8 pad9C[0x20]; s16 type; } ListedMoby;
extern ListedMoby *class_2628_mobys_l41[64];
extern ClassMethods *class_vtable_get(s32, s32, s32);
/* Destroys every listed moby of class 0x2628 for which the class filter result differs from the
   argument (-1 destroys all). */
void moby_class_2628_destroy_others(s32 keep_value) {
    ClassMethods *methods = class_vtable_get(0x2628, 0, 0x20);
    s32 i;
    if (methods != 0 && methods->filter != 0) {

        for (i = 0; i < 64; i++) {
            ListedMoby *moby = class_2628_mobys_l41[i];
            if (moby != 0 && (((moby->flags & ((u64)0x8208 << 29)) != ((u64)0x8200 << 23)) || moby->active != 0) && moby->type == 0x2628 && (keep_value == -1 || methods->filter(moby) != keep_value)) {
                methods->destroy(moby);
            }
        }
    }
}
