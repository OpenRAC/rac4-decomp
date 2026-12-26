#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct Object {
    u8 pad0[0x34];
    u16 flags;
    u8 pad1[0x70];
    void (*onUpdate)(struct Object *);
    u8 pad2[0x10];
    s16 kind;
} Object;
extern void transition_picture_queue_draw(Object *object);
extern void transition_exhaust_moby_update(Object *object);
extern s32 transition_scene_moby_color;
extern void moby_pack_render_fields(Object *, s32, u64, u64, u64);
/* The BC discriminator installs one of two owner callbacks.  Other kinds
* still set bit 1;
the flag store is unconditional in the retail routine. */
void transition_scene_moby_setup(Object *object)
{
    s32 clear;
    s32 changed;
    clear = 0;
    changed = 0;
    switch (object->kind) {
    case 0x1E03:
        object->flags |= 1;
        object->onUpdate = transition_picture_queue_draw;
        clear = 1;
        changed = 1;
        break;
    case 0x2766:
        object->onUpdate = transition_exhaust_moby_update;
        clear = 1;
        changed = 1;
        break;
    }
    if (clear != 0) {
        object->flags &= 0xFFFD;
    } else {
        object->flags |= 2;
    }
    if (changed != 0) {
        moby_pack_render_fields(object, transition_scene_moby_color, 0xE, 0xE, 0);
    }
}
