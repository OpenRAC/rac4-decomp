/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Object Object;
typedef struct {
    u8 unknown0[0x14];
    s32 (*isType)(Object *, u32);
    void (*setRatio)(Object *, f32);
} VTable;
struct Object {
    u8 unknown0[8];
    VTable *vtable;
};
typedef struct {
    s32 unknown0;
    char *table;
} Manager;
typedef struct {
    s32 direction;
    s32 mode;
    u8 done;
    void (*on_end)(s32, s32);
    u32 time;
    u32 duration;
    s32 count;
} GuiTimeline;

/* Type id at $gp-0x4ED7 (PAL main 0x220B28); the US name D_00220B28 is a different object (a string). */
u32 gui_anim_type_id = 0;
extern Manager gui_manager[];
extern void *gui_manager_init_ntsc(void);
extern void *gui_page_find_element(s32 *, s32);
extern s32 gui_id_list_at(s32 *, s32);

static inline Manager *manager(void)
{
    Manager *p = gui_manager;
    if (p->table)
        return p;
    return gui_manager_init_ntsc();
}

static inline Object *valid(Object *p)
{
    if (p && p->vtable->isType(p, gui_anim_type_id))
        return p;
    return NULL;
}

static inline Object *lookup(s32 id)
{
    Manager *p = manager();
    char *state = p->table;
    void *table = NULL;
    if (state)
        table = *(void **)((u32)state + ((u32) * (s32 *)(state + 0x14) << 2));
    return valid(gui_page_find_element(table, id));
}

/* Advances a timeline by dt in its direction, clamping, looping or ping-ponging by its mode, and
   passes time / duration to every listed animation; a one-shot calls its end callback and marks
   itself done. */
void func_005005E8__pal(GuiTimeline *timeline, u32 dt)
{
    f32 ratio;
    s32 i;
    s32 count;
    Object *obj;

    if (timeline->done)
        return;
    if (timeline->direction > 0) {
        timeline->time += dt;
        if (timeline->mode != 0) {
            if (timeline->mode == 2 && timeline->time >= timeline->duration) {
                timeline->time -= dt;
                timeline->direction = (timeline->direction == 1) ? -1 : 1;
            } else {
                timeline->time = (timeline->time < timeline->duration) ? timeline->time : timeline->time % timeline->duration;
            }
        } else {
            timeline->time = (timeline->time < timeline->duration) ? timeline->time : timeline->duration;
        }
    } else if (timeline->direction < 0) {
        if (timeline->time < dt) {
            if (timeline->mode != 0) {
                if (timeline->mode == 2) {
                    timeline->time += dt;
                    timeline->direction = (timeline->direction == 1) ? -1 : 1;
                }
                timeline->time = timeline->duration - dt % timeline->time;
            } else {
                timeline->time = 0;
            }
        } else {
            timeline->time -= dt;
        }
    }
    ratio = (f32)timeline->time / (f32)timeline->duration;
    count = timeline->count;
    for (i = 0; i < count; i++) {
        obj = lookup(*(s32 *)gui_id_list_at(&timeline->count, i));
        if (obj)
            obj->vtable->setRatio(obj, ratio);
    }
    if (timeline->mode == 1)
        return;
    if ((timeline->time == 0 && timeline->direction < 0) || (timeline->time >= timeline->duration && timeline->direction > 0)) {
        if (timeline->mode == 0) {
            if (timeline->on_end)
                timeline->on_end(0, timeline->direction);
            timeline->done = 1;
        } else {
            timeline->direction = (timeline->direction == 1) ? -1 : 1;
        }
    }
}
