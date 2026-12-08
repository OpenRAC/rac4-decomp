/* cflags: @divpad */
#include "common.h"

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
    s32 dir;
    s32 mode;
    u8 done;
    void (*onEnd)(s32, s32);
    u32 time;
    u32 duration;
    s32 count;
} Timer;

/* Type id at $gp-0x4ED7 (PAL main 0x220B28); the US name D_00220B28 is a different object (a string). */
u32 D_00220B28__pal = 0;
extern Manager D_00222138[];
extern void *func_005010E0(void);
extern void *func_005005E8(s32 *, s32);
extern s32 func_004FF880(s32 *, s32);

static inline Manager *manager(void)
{
    Manager *p = D_00222138;
    if (p->table)
        return p;
    return func_005010E0();
}

static inline Object *valid(Object *p)
{
    if (p && p->vtable->isType(p, D_00220B28__pal))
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
    return valid(func_005005E8(table, id));
}

/* Advance the timer by dt in its direction, then pass time / duration to every listed object. */
void func_005005E8__pal(Timer *t, u32 dt)
{
    f32 ratio;
    s32 i;
    s32 count;
    Object *obj;

    if (t->done)
        return;
    if (t->dir > 0) {
        t->time += dt;
        if (t->mode != 0) {
            if (t->mode == 2 && t->time >= t->duration) {
                t->time -= dt;
                t->dir = (t->dir == 1) ? -1 : 1;
            } else {
                t->time = (t->time < t->duration) ? t->time : t->time % t->duration;
            }
        } else {
            t->time = (t->time < t->duration) ? t->time : t->duration;
        }
    } else if (t->dir < 0) {
        if (t->time < dt) {
            if (t->mode != 0) {
                if (t->mode == 2) {
                    t->time += dt;
                    t->dir = (t->dir == 1) ? -1 : 1;
                }
                t->time = t->duration - dt % t->time;
            } else {
                t->time = 0;
            }
        } else {
            t->time -= dt;
        }
    }
    ratio = (f32)t->time / (f32)t->duration;
    count = t->count;
    for (i = 0; i < count; i++) {
        obj = lookup(*(s32 *)func_004FF880(&t->count, i));
        if (obj)
            obj->vtable->setRatio(obj, ratio);
    }
    if (t->mode == 1)
        return;
    if ((t->time == 0 && t->dir < 0) || (t->time >= t->duration && t->dir > 0)) {
        if (t->mode == 0) {
            if (t->onEnd)
                t->onEnd(0, t->dir);
            t->done = 1;
        } else {
            t->dir = (t->dir == 1) ? -1 : 1;
        }
    }
}
