/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Object Object;
typedef struct ObjectVtable {
    void *unused[6];
    void (*setScale)(Object *, f32);
} ObjectVtable;
struct Object {
    u32 unknown0[2];
    ObjectVtable *vtable;
    u8 unknownC[0x54];
    f32 f60;
};

typedef struct Manager {
    void *unknown0;
    u8 *table;
} Manager;

extern Manager gui_manager[];
extern void *gui_manager_init_ntsc(void);
extern u8 gui_manager_get_frame_rate(u8 *a0);

/* Calls vtable slot 0x18 with value / n, n = (s32)(f60 * byte 0x84 of the manager table): 0 when n <= 0, 1 when value >= n. */
void gui_anim_set_frame(Object *anim, f32 frame)
{
    Manager *manager;
    s32 n;
    f32 ratio;

    if (gui_manager->table != 0)
        manager = gui_manager;
    else
        manager = gui_manager_init_ntsc();
    n = anim->f60 * gui_manager_get_frame_rate((u8 *)manager);
    if (n <= 0)
        ratio = 0.0f;
    else if (frame >= n)
        ratio = 1.0f;
    else
        ratio = frame / n;
    anim->vtable->setScale(anim, ratio);
}
