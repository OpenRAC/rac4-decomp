#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} Class;

typedef struct {
    u8 pad0[0x34];
    void *x34;
    u8 pad38[0x50 - 0x38];
    u8 x50[0x10];
} RingTargetVars;

typedef struct {
    u8 pad0[0x24];
    Class *class_data;
    u8 pad28[0x30 - 0x28];
    u8 x30;
    u8 x31;
    s16 x32;
    u16 mode_flags;
    u8 pad36[0x70 - 0x36];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    RingTargetVars *pvars;
} Moby;

extern void *moby_spawn_pal(s32 classId, s32 privateSize);
extern void moby_update_bounds(void *object);

/* Spawns a class object with 0x80 private bytes, copies parent x32 (at least 0x40), sets flags and scale, then registers it. */
Moby *ring_target_spawn_ring(Moby *parent, s32 classId) {
    Moby *m = moby_spawn_pal(classId, 0x80);

    if (m != NULL) {
        m->x30 = 0;
        m->x32 = parent->x32 < 0x40 ? 0x40 : parent->x32;
        m->x31 = 1;
        m->mode_flags |= 0x66;
        m->scale = m->class_data->scale * 0.66f;
        m->pvars->x34 = m->pvars->x50;
        moby_update_bounds(m);
    }
    return m;
}
