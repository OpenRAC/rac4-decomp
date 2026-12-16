/* cflags:  */
#include "common.h"

typedef struct {
    u8 pad0[0x90];
    f32 open;
    s32 trigger;
} Door;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    Door *door;
} Moby;

extern void func_00473A88(void *, s32, s32);
extern void func_L04_00486670(Moby *);
extern void func_L04_00486860(Moby *);
extern void func_L04_00486A10(Moby *);

void func_L04_004864F8(Moby *m)
{
    Door *d = m->door;

    if (m->state == 0) {
        func_L04_00486670(m);
    }
    switch (m->state) {
    case 1:
        if (d->trigger == 0) {
            func_00473A88(m, 2, -1);
        }
        break;
    case 2:
        if (d->trigger == 1) {
            func_00473A88(m, 4, -1);
            break;
        }
        d->open += 0.04f;
        if (1.0f <= d->open) {
            d->open = 1.0f;
            func_00473A88(m, 3, -1);
        }
        func_L04_00486860(m);
        break;
    case 3:
        if (d->trigger == 1) {
            func_00473A88(m, 4, -1);
        }
        break;
    case 4:
        if (d->trigger == 0) {
            func_00473A88(m, 2, -1);
            break;
        }
        d->open -= 0.04f;
        if (d->open <= 0.0f) {
            d->open = 0.0f;
            func_00473A88(m, 1, -1);
        }
        func_L04_00486860(m);
        break;
    }
    func_L04_00486A10(m);
}
