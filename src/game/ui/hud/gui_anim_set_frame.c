/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Manager {
    void *unknown0;
    u8 *table;
} Manager;

typedef struct GuiAnim GuiAnim;
typedef struct {
    u8 unknown0[0x18];
    void (*set_ratio)(GuiAnim *, f32);
} ObjectVtable;
struct GuiAnim {
    u32 unknown0[2];
    ObjectVtable *vtable;
    u8 unknownC[0x54];
    f32 duration;
};

extern Manager gui_manager[];
extern Manager *gui_manager_init(void);
extern s32 gui_manager_get_frame_rate(Manager *);

static inline Manager *get_manager(void)
{
    Manager *manager = gui_manager;
    if (manager->table) {
        return manager;
    }
    return gui_manager_init();
}

/* Passes the fraction of the animation reached at frame value (its duration in seconds times the
   manager's frame rate) to the animation's set ratio method, clamped to 0 to 1. */
void gui_anim_set_frame(GuiAnim *anim, f32 frame)
{
    s32 frame_count = anim->duration * (f32)gui_manager_get_frame_rate(get_manager());
    f32 ratio;

    if (frame_count <= 0) {
        ratio = 0.0f;
    } else {
        f32 t = frame_count;
        ratio = 1.0f;
        if (!(t <= frame)) {
            ratio = frame;
            ratio = ratio / t;
        }
    }
    anim->vtable->set_ratio(anim, ratio);
}
