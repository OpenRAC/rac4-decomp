#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x24];
    f32 x24;
} Class;

typedef struct {
    u8 pad0[0x34];
    void *x34;
    u8 pad38[0x50 - 0x38];
    u8 x50[0x10];
} Vars;

typedef struct {
    u8 pad0[0x24];
    Class *x24;
    u8 pad28[0x30 - 0x28];
    u8 x30;
    u8 x31;
    s16 x32;
    u16 x34;
    u8 pad36[0x70 - 0x36];
    f32 x70;
    u8 pad74[0xAC - 0x74];
    Vars *xAC;
} Moby;

extern void *func_0046C1F0(s32 classId, s32 privateSize);
extern void moby_update_bounds(void *object);

/* Spawns a class object with 0x80 private bytes, copies parent x32 (at least 0x40), sets flags and scale, then registers it. */
Moby *func_L06_004C8D50(Moby *parent, s32 classId) {
    Moby *m = func_0046C1F0(classId, 0x80);

    if (m != NULL) {
        m->x30 = 0;
        m->x32 = parent->x32 < 0x40 ? 0x40 : parent->x32;
        m->x31 = 1;
        m->x34 |= 0x66;
        m->x70 = m->x24->x24 * 0.66f;
        m->xAC->x34 = m->xAC->x50;
        moby_update_bounds(m);
    }
    return m;
}
