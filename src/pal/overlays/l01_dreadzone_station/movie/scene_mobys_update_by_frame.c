/* cflags: -mvu0-use-vf0-vf2 */
/* PAL version of func_L01_00530040: frame counts for 50 Hz. */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x24];
    f32 size;
} MobyClass;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    MobyClass *cls;
    u8 pad28[9];
    u8 visible;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x3A];
    f32 size;
} Moby;

typedef struct {
    u8 pad0[0x74];
    s32 frame;
    u8 pad78[0x180];
    Moby *f1F8;
    Moby *f1FC;
    u8 pad200[4];
    Moby *f204;
    Moby *f208;
    Moby *f20C;
} ScriptedScene;

extern ScriptedScene scripted_scene_short[];
extern void moby_update_bounds(void *);
extern void scene_moby_exhaust_spawn(void);
vu0_q *scene_moby_early_offset_ptr = 0;
vu0_q *scene_moby_late_offset_ptr = 0;
vu0_q *scene_moby_other_shot_offset_ptr = 0;
s32 scene_mobys_offset_last_frame[1] = {0};

/* Shows and hides the scripted scene's mobys as its frame passes set points, and adds a
   per-frame offset to the position of one of them. */
void scene_mobys_update_by_frame(void)
{
    ScriptedScene *scene = scripted_scene_short;
    Moby *a = scene->f1F8;
    Moby *b = scene->f1FC;
    Moby *c = scene->f20C;
    Moby *d = scene->f204;
    Moby *e = scene->f208;
    const vu0_q *offset;

    if (scene->frame < 0x13E) {
        a->visible = 0;
        a->flags |= 1;
        b->visible = 1;
        b->flags &= ~1;
        c->visible = 0;
        c->flags |= 1;
        d->visible = 0;
        d->flags |= 1;
        e->visible = 0;
        e->flags |= 1;
        if (scene->frame == scene_mobys_offset_last_frame[0])
            return;
        scene_mobys_offset_last_frame[0] = scene->frame;
        b->size = b->cls->size * 5.0f;
        moby_update_bounds(b);
        offset = scene->frame < 0xF0 ? scene_moby_early_offset_ptr : scene_moby_late_offset_ptr;
    } else {
        scene_moby_exhaust_spawn();
        a->visible = 1;
        a->flags &= ~1;
        b->visible = 0;
        b->flags |= 1;
        c->visible = 1;
        c->flags &= ~1;
        d->visible = 1;
        d->flags &= ~1;
        e->visible = 1;
        e->flags &= ~1;
        if (scene->frame < 0x50E)
            return;
        b->visible = 1;
        b->flags &= ~1;
        if (scene->frame == scene_mobys_offset_last_frame[0])
            return;
        scene_mobys_offset_last_frame[0] = scene->frame;
        b->size = b->cls->size * 5.0f;
        moby_update_bounds(b);
        offset = scene_moby_other_shot_offset_ptr;
    }
    __asm__(
        "lqc2 $vf1, %0\n\t"
        "lqc2 $vf2, %1\n\t"
        "vadd.xyz $vf1, $vf1, $vf2\n\t"
        "sqc2 $vf1, %0"
        : "+m"(b->position)
        : "m"(*offset)
        : "vf1", "vf2");
}
